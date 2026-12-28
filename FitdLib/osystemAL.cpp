#include <stdlib.h>
#include <assert.h>
#include <vector>
#include <string>
#include <cctype>
#include <cstdarg>
#include <cstring>
#include <fstream>
#include <sstream>
#include <filesystem>

//#include "OpenAL/al.h"
//#include "OpenAL/alc.h"

#include "soloud.h"
#include "soloud_file.h"
#include "soloud_wav.h"
#include "soloud_wavstream.h"

#ifndef WITH_SDL3_STATIC
#define WITH_SDL3_STATIC 1
#endif
#include "soloud_backend_data_sdl3.h"

#include "common.h"
#include "osystemAL.h"

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#endif

void osystemAL_mp3_Update();
void osystemAL_adlib_Update();

SoLoud::Soloud* gSoloud = NULL;

// O adaptador SDL3 do SoLoud abre o stream dizendo ao SDL que vai entregar
// 44100 Hz estereo, mas depois mistura na frequencia e nos canais da placa de
// som. Numa placa de 48000 Hz tudo saia ~8% mais lento e grave (e bem pior em
// placas com mais de 2 canais). Aqui informamos ao SDL o formato real.
static void osystemAL_fixOutputRate()
{
    if (gSoloud->getBackendId() != SoLoud::Soloud::SDL3 || !gSoloud->mBackendData)
        return;

    SoLoud::SoLoudBackendDataSdl3* backend = (SoLoud::SoLoudBackendDataSdl3*)gSoloud->mBackendData;
    SDL_SetAudioStreamFormat(backend->audioStream, &backend->activeAudioSpec, NULL);

    printf("[audio] saida: %d Hz, %d canais\n", backend->activeAudioSpec.freq, backend->activeAudioSpec.channels);
}

void osystemAL_init()
{
    gSoloud = new SoLoud::Soloud();
    gSoloud->init();
    osystemAL_fixOutputRate();
}

class ITD_AudioSource : public SoLoud::AudioSource
{
public:
    char* m_samples;
    int m_size;
    bool m_loop = false;

    ITD_AudioSource(char* samplePtr, int size);
    virtual ~ITD_AudioSource();
    virtual SoLoud::AudioSourceInstance *createInstance();
};

class ITD_AudioInstance : public SoLoud::AudioSourceInstance
{
    ITD_AudioSource *mParent;
    unsigned int mOffset;
public:
    ITD_AudioInstance(ITD_AudioSource *aParent) : SoLoud::AudioSourceInstance()
    {
        mOffset = 0;
        mParent = aParent;
    }

    virtual unsigned int getAudio(float *aBuffer, unsigned int aSamplesToRead, unsigned int aBufferSize) override
    {
        for (int i = 0; i < aSamplesToRead; i++)
        {
            if (mParent->m_loop && mOffset > mParent->m_size)
                mOffset = 0; // som em loop: volta ao comeco

            if (mOffset > mParent->m_size)
            {
                aBuffer[i] = 0.f;
            }
            else
            {
                aBuffer[i] = (((float)((unsigned char*)mParent->m_samples)[mOffset]) - 128.f) / 128.f;
                mOffset++;
            }
        }
        return aSamplesToRead;
    }

    virtual bool hasEnded()
    {
        if (!mParent->m_loop && mOffset > mParent->m_size)
        {
            return true;
        }

        return false;
    }
};

ITD_AudioSource::ITD_AudioSource(char* samplePtr, int size) : SoLoud::AudioSource()
{
    assert(samplePtr[26] == 1); //assert first block is of sound data type
    int sampleSize = (READ_LE_U32(samplePtr + 26) >> 8) - 2;

    int frequencyDiv = *(unsigned char*)(samplePtr + 30);
    //    int codecId = samplePtr[31];

    char* sampleData = samplePtr + 32;

    int sampleRate = 1000000 / (256 - frequencyDiv);

    m_samples = sampleData;
    m_size = sampleSize-1;

    mBaseSamplerate = sampleRate;
}

ITD_AudioSource::~ITD_AudioSource()
{
}

SoLoud::AudioSourceInstance* ITD_AudioSource::createInstance()
{
   return new ITD_AudioInstance(this);
}

// Sons em andamento, para poder parar, repetir e encadear
struct ActiveSample
{
    SoLoud::AudioSource* source;
    SoLoud::handle handle;
    bool looping;
};
static std::vector<ActiveSample> s_samples;
static SoLoud::handle s_lastHandle = 0;
static SoLoud::handle s_chainHandle = 0;

static void cdAudio_setPaused(bool paused);
static void cdAudio_stop();
static bool cdAudio_isPlaying();

// opcoes do menu ESC
static bool s_soundOn = true;
static bool s_musicOn = true;

bool osystem_isSoundOn() { return s_soundOn; }
bool osystem_isMusicOn() { return s_musicOn; }

// Desligado = volume zero: os sons em loop e encadeados seguem valendo
void osystem_setSoundOn(bool on)
{
    s_soundOn = on;
    for (auto& sample : s_samples)
        gSoloud->setVolume(sample.handle, on ? 1.f : 0.f);
}

// apaga os sons que ja terminaram
static void reapSamples()
{
    for (size_t i = 0; i < s_samples.size(); )
    {
        if (!gSoloud->isValidVoiceHandle(s_samples[i].handle))
        {
            delete s_samples[i].source;
            s_samples.erase(s_samples.begin() + i);
        }
        else
            i++;
    }
}

static void startSample(char* samplePtr, int size, bool looping)
{
    reapSamples();

    SoLoud::AudioSource* source;
    if (g_gameId >= TIMEGATE)
    {
        SoLoud::Wav* wav = new SoLoud::Wav();
        wav->loadMem((u8*)samplePtr, size, true);
        wav->setLooping(looping);
        source = wav;
    }
    else
    {
        ITD_AudioSource* voc = new ITD_AudioSource(samplePtr, size);
        voc->m_loop = looping;
        source = voc;
    }

    s_lastHandle = gSoloud->play(*source, s_soundOn ? 1.f : 0.f);
    if (looping)
        gSoloud->setProtectVoice(s_lastHandle, true);
    s_samples.push_back({ source, s_lastHandle, looping });
}

void osystem_playSample(char* samplePtr,int size)
{
    startSample(samplePtr, size, false);
}

void osystem_stopLoopingSamples()
{
    for (size_t i = 0; i < s_samples.size(); )
    {
        if (s_samples[i].looping)
        {
            delete s_samples[i].source; // o destrutor do SoLoud para o som
            s_samples.erase(s_samples.begin() + i);
        }
        else
            i++;
    }
}

void osystem_playLoopingSample(char* samplePtr, int size)
{
    osystem_stopLoopingSamples(); // um som ambiente por vez
    startSample(samplePtr, size, true);
}

void osystem_stopSample()
{
    for (auto& sample : s_samples)
        delete sample.source;
    s_samples.clear();
}

bool osystem_isLoopingSamplePlaying()
{
    for (auto& sample : s_samples)
        if (sample.looping && gSoloud->isValidVoiceHandle(sample.handle))
            return true;
    return false;
}

// marca o ultimo som como o primeiro de um encadeamento
void osystem_markChainSample()
{
    s_chainHandle = s_lastHandle;
}

bool osystem_isChainSamplePlaying()
{
    return gSoloud->isValidVoiceHandle(s_chainHandle);
}

extern float gVolume;

void osystemAL_udpate()
{
    gSoloud->setGlobalVolume(gVolume);
}

// Registro do que acontece com a musica, em musica.log (recomecado a cada jogo)
static void musicLog(const char* format, ...)
{
    static bool started = false;
    char line[512];
    va_list args;
    va_start(args, format);
    vsnprintf(line, sizeof(line), format, args);
    va_end(args);

    printf("[musica] %s\n", line);
    FILE* f = fopen("musica.log", started ? "a" : "w");
    started = true;
    if (f)
    {
        fprintf(f, "%s\n", line);
        fclose(f);
    }
}

// ---------------- CD no drive do computador (Windows) ----------------
#ifdef _WIN32

static bool s_open = false;
static bool s_active = false; // uma faixa foi iniciada e nao foi parada
static bool s_paused = false;
static char s_playCommand[64]; // "play itdcd to N": continua depois da pausa

static bool mci(const char* command, char* result = NULL, unsigned int size = 0)
{
    MCIERROR error = mciSendStringA(command, result, size, NULL);
    if (error && strncmp(command, "stop", 4) && strncmp(command, "close", 5))
    {
        char text[256] = "";
        mciGetErrorStringA(error, text, sizeof(text));
        musicLog("  Windows recusou \"%s\": %s (erro %u)", command, text, (unsigned int)error);
    }
    return error == 0;
}

static void closeDrive()
{
    if (s_open)
    {
        mci("stop itdcd");
        mci("close itdcd");
    }
    s_open = s_active = s_paused = false;
}

// Abre o drive se ele tiver um CD com dados na faixa 1 e audio na faixa pedida
static bool openDriveWithTrack(char letter, int track, int* numTracks, bool anyDisc)
{
    char command[64];
    char firstType[32] = "";
    char wantedType[32] = "";
    char count[32] = "";

    snprintf(command, sizeof(command), "open %c: type cdaudio alias itdcd", letter);
    if (!mci(command))
        return false;
    s_open = true;

    mci("set itdcd time format tmsf");
    mci("status itdcd number of tracks", count, sizeof(count));
    *numTracks = atoi(count);
    musicLog("  drive %c: o disco tem %d faixas", letter, *numTracks);

    if (track >= 2 && track <= *numTracks)
    {
        mci("status itdcd type track 1", firstType, sizeof(firstType));
        snprintf(command, sizeof(command), "status itdcd type track %d", track);
        mci(command, wantedType, sizeof(wantedType));

        musicLog("  faixa 1 = \"%s\", faixa %d = \"%s\"", firstType, track, wantedType);

        // comparar os dois evita depender do idioma do Windows. Na segunda
        // passada (anyDisc) aceita o disco mesmo sem essa diferenca
        if (anyDisc || (firstType[0] && wantedType[0] && strcmp(firstType, wantedType) != 0))
            return true;
    }

    closeDrive();
    return false;
}

static bool cdAudio_play(int track)
{
    static bool registered = false;
    if (!registered)
    {
        atexit(cdAudio_stop); // nao deixar o CD tocando depois de sair
        registered = true;
    }

    closeDrive();

    DWORD drives = GetLogicalDrives();
    bool foundDrive = false;
    for (int i = 0; i < 52; i++) // 1a passada: CD do jogo; 2a: qualquer CD
    {
        const bool anyDisc = i >= 26;
        const int letter = i % 26;
        char root[4] = { (char)('A' + letter), ':', '\\', 0 };
        if (!(drives & (1u << letter)) || GetDriveTypeA(root) != DRIVE_CDROM)
            continue;
        foundDrive = true;

        int numTracks = 0;
        if (!openDriveWithTrack(root[0], track, &numTracks, anyDisc))
            continue;

        if (track < numTracks)
            snprintf(s_playCommand, sizeof(s_playCommand), "play itdcd to %d", track + 1);
        else
            snprintf(s_playCommand, sizeof(s_playCommand), "play itdcd");

        char command[64];
        snprintf(command, sizeof(command), "seek itdcd to %d", track);
        if (mci(command) && mci(s_playCommand))
        {
            s_active = true;
            musicLog("faixa %d tocando do CD em %c:", track, root[0]);
            return true;
        }
        closeDrive();
    }
    if (!foundDrive)
        musicLog("  o Windows nao mostra nenhum drive de CD");
    return false;
}

static void cdAudio_stop()
{
    closeDrive();
}

static void cdAudio_setPaused(bool paused)
{
    if (!s_active || paused == s_paused)
        return;

    s_paused = paused;
    // o driver de CD do Windows nao tem "resume": tocar de novo continua de onde parou
    mci(paused ? "pause itdcd" : s_playCommand);
}

static bool cdAudio_isPlaying()
{
    if (!s_active)
        return false;
    if (s_paused)
        return true;

    // consultar o drive no maximo 2 vezes por segundo (chamado a cada quadro)
    static DWORD lastCheck = 0;
    static bool playing = true;
    DWORD now = GetTickCount();
    if (now - lastCheck < 500)
        return playing;
    lastCheck = now;

    MCI_STATUS_PARMS status = {};
    status.dwItem = MCI_STATUS_MODE;
    playing = mciSendCommandA(mciGetDeviceIDA("itdcd"), MCI_STATUS, MCI_STATUS_ITEM, (DWORD_PTR)&status) == 0
        && status.dwReturn != MCI_MODE_STOP && status.dwReturn != MCI_MODE_OPEN;
    return playing;
}

#else

static bool cdAudio_play(int) { return false; }
static void cdAudio_stop() {}
static void cdAudio_setPaused(bool) {}
static bool cdAudio_isPlaying() { return false; }

#endif

// ---------------- Musica do CD ----------------
// Os scripts da versao em CD pedem a musica pelo numero da faixa do CD (2 em
// diante). A faixa e procurada, nesta ordem, em:
//   1) Track02.wav/.ogg/.mp3/.flac (na pasta do jogo ou em MUSIC)
//   2) 02.wav
//   3) uma imagem do CD: .cue + .bin, ou GAME.INS + GAME.GOG (edicao GOG)
namespace fs = std::filesystem;

static SoLoud::Wav* s_track = nullptr;
static SoLoud::handle s_trackHandle = 0;

static std::string upper(std::string text)
{
    for (char& c : text) c = (char)toupper((unsigned char)c);
    return text;
}

static bool loadTrackFile(SoLoud::Wav& wav, int trackId)
{
    const char* folders[] = { "", "MUSIC/", "../MUSIC/" };
    const char* extensions[] = { "wav", "ogg", "mp3", "flac" };
    char name[64];
    std::error_code error;

    for (const char* folder : folders)
        for (const char* extension : extensions)
        {
            snprintf(name, sizeof(name), "%sTrack%02d.%s", folder, trackId, extension);
            if (fs::exists(name, error))
                return wav.load(name) == SoLoud::SO_NO_ERROR;
        }

    snprintf(name, sizeof(name), "%02d.wav", trackId);
    if (fs::exists(name, error))
        return wav.load(name) == SoLoud::SO_NO_ERROR;

    return false;
}

struct CueTrack
{
    int number = 0;
    bool audio = false;
    fs::path file;
    bool raw = true;      // imagem BINARY (setores de 2352 bytes)
    long long begin = -1; // setor do INDEX 01
    long long gap = -1;   // setor do INDEX 00
};

static std::vector<CueTrack> readCue(const fs::path& cue)
{
    std::vector<CueTrack> tracks;
    std::ifstream in(cue);
    std::string line;
    fs::path file;
    bool raw = true;

    while (std::getline(in, line))
    {
        std::istringstream words(line);
        std::string word;
        words >> word;
        word = upper(word);

        if (word == "FILE")
        {
            size_t first = line.find('"');
            size_t last = line.rfind('"');
            std::string name;
            if (first != std::string::npos && last > first)
                name = line.substr(first + 1, last - first - 1);
            else
                words >> name;
            for (char& c : name) if (c == '\\') c = '/';
            file = cue.parent_path() / name;
            raw = upper(line).find("BINARY") != std::string::npos;
        }
        else if (word == "TRACK")
        {
            CueTrack track;
            std::string mode;
            words >> track.number >> mode;
            track.audio = upper(mode) == "AUDIO";
            track.file = file;
            track.raw = raw;
            tracks.push_back(track);
        }
        else if (word == "INDEX" && !tracks.empty())
        {
            int index = 0, m = 0, s = 0, f = 0;
            char colon;
            words >> index >> m >> colon >> s >> colon >> f;
            long long sector = ((long long)m * 60 + s) * 75 + f;
            if (index == 0) tracks.back().gap = sector;
            if (index == 1) tracks.back().begin = sector;
        }
    }
    return tracks;
}

static bool loadTrackFromImage(SoLoud::Wav& wav, int trackId)
{
    std::error_code error;
    for (const char* folder : { ".", ".." })
    {
        for (fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error))
        {
            std::string extension = upper(it->path().extension().string());
            if (extension != ".CUE" && extension != ".INS")
                continue;

            std::vector<CueTrack> tracks = readCue(it->path());
            for (size_t i = 0; i < tracks.size(); i++)
            {
                const CueTrack& track = tracks[i];
                if (track.number != trackId || !track.audio)
                    continue;

                if (!track.raw) // a .cue aponta para um .ogg/.wav
                    return wav.load(track.file.string().c_str()) == SoLoud::SO_NO_ERROR;

                if (track.begin < 0)
                    return false;

                long long start = track.begin * 2352;
                long long stop = (long long)fs::file_size(track.file, error);
                if (error)
                    return false;
                if (i + 1 < tracks.size() && tracks[i + 1].file == track.file)
                {
                    long long next = tracks[i + 1].gap >= 0 ? tracks[i + 1].gap : tracks[i + 1].begin;
                    if (next * 2352 < stop) // sem std::min: o windows.h define "min"
                        stop = next * 2352;
                }
                if (stop <= start)
                    return false;

                // audio de CD: 44100 Hz, estereo, 16 bits. Montar um WAV em memoria
                unsigned int size = (unsigned int)(stop - start);
                std::vector<unsigned char> data(44 + size);
                auto put32 = [&](size_t at, unsigned int v) { for (int k = 0; k < 4; k++) data[at + k] = (v >> (8 * k)) & 0xFF; };
                memcpy(&data[0], "RIFF", 4);     put32(4, 36 + size);
                memcpy(&data[8], "WAVEfmt ", 8); put32(16, 16);
                put32(20, 1 | (2 << 16));        put32(24, 44100);
                put32(28, 44100 * 4);            put32(32, 4 | (16 << 16));
                memcpy(&data[36], "data", 4);    put32(40, size);

                std::ifstream image(track.file, std::ios::binary);
                image.seekg(start);
                if (!image.read((char*)&data[44], size))
                    return false;

                return wav.loadMem(data.data(), (unsigned int)data.size(), true, true) == SoLoud::SO_NO_ERROR;
            }
        }
        error.clear();
    }
    return false;
}

void osystem_setMusicOn(bool on)
{
    s_musicOn = on;
    if (gSoloud->isValidVoiceHandle(s_trackHandle))
        gSoloud->setVolume(s_trackHandle, on ? 1.f : 0.f);
    cdAudio_setPaused(!on);
    osystem_setAdlibOn(on);
}

void osystem_stopTrack()
{
    cdAudio_stop();
    delete s_track; // o destrutor do SoLoud para o som
    s_track = nullptr;
    s_trackHandle = 0;
}

void osystem_fadeTrack()
{
    if (gSoloud->isValidVoiceHandle(s_trackHandle))
        gSoloud->fadeVolume(s_trackHandle, 0.f, 2.0);
    cdAudio_stop(); // o drive de CD nao tem como esmaecer
}

bool osystem_isTrackPlaying()
{
    return gSoloud->isValidVoiceHandle(s_trackHandle) || cdAudio_isPlaying();
}

int osystem_playTrack(int trackId)
{
    osystem_stopTrack();

    if (trackId < 0)
        return 0;

    musicLog("o jogo pediu a faixa %d", trackId);

    SoLoud::Wav* wav = new SoLoud::Wav();
    if (!loadTrackFile(*wav, trackId) && !loadTrackFromImage(*wav, trackId))
    {
        delete wav;

        // sem arquivo nem imagem: tocar do CD que esta no drive
        if (cdAudio_play(trackId))
        {
            cdAudio_setPaused(!s_musicOn);
            return 1;
        }
        musicLog("faixa %d do CD nao encontrada", trackId);
        return 0;
    }

    s_track = wav;
    s_trackHandle = gSoloud->play(*s_track, s_musicOn ? 1.f : 0.f);
    gSoloud->setProtectVoice(s_trackHandle, true);
    musicLog("tocando faixa %d (arquivo ou imagem)", trackId);
    return 1;
}
