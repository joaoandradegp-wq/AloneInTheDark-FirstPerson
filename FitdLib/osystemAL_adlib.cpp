#include <stdlib.h>
#include <assert.h>
#include <mutex>

#include "soloud.h"

#include "common.h"
#include "osystemAL.h"

extern SoLoud::Soloud* gSoloud;

// protege o driver de musica: o audio roda em outra thread
std::mutex gMusicMutex;

// musica original: o emulador OPL2 (fmopl) gera 44100 Hz, 16 bits, mono
class AdlibSource : public SoLoud::AudioSource
{
public:
    AdlibSource() { mBaseSamplerate = 44100; }
    virtual SoLoud::AudioSourceInstance* createInstance();
};

class AdlibInstance : public SoLoud::AudioSourceInstance
{
public:
    virtual unsigned int getAudio(float* aBuffer, unsigned int aSamplesToRead, unsigned int aBufferSize) override
    {
        std::lock_guard<std::mutex> lock(gMusicMutex);
        short temp[512];
        unsigned int done = 0;
        while (done < aSamplesToRead)
        {
            unsigned int count = aSamplesToRead - done;
            if (count > 512)
                count = 512;
            for (unsigned int i = 0; i < count; i++)
                temp[i] = 0;
            musicUpdate(NULL, (uint8*)temp, (int)(count * 2));
            for (unsigned int i = 0; i < count; i++)
                aBuffer[done + i] = temp[i] / 32768.f;
            done += count;
        }
        return aSamplesToRead;
    }

    virtual bool hasEnded() override { return false; }
};

SoLoud::AudioSourceInstance* AdlibSource::createInstance()
{
    return new AdlibInstance();
}

static SoLoud::handle s_adlibHandle = 0;
static bool s_adlibOn = true;

// inicia uma unica vez; depois so a musica carregada no driver muda
void osystem_playAdlib()
{
    static AdlibSource* source = NULL;
    if (!source && gSoloud)
    {
        source = new AdlibSource();
        s_adlibHandle = gSoloud->play(*source, s_adlibOn ? 1.f : 0.f);
    }
}

void osystem_setAdlibOn(bool on)
{
    s_adlibOn = on;
    if (s_adlibHandle)
        gSoloud->setVolume(s_adlibHandle, on ? 1.f : 0.f);
}

void osystemAL_adlib_Update()
{
}
