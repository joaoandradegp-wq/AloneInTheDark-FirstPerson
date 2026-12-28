#include "common.h"
#include <SDL.h>
#include <backends/imgui_impl_sdl3.h>

extern float nearVal;
extern float farVal;
extern float cameraZoom;
extern float fov;

extern bool debuggerVar_debugMenuDisplayed;

int firstPersonFirearm(); // main.cpp: 0 = sem arma de fogo na mao

void handleKeyDown(SDL_Event& event)
{
    extern bool g_firstPerson;
    extern bool g_firstPersonFlip;

    if (!event.key.repeat)
    {
        if (event.key.scancode == SDL_SCANCODE_F1)
            g_firstPerson = !g_firstPerson;
        if (event.key.scancode == SDL_SCANCODE_F2)
            g_firstPersonFlip = !g_firstPersonFlip;
        if (event.key.scancode == SDL_SCANCODE_F4)
        {
            extern bool g_mouseCapture;
            g_mouseCapture = !g_mouseCapture;
        }
    }

    switch (event.key.key)
    {
    case SDL_SCANCODE_GRAVE:
        debuggerVar_debugMenuDisplayed ^= 1;
        break;
    }
}

void readKeyboard(void)
{
    SDL_Event event;
    int size;
    int j;
    const bool *keyboard;

    JoyD = 0;
    Click = 0;
    key = 0;

    while (SDL_PollEvent(&event)) {

        ImGui_ImplSDL3_ProcessEvent(&event);

        switch (event.type) {
        case SDL_EVENT_KEY_DOWN:
            handleKeyDown(event);
            break;
        case SDL_EVENT_QUIT:
            cleanupAndExit();
            break;
        }

    }

    const bool keyboardEscape = SDL_GetKeyboardState(NULL)[SDL_SCANCODE_ESCAPE];

    bool mouseFire = false; // botao esquerdo com arma de fogo na mao

    // giro com o mouse na 1a pessoa
    {
        extern SDL_Window* gWindowBGFX;
        extern bool g_firstPerson;
        extern bool g_mouseCapture;
        extern float g_mouseDX;
        extern float g_mouseDY;
        extern bool g_firstPersonHideBackground; // so e verdadeiro durante o jogo, nao nos menus

        // no menu do ESC, inventario e livros o ponteiro fica solto
        const bool capture = g_firstPerson && g_mouseCapture && g_firstPersonHideBackground
            && !keyboardEscape && !debuggerVar_debugMenuDisplayed;
        if (capture != SDL_GetWindowRelativeMouseMode(gWindowBGFX))
            SDL_SetWindowRelativeMouseMode(gWindowBGFX, capture);

        float dx = 0.f, dy = 0.f;
        const SDL_MouseButtonFlags buttons = SDL_GetRelativeMouseState(&dx, &dy);
        if (capture)
        {
            g_mouseDX += dx;
            g_mouseDY += dy;

            // botao esquerdo = barra de espaco (acao escolhida no inventario);
            // com arma de fogo na mao ele so atira, e quem aponta e a barra de espaco
            if (buttons & SDL_BUTTON_LMASK)
            {
                if (firstPersonFirearm())
                    mouseFire = true;
                else
                    Click = 1;
            }
        }
    }

    debuggerVar_fastForward = false;

    keyboard = SDL_GetKeyboardState(&size);

    for (j = 0; j < size; j++)
    {
        if (keyboard[j])
        {
            switch (j)
            {
                /*        case SDLK_z:
                nearVal-=1;
                break;
                case SDLK_x:
                nearVal+=1;
                break;
                case SDLK_a:
                cameraZoom-=100;
                break;
                case SDLK_s:
                cameraZoom+=100;
                break;
                case SDLK_w:
                {
                float factor = (float)cameraY/(float)cameraZ;
                cameraY+=1;
                cameraZ=(float)cameraY/factor;
                break;
                }
                case SDLK_q:
                {
                float factor = (float)cameraY/(float)cameraZ;
                cameraY-=1;
                cameraZ=(float)cameraY/factor;
                break;
                }
                case SDLK_e:
                fov-=1;
                break;
                case SDLK_r:
                fov+=2;
                break; */
            case SDL_SCANCODE_RETURN:
                key = 0x1C;
                break;
            case SDL_SCANCODE_ESCAPE:
                key = 0x1B;
                break;
            case SDL_SCANCODE_W:
            case SDL_SCANCODE_UP:
                JoyD |= 1;
                break;

            case SDL_SCANCODE_S:
            case SDL_SCANCODE_DOWN:
                JoyD |= 2;
                break;

            case SDL_SCANCODE_D:
            case SDL_SCANCODE_RIGHT:
                JoyD |= 8;
                break;

            case SDL_SCANCODE_A:
            case SDL_SCANCODE_LEFT:
                JoyD |= 4;
                break;
            case SDL_SCANCODE_SPACE:
                Click = 1;
                break;
#ifdef FITD_DEBUGGER
            case SDL_SCANCODE_O:
                debufferVar_topCameraZoom += 100;
                break;
            case SDL_SCANCODE_P:
                debufferVar_topCameraZoom -= 100;
                break;
            case SDL_SCANCODE_T:
                debuggerVar_topCamera = true;
                backgroundMode = backgroundModeEnum_3D;
                break;
            case SDL_SCANCODE_Y:
                debuggerVar_topCamera = false;
                backgroundMode = backgroundModeEnum_2D;
                FlagInitView = 1;
                break;
            case SDL_SCANCODE_C:
                debuggerVar_noHardClip = !debuggerVar_noHardClip;
                break;
            case SDL_SCANCODE_B:
                backgroundMode = backgroundModeEnum_3D;
                break;
            case SDL_SCANCODE_N:
                backgroundMode = backgroundModeEnum_2D;
                break;
            case SDL_SCANCODE_F:
                debuggerVar_fastForward = true;
                break;


#endif
            }
        }
    }

    // atirar = "para frente" com a arma apontada; sem apontar, o botao nao faz nada
    // (as setas dos lados sao ignoradas nesse momento, senao o jogo nao dispara)
    if (mouseFire && Click)
        JoyD = 1;

#ifdef FITD_DEBUGGER
    if (debuggerVar_topCamera)
    {
        backgroundMode = backgroundModeEnum_3D;
    }
#endif
}
