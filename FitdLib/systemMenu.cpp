#include "common.h"

#define	NB_OPTIONS	7
#define SELECT_COUL 0xF
#define MENU_COUL 4
#define	SIZE_FONT 16

void AffOption(int n, int num, int selected)
{
    int y = WindowY1 + ((WindowY2 - WindowY1) / 2) - (NB_OPTIONS * SIZE_FONT) / 2 + (n * SIZE_FONT);

    if(n == selected)
    {
        SelectedMessage( 160, y, num, SELECT_COUL, MENU_COUL);
    }
    else
    {
        SimpleMessage( 160, y, num, MENU_COUL);
    }
}

// so o texto do menu, para ser desenhado por cima da foto do jogo
static unsigned char s_menuText[320 * 200];

// area de dentro do quadro pequeno
#define PHOTO_X1 28
#define PHOTO_Y1 28
#define PHOTO_X2 132
#define PHOTO_Y2 94

extern bool g_menuSceneRender;
extern bool g_firstPerson;
extern bool g_firstPersonHideBackground;

// redesenha a cena parada (main.cpp: AllRedraw) dentro do quadro
static void drawGamePhoto(unsigned int frozenTimer)
{
    unsigned int realTimer = timer;
    timer = frozenTimer; // sem isso os bracos continuariam balancando

    // o redesenho pode mexer na imagem do menu: guarda e repoe depois
    static unsigned char menuScreen[320 * 200];
    memcpy(menuScreen, logicalScreen, sizeof(menuScreen));

    g_menuSceneRender = true;
    g_firstPersonHideBackground = g_firstPerson;
    osystem_menuSceneBegin(PHOTO_X1, PHOTO_Y1, PHOTO_X2, PHOTO_Y2);
    AllRedraw(0);
    osystem_menuSceneEnd();
    g_firstPersonHideBackground = false; // nos menus o mouse fica solto
    g_menuSceneRender = false;

    memcpy(logicalScreen, menuScreen, sizeof(menuScreen));
    osystem_CopyBlockPhys((unsigned char*)logicalScreen, 0, 0, 320, 200);

    timer = realTimer;

    memcpy(uiLayer.data(), s_menuText, sizeof(s_menuText));
    osystem_menuOverlayText();
}

void AffOptionList(int selectedStringNumber)
{
    AffBigCadre(160,100,320,200);

    int backupTop = WindowY1;
    int backupBottom = WindowY2;
    int backupLeft = WindowX1;
    int backupRight = WindowX2;

    AffBigCadre(80,55,120,70);

    //scaleDownImage(40,35,aux2);

    WindowY1 = backupTop;
    WindowY2 = backupBottom;
    WindowX1 = backupLeft;
    WindowX2 = backupRight;

    SetClip(WindowX1,WindowY1,WindowX2,WindowY2);

    static unsigned char beforeText[320 * 200];
    memcpy(beforeText, logicalScreen, sizeof(beforeText));

    AffOption(0,48,selectedStringNumber);
    AffOption(1,45,selectedStringNumber);
    AffOption(2,46,selectedStringNumber);
    AffOption(3,osystem_isMusicOn() ? 42 : 41,selectedStringNumber); // musica
    AffOption(4,osystem_isSoundOn() ? 44 : 43,selectedStringNumber); // efeitos
    AffOption(5,50,selectedStringNumber); // nivel de detalhe: sempre alto
    AffOption(6,47,selectedStringNumber);

    for (int i = 0; i < 320 * 200; i++)
    {
        unsigned char pixel = ((unsigned char*)logicalScreen)[i];
        s_menuText[i] = pixel != beforeText[i] ? pixel : 0;
    }

    menuWaitVSync();
}

void processSystemMenu(void)
{
    //int entry = -1;
    int exitMenu = 0;
    int currentSelectedEntry;

    const unsigned int frozenTimer = timer;
    osystem_menuSnapshotBegin(); // guarda o fundo antes de o menu ser desenhado

    SaveTimerAnim();
    //pauseShaking();

    if(lightOff)
    {
        //makeBlackPalette();
    }

    //clearScreenSystemMenu(unkScreenVar,aux2);

    currentSelectedEntry = 0;

    while(!exitMenu)
    {
        AffOptionList(currentSelectedEntry);
        osystem_CopyBlockPhys((unsigned char*)logicalScreen,0,0,320,200);
        osystem_startFrame();
		process_events();
		flushScreen();
		osystem_drawBackground();
		drawGamePhoto(frozenTimer);

        if(lightOff)
        {
            FadeInPhys(0x40,0);
        }

        //  while(!exitMenu)
        {
            localKey = key;
            localClick = Click;
            localJoyD = JoyD;

            if(!AntiRebond)
            {
                if(localKey == 0x1C || localClick) // enter
                {
                    switch(currentSelectedEntry)
                    {
                    case 0: // exit menu
                        exitMenu = 1;
                        break;
                    case 1: // save
                        if(makeSave(45))
                            exitMenu = 1; // fecha o menu para confirmar que salvou
                        break;
                    case 2: // load
                        if(restoreSave(46,1))
                        {
                            FlagInitView = 2;
                            RestoreTimerAnim();
                            //updateShaking();
                            return;
                        }
                        break;
                    case 3: // musica ligada/desligada
                        osystem_setMusicOn(!osystem_isMusicOn());
                        AntiRebond = 1;
                        break;
                    case 4: // efeitos sonoros ligados/desligados
                        osystem_setSoundOn(!osystem_isSoundOn());
                        AntiRebond = 1;
                        break;
                    case 6: // abandonar
                        cleanupAndExit();
                        exit(0);
                        break;
                    }
                }
                else
                {
                    if(localKey == 0x1B)
                    {
                        exitMenu = 1;
                    }
                    if(localJoyD == 1) // up
                    {
                        currentSelectedEntry--;

                        if(currentSelectedEntry<0)
                            currentSelectedEntry = 6;

                        AntiRebond = 1;
                    }
                    if(localJoyD == 2) // bottom
                    {
                        currentSelectedEntry++;

                        if(currentSelectedEntry>6)
                            currentSelectedEntry = 0;

                        AntiRebond = 1;
                    }
                }
            }
            else
            {
                if(!localKey && !localJoyD && !localClick)
                {
                    AntiRebond = 0;
                }
            }
        }

        osystem_flip(NULL);
    }

	//fadeOut(32,2);
	while(key || JoyD || Click)
	{
		process_events();
	}
	localKey = localClick = localJoyD = 0;
	FlagInitView = 2;
	RestoreTimerAnim();
}