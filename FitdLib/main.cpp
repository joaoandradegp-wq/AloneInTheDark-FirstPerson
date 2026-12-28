//////////////////////////
// FITD - Free in the Dark
//////////////////////////

// 22 septembre 2003 14:25

// seg002

#include "common.h"
#include "hybrid.h"
#include "anim2d.h"

#include <time.h>

#ifndef AITD_UE4
#include "bgfxGlue.h"
#include <bgfx/bgfx.h>
#endif

#include <array>
#include <filesystem>

extern "C" {
	extern char homePath[512];
}

FILE* Open(const char* filename, const char* mode) {
    std::filesystem::path path = std::filesystem::path(homePath) / filename;
    return fopen(path.string().c_str(), mode);
}

int AntiRebond;

int* currentCVarTable = NULL;

int getCVarsIdx(enumCVars searchedType) // TODO: optimize by reversing the table....
{
	for(int i=0;i<CVars.size();i++)
	{
		if(currentCVarTable[i] == -1)
		{
			ASSERT(0);
		}


		if(currentCVarTable[i] == searchedType)
			return i;
	}

	ASSERT(0);
	return 0;
}

int getCVarsIdx(int searchedType)
{
	return getCVarsIdx((enumCVars)searchedType);
}

const unsigned char defaultPalette[0x30] =
{
	0x00,
	0x00,
	0x00,
	0x3F,
	0x3F,
	0x3F,
	0x0C,
	0x0C,
	0x0E,
	0x30,
	0x2F,
	0x3F,
	0x23,
	0x2C,
	0x23,
	0x2A,
	0x1D,
	0x2A,
	0x2A,
	0x21,
	0x18,
	0x3F,
	0x05,
	0x2A,
	0x12,
	0x14,
	0x18,
	0x31,
	0x15,
	0x17,
	0x15,
	0x25,
	0x15,
	0x15,
	0x2F,
	0x3F,
	0x3F,
	0x22,
	0x15,
	0x2B,
	0x15,
	0x3F,
	0x3F,
	0x3F,
	0x21,
	0x3F,
	0x3F,
	0x3F
};

const unsigned char defaultPaletteAITD3[0x30]=
{
	0x00,
	0x00,
	0x00,
	0xFC,
	0xFC,
	0xFC,
	0x30,
	0x30,
	0x38,
	0xC0,
	0xBC,
	0xFC,
	0x78,
	0x58,
	0x3C,
	0x00,
	0x00,
	0x00,
	0xF0,
	0x70,
	0x10,
	0xFC,
	0xFC,
	0xFC,
	0x48,
	0x50,
	0x60,
	0xC4,
	0x54,
	0x5C,
	0x54,
	0x94,
	0x54,
	0x54,
	0xBC,
	0xFC,
	0xFC,
	0x88,
	0x54,
	0xAC,
	0x54,
	0xFC,
	0xFC,
	0xFC,
	0xFC,
	0xFC,
	0xFC,
	0xF8
};

void executeFoundLife(int objIdx)
{
	int var_2;
	int actorIdx;
	int lifeOffset;
	int currentActorIdx;
	int currentActorLifeIdx;
	int currentActorLifeNum;
	int foundLife;
	tObject* currentActorPtr;
	tObject* currentActorLifePtr;

	if(objIdx == -1)
		return;

	foundLife = ListWorldObjets[objIdx].foundLife;

	if(ListWorldObjets[objIdx].foundLife == -1)
		return;

	currentActorPtr = currentProcessedActorPtr;
	currentActorIdx = currentProcessedActorIdx;
	currentActorLifeIdx = currentLifeActorIdx;
	currentActorLifePtr = currentLifeActorPtr;
	currentActorLifeNum = currentLifeNum;

	if(currentLifeNum != -1)
	{
		lifeOffset = (currentLifePtr - HQR_Get(listLife,currentActorLifeNum))/2;
	}

	var_2 = 0;

	actorIdx = ListWorldObjets[objIdx].objIndex;

	if(actorIdx==-1)
	{
		tObject* currentActorEntryPtr = &ListObjets[NUM_MAX_OBJECT-1];
		int currentActorEntry = NUM_MAX_OBJECT-1;

		while(currentActorEntry>=0)
		{
			if(currentActorEntryPtr->indexInWorld == -1)
				break;

			currentActorEntryPtr--;
			currentActorEntry--;
		}

		if(currentActorEntry==-1) // no space, we will have to overwrite the last actor !
		{
			currentActorEntry = NUM_MAX_OBJECT-1;
			currentActorEntryPtr = &ListObjets[NUM_MAX_OBJECT-1];
		}

		actorIdx = currentActorEntry;
		var_2 = 1;

		currentProcessedActorPtr = &ListObjets[actorIdx];
		currentLifeActorPtr = &ListObjets[actorIdx];
		currentProcessedActorIdx = actorIdx;
		currentLifeActorIdx = actorIdx;

		currentProcessedActorPtr->indexInWorld = objIdx;
		currentProcessedActorPtr->life = -1;
		currentProcessedActorPtr->bodyNum = -1;
		currentProcessedActorPtr->objectType = 0;
		currentProcessedActorPtr->trackMode = -1;
		currentProcessedActorPtr->room = -1;
		currentProcessedActorPtr->lifeMode = -1;
		currentProcessedActorPtr->ANIM = -1;
	}

	processLife(foundLife, true);

	if(var_2)
	{
		currentProcessedActorPtr->indexInWorld = -1;
	}

	currentProcessedActorPtr = currentActorPtr;
	currentProcessedActorIdx = currentActorIdx;
	currentLifeActorIdx = currentActorLifeIdx;
	currentLifeActorPtr = currentActorLifePtr;

	if(currentActorLifeNum != -1)
	{
		currentLifeNum = currentActorLifeNum;
		currentLifePtr = HQR_Get(listLife,currentLifeNum) + lifeOffset * 2;
	}
}

void InitCopyBox(char* var0, char* var1)
{
	screenSm1 = var0;
	screenSm2 = var0;

	screenSm3 = var1;
	screenSm4 = var1;
	screenSm5 = var1;
}

void allocTextes(void)
{
	int currentIndex;
	u8* currentPosInTextes;
	int textCounter;
	int stringIndex;
	u8* stringPtr;
	int textLength;

	tabTextes = (textEntryStruct*)malloc(NUM_MAX_TEXT_ENTRY * sizeof(textEntryStruct)); // 2000 = 250 * 8

	ASSERT_PTR(tabTextes);

	if(!tabTextes)
	{
		fatalError(1,"TabTextes");
	}

	// setup languageNameString
	{
        for (int i=0; i<languageNameTable.size(); i++)
        {
            char tempString[20];

            strcpy(tempString, languageNameTable[i].c_str());
            strcat(tempString, ".PAK");

            if (fileExists(tempString))
            {
                languageNameString = languageNameTable[i].c_str();
                break;
            }
        }
	}

	if(!languageNameString.length())
	{
		printf("Unable to detect language file..\n");
		assert(0);
	}

	systemTextes = (u8*)CheckLoadMallocPak(languageNameString.c_str(), 0); // todo: use real language name
	textLength = getPakSize(languageNameString.c_str(), 0);

	for(currentIndex=0;currentIndex<NUM_MAX_TEXT_ENTRY;currentIndex++)
	{
		tabTextes[currentIndex].index = -1;
		tabTextes[currentIndex].textPtr = NULL;
		tabTextes[currentIndex].width = 0;
	}

	currentPosInTextes = systemTextes;

	textCounter = 0;

	while(currentPosInTextes<systemTextes+textLength)
	{
		currentIndex = *(currentPosInTextes++);

		if(currentIndex == 26)
			break;

		if(currentIndex == '@') // start of string marker
		{
			stringIndex = 0;

			while((currentIndex = *(currentPosInTextes++)) >= '0' && currentIndex <= '9') // parse string number
			{
				stringIndex = stringIndex * 10 + currentIndex - 48;
			}

			if(currentIndex == ':') // start of string
			{
				stringPtr = currentPosInTextes;

				do
				{
					currentPosInTextes ++;
				}while((unsigned char)*(currentPosInTextes-1) >= ' '); // detect the end of the string

				*(currentPosInTextes-1) = 0; // add the end of string

				tabTextes[textCounter].index = stringIndex;
				tabTextes[textCounter].textPtr = stringPtr;
				tabTextes[textCounter].width = ExtGetSizeFont(stringPtr);

				textCounter++;
			}

			if(currentIndex == 26)
			{
				return;
			}
		}
	}
}

void OpenProgram(void)
{
	//time_t ltime;
	FILE* fHandle;

	setupScreen();
	//setupInterrupt();
	//setupInterrupt2();
	//setupInterrupt3();

	//setupVideoMode();

//	time( &ltime );

//	srand(ltime);

	if(!initMusicDriver())
	{
		musicConfigured = 0;
		musicEnabled = 0;
	}

	// TODO: reverse sound init code


	aux = (char*)malloc(65068);
	if(!aux)
	{
		fatalError(1,"Aux");
	}

	aux2 = (char*)malloc(65068);
	if(!aux2)
	{
		fatalError(1,"Aux2");
	}

	InitCopyBox(aux2,logicalScreen);
	/*  InitCopyPlot(aux2);
	InitSpecialCopyPoly(aux2); */

    BufferAnim.resize(NB_BUFFER_ANIM);

    switch(g_gameId)
	{
	case AITD3:
        PtrFont = CheckLoadMallocPak("ITD_RESS", 1);
        break;
	case JACK:
	case AITD2:
		PtrFont = CheckLoadMallocPak("ITD_RESS", 1);
		break;
	case AITD1:
		PtrFont = CheckLoadMallocPak("ITD_RESS", 5);
		break;
    case TIMEGATE:
        PtrFont = CheckLoadMallocPak("ITD_RESS", 2);
        break;
	default:
		assert(0);
	}

	SetFont(PtrFont, 14);

	if(g_gameId == AITD1)
	{
		SetFontSpace(2,0);
	}
	else
	{
		SetFontSpace(2,1);
	}

	switch(g_gameId)
	{
	case JACK:
	case AITD2:
	case AITD3:
		{
			PtrCadre = CheckLoadMallocPak("ITD_RESS",0);
			break;
		}
	case AITD1:
		{
			PtrCadre = CheckLoadMallocPak("ITD_RESS",4);
			break;
		}
	}

	PtrPrioritySample = loadFromItd("PRIORITY.ITD");

    // read cvars definitions
    {
        fHandle = Open("DEFINES.ITD", "rb");
        if (!fHandle)
        {
            fatalError(0, "DEFINES.ITD");
        }
        for (int i = 0; i < CVars.size(); i++) {
            s16 cvarValue = 0;
            fread(&cvarValue, 2, 1, fHandle);
            CVars[i] = READ_BE_S16(&cvarValue);
        }
        fclose(fHandle);
    }

	allocTextes();

	//  if(musicConfigured)
	{
		listMus = HQR_InitRessource<char>("LISTMUS",110000,40);
	}

    char sampleFileName[256] = "";
    if (g_gameId == TIMEGATE)
    {
        strcpy(sampleFileName, "SAMPLES");
    }
    else
    {
        strcpy(sampleFileName, "LISTSAMP");
    }

	listSamp = HQR_InitRessource<char>(sampleFileName,64000,30);

	HQ_Memory = HQR_Init(10000,50);
}

void freeAll(void)
{
	/*  HQR_Free(hqrUnk);

	HQR_Free(listSamp);

	HQR_Free(listMus);

	free(languageData);

	free(tabTextes);

	free(priority);

	free(aitdBoxGfx);

	free(fontData);

	free(bufferAnim);

	if(aux != aux3)
	{
	free(aux);
	}

	free(aux2);*/

	//TODO: implement all the code that restore the interrupts & all
}

textEntryStruct* getTextFromIdx(int index)
{
	int currentIndex;

	for(currentIndex = 0; currentIndex < NUM_MAX_TEXT_ENTRY; currentIndex++)
	{
		if(tabTextes[currentIndex].index == index)
		{
			return(&tabTextes[currentIndex]);
		}
	}

	return(NULL);
}

void AffRect(int x1, int y1, int x2, int y2, char color) // fast recode. No RE
{
	int width = x2 - x1 + 1;
	int height = y2 - y1 + 1;

	char* dest = logicalScreen + y1*320 + x1;
	char* dest2 = (char*)uiLayer.data() + y1*320 + x1;

	int i;
	int j;

	for(i=0;i<height;i++)
	{
		for(j=0;j<width;j++)
		{
			*(dest++)= color;
			*(dest2++)= color;
		}

		dest += 320-width;
		dest2 += 320-width;
	}
}

void loadPalette(void)
{
    palette_t localPalette;

	if(g_gameId == AITD2)
	{
		//loadPakToPtr("ITD_RESS",59,aux);
	}
	else
	{
		LoadPak("ITD_RESS",3,aux);
	}
	copyPalette(aux,currentGamePalette);

	copyPalette(currentGamePalette,localPalette);
	//  fadeInSub1(localPalette);

	// to finish
}

void turnPageForward()
{
}

void turnPageBackward()
{
}

void readBook(int index, int type)
{
	SaveTimerAnim();

	switch(g_gameId)
	{
	case AITD1:
		AITD1_ReadBook(index, type);
		break;
	case JACK:
		JACK_ReadBook(index, type);
		break;
	case AITD2:
		AITD2_ReadBook(index, type);
		break;
	default:
		assert(0);

	}

	RestoreTimerAnim();
}

int Lire(int index, int startx, int top, int endx, int bottom, int demoMode, int color, int shadow)
{
	bool lastPageReached = false;
	u8 tabString[] = "    ";
	int firstpage = 1;
	int page = 0;
	int quit = 0;
	int previousPage = -1;
	int var_1C3;
	std::array<u8*, 100> ptrpage;
	int currentTextIdx;
	int maxStringWidth;
	u8* textPtr;

	SetFont(PtrFont, color);

	maxStringWidth = endx - startx + 4;

	int textIndexMalloc = HQ_Malloc(HQ_Memory,getPakSize(languageNameString.c_str(),index)+300);
	textPtr = (u8*)HQ_PtrMalloc(HQ_Memory, textIndexMalloc);

	if(!LoadPak( languageNameString.c_str(), index, (char*)textPtr))
	{
		fatalError(1, languageNameString.c_str() );
	}

    ptrpage.fill(nullptr);
	ptrpage[0] = textPtr;

	//  LastSample = -1;
	//  LastPriority = -1;

	while(!quit)
	{
		u8* ptrt;
		int currentTextY;
		FastCopyScreen(aux,logicalScreen);
		process_events();
		SetClip(startx,top,endx,bottom);

		uiLayer.fill(0);
		ptrt = ptrpage[page];

		currentTextY = top;
		lastPageReached = false;

		while(currentTextY <= bottom - 16)
		{
			int line_type = 1;
			int var_1BA = 0;
			int currentStringWidth;
			int currentTextX;

			regularTextEntryStruct* currentText = textTable;

			int numWordInLine = 0;

			int interWordSpace = 0;

            while (true) {
                while (*ptrt == '#')
                {
                    //char* var_1BE = var_1C2;
                    ptrt++;

                    switch (*(ptrt++))
                    {
                    case 'P': // page change
                    {
                        if (currentTextY > top) // Hu ?
                            goto pageChange;
                        break;
                    }
                    case 'T': // tab
                    {
                        currentText->textPtr = tabString;
                        currentText->width = ExtGetSizeFont(currentText->textPtr) + 3;
                        var_1BA += currentText->width;
                        numWordInLine++;
                        currentText++;
                        break;
                    }
                    case 'C': // center
                    {
                        line_type &= ~1;
                        line_type |= 8;
                        break;
                    }
                    case 'G': // print number
                    {
                        currentTextIdx = 0;

                        while (*ptrt >= '0' && *ptrt <= '9')
                        {
                            currentTextIdx = (currentTextIdx * 10 + *ptrt - 48);
                            ptrt++;
                        }

                        if (LoadPak("ITD_RESS", 9, aux2))
                        {
                            assert(0); // when is this used?
                            /*  var_C = printTextSub3(currentTextIdx,aux2);
                            var_A = printTextSub4(currentTextIdx,aux2);

                            if(currentTextY + var_A > bottom)
                            {
                            var_1C2 = var_1BE;

                            goto pageChange;
                            }
                            else
                            {
                            printTextSub5((((right-left)/2)+left)-var_C, currentTextY, currentTextIdx, aux2);
                            currentTextY = var_A;
                            }*/
                        }

                        break;
                    }
                    }
                }

                currentText->textPtr = ptrt;

                do
                {
                    var_1C3 = *((unsigned char*)ptrt++);
                } while (var_1C3 > ' '); // go to the end of the string

                *(ptrt - 1) = 0; // add end of string marker to cut the word

                currentStringWidth = ExtGetSizeFont(currentText->textPtr) + 3;

                if (currentStringWidth > maxStringWidth) {
                    quit = 1;
                    break;
                }

                if (var_1BA + currentStringWidth > maxStringWidth)
                {
                    ptrt = currentText->textPtr;
                    break;
                }

                currentText->width = currentStringWidth;
                var_1BA += currentStringWidth;

                numWordInLine++;
                currentText++;

                // eval the character that caused the 'end of word' state
                if (var_1C3 == 26) {
                    line_type &= ~1;
                    line_type |= 4;
                    lastPageReached = true;
                    break;
                }

                if (((var_1C3 == 13) || (var_1C3 == 0)) && (*ptrt < ' ')) {
                    ++ptrt;
                    if (*ptrt == 0xD)
                    {
                        ptrt += 2;
                        line_type &= ~1;
                        line_type |= 2;
                        break;
                    }
                    if (*ptrt == '#')
                    {
                        line_type &= ~1;
                        break;
                    }
                }
            }

            if(line_type & 1) // stretch words on line
            {
                interWordSpace = (maxStringWidth - var_1BA) / (numWordInLine-1);
            }

            currentText = textTable;

            if (line_type & 8) // center
            {
                currentTextX = startx + ((maxStringWidth - var_1BA) / 2);
            }
            else
            {
                currentTextX = startx;
            }

            for (int i = 0; i < numWordInLine; i++) {
                PrintFont(currentTextX, currentTextY, logicalScreen, currentText->textPtr);
                currentTextX += currentText->width + interWordSpace; // add inter word space
                currentText++;
            }
            currentTextIdx = 0;


            if (line_type & 2) // font size
            {
                currentTextY += 8;
            }

            currentTextY += 16;

            if (lastPageReached)
                break;
        }

        pageChange:
        if(lastPageReached)
		{
			*(ptrt-1) = 0x1A; // rewrite End Of Text
		}
		else
		{
			ptrpage[page+1] = ptrt;
		}

		if(demoMode == 0)
		{
			if(page>0)
			{
				AffSpfI(startx-19,185,12,PtrCadre);
			}

			if(!lastPageReached)
			{
				AffSpfI(endx+4,185,11,PtrCadre);
			}
		}

		if(demoMode == 2)
		{
			if(page>0)
			{
				AffSpfI(startx-3,191,13,PtrCadre);
			}

			if(!lastPageReached)
			{
				AffSpfI(endx-10,191,14,PtrCadre);
			}
		} 

		if(firstpage)
		{
			if(demoMode!=1)
			{
				osystem_CopyBlockPhys((unsigned char*)logicalScreen,0,0,320,200);
				FadeInPhys(16,0);
			}
			else
			{
				if(turnPageFlag)
				{
					turnPageForward();
				}
				else
				{
					osystem_CopyBlockPhys((unsigned char*)logicalScreen,0,0,320,200);
				}
			}

			firstpage = 0;
		}
		else
		{
			if(turnPageFlag)
			{
				if(previousPage<page)
				{
					turnPageForward();
				}
				else
				{
					turnPageBackward();
				}
			}
			else
			{
				osystem_CopyBlockPhys((unsigned char*)logicalScreen,0,0,320,200);
			}
		}

		osystem_drawBackground();

		if(demoMode!=1) // mode != 1: normal behavior (user can flip pages)
		{
			do
			{
				process_events();
			}while(key || JoyD || Click);

			while(1)
			{
				process_events();
				localKey = key;
				localJoyD = JoyD;
				localClick = Click;

				if((localKey==1) || localClick)
				{
					quit = 1;
					break;
				}

                if ((demoMode == 2) && (localKey == 0x1C)) {
                    quit = 1;
                    break;
                }

                // flip to next page
                if (JoyD & 0xA || localKey == 0x1C)
                {
                    if (!lastPageReached)
                    {
                        previousPage = page;
                        page++;

                        if (demoMode == 2)
                        {
                            playSound(CVars[getCVarsIdx(SAMPLE_PAGE)]);
                            LastSample = -1;
                            LastPriority = -1;
                        }
                        break;
                    }
                    else {
                        if (localKey == 0x1C) {
                            quit = 1;
                            break;
                        }
                    }
                }

                // flip to previous page
                if (JoyD & 5) {
                    if (page > 0) {
                        previousPage = page;
                        page--;
                        if (demoMode == 2)
                        {
                            playSound(CVars[getCVarsIdx(SAMPLE_PAGE)]);
                            LastSample = -1;
                            LastPriority = -1;
                        }
                        break;
                    }
                }
			}
		}
		else // Demo mode: pages automatically flips
		{
			unsigned int var_6;
			startChrono(&var_6);

			do
			{
				process_events();
				if(evalChrono(&var_6) > 300)
				{
					break;
				}
			}while(!key && !Click);

			if(key || Click)
			{
				quit = 1;
			}

			if(!lastPageReached)
			{
				page++;
				playSound(CVars[getCVarsIdx(SAMPLE_PAGE)]);
				LastSample = -1;
			}
			else
			{
				quit = 1;
				demoMode = 0;
			}
		}
	}

	HQ_Free_Malloc(HQ_Memory, textIndexMalloc);

	return(demoMode);
}

extern "C" {
	extern char homePath[512];
}

void LoadWorld(void)
{
	u8* pObjectData;
	u8* pObjectDataBackup;
	unsigned long int objectDataSize;
	FILE* fHandle;
	int i;
	int choosePersoBackup;

	char objectPath[512];
	strcpy(objectPath, homePath);
	strcat(objectPath, "OBJETS.ITD");
	fHandle = fopen(objectPath,"rb");
    if (!fHandle) {
        fatalError(0, "OBJETS.ITD");
    }

	fseek(fHandle,0,SEEK_END);
	objectDataSize = ftell(fHandle);
	fseek(fHandle,0,SEEK_SET);

	pObjectDataBackup = pObjectData = (u8*)malloc(objectDataSize);
	ASSERT(pObjectData);

	fread(pObjectData,objectDataSize,1,fHandle);
	fclose(fHandle);

	maxObjects = READ_LE_U16(pObjectData);
	pObjectData+=2;

    ListWorldObjets.resize(maxObjects);

	for(i=0;i<maxObjects;i++)
	{
		ListWorldObjets[i].objIndex = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].body = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].flags = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].typeZV = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].foundBody = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].foundName = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].foundFlag = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].foundLife = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].x = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].y = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].z = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].alpha = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].beta = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].gamma = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].stage = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].room = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].lifeMode = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].life = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].floorLife = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].anim = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].frame = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].animType = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].animInfo = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].trackMode = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].trackNumber = READ_LE_U16(pObjectData);
		pObjectData+=2;

		ListWorldObjets[i].positionInTrack = READ_LE_U16(pObjectData);
		pObjectData+=2;

		if(g_gameId >= JACK)
		{
			ListWorldObjets[i].mark = READ_LE_U16(pObjectData);
			pObjectData+=2;
		}
		ListWorldObjets[i].flags |= 0x20;
	}

	free(pObjectDataBackup);

	vars = (s16*)loadFromItd("VARS.ITD");

	varSize = fileSize;

	if(g_gameId == AITD1)
	{
		choosePersoBackup = CVars[getCVarsIdx(CHOOSE_PERSO)]; // backup hero selection
	}

	char definestPath[512];
	strcpy(definestPath, homePath);
	strcat(definestPath, "DEFINES.ITD");	

	fHandle = fopen(definestPath,"rb");
	if(!fHandle)
	{
		fatalError(0,"DEFINES.ITD");
	}

	///////////////////////////////////////////////
	{
        fread(&CVars[0], CVars.size(), 2, fHandle);
        fclose(fHandle);

		for(i=0;i< CVars.size();i++)
		{
			CVars[i] = ((CVars[i]&0xFF)<<8) | ((CVars[i]&0xFF00)>>8);
		}
	}
	//////////////////////////////////////////////

	if(g_gameId == AITD1)
	{
		CVars[getCVarsIdx(CHOOSE_PERSO)] = choosePersoBackup;
	}

	listLife = HQR_InitRessource<char>("LISTLIFE", 65000, 100);
	listTrack = HQR_InitRessource<char>("LISTTRAK", 20000, 100);
    if (g_gameId >= JACK) {
        HQ_Hybrides = HQR_InitRessource<sHybrid>("LISTHYB", 20000, 10); // TODO: recheck size for other games
    }

	// TODO: missing dos memory check here

	if(g_gameId == AITD1)
	{
        HQ_Bodys = HQR_InitRessource<sBody>(listBodySelect[CVars[getCVarsIdx(CHOOSE_PERSO)]], 37000, 50); // was calculated from free mem size
        HQ_Anims = HQR_InitRessource<sAnimation>(listAnimSelect[CVars[getCVarsIdx(CHOOSE_PERSO)]], 30000, 80); // was calculated from free mem size
	}
	else
	{
		HQ_Bodys = HQR_InitRessource<sBody>("LISTBODY", 37000, 50); // was calculated from free mem size
        HQ_Anims = HQR_InitRessource<sAnimation>("LISTANIM",30000, 80); // was calculated from free mem size

		HQ_Matrices = HQR_InitRessource<char>("LISTMAT",64000,5);
	}


	for(i=0;i<NUM_MAX_OBJECT;i++)
	{
		ListObjets[i].indexInWorld = -1;
	}

	if(g_gameId == AITD1)
	{
		currentWorldTarget = CVars[getCVarsIdx(WORLD_NUM_PERSO)];
	}
}

void initVarsSub1(void)
{
	int i;

	for(i=0;i<5;i++)
	{
		messageTable[i].string = NULL;
	}
}

void initVars()
{
	FlagGameOver = 0;

	currentInventory = 0;

	for(int i=0;i<NUM_MAX_INVENTORY;i++)
	{
		numObjInInventoryTable[i] = 0;
		inHandTable[i] = -1;
	}

	action = 0;

	genVar1 = genVar2;
	genVar3 = genVar4;

	NbPhysBoxs = 0;
	NbLogBoxs = 0;

	LastSample = -1;
	nextSample = -1;
	LastPriority = -1;
	currentMusic = -1;
	nextMusic = -1;

	lightOff = 0;
	lightVar2 = 0;

	currentCameraTargetActor = -1;
	currentWorldTarget = -1;

	statusScreenAllowed = 1;

	initVarsSub1();
}

void loadCamera(int cameraIdx)
{
	char name[16];
	int useSpecial = -1;

	sprintf(name,"CAMERA%02d",g_currentFloor);
	//strcat(name,".PAK");

	if(g_gameId == AITD1)
	{
		if(CVars[getCVarsIdx(KILLED_SORCERER)]==1)
		{
			switch(g_currentFloor)
			{
			case 6:
				{
					if(cameraIdx == 0)
					{
						useSpecial = AITD1_CAM06000;
					}
					if(cameraIdx == 5)
					{
						useSpecial = AITD1_CAM06005;
					}
					if(cameraIdx == 8)
					{
						useSpecial = AITD1_CAM06008;
					}
					break;
				}
			case 7:
				{
					if(cameraIdx == 0)
					{
						useSpecial = AITD1_CAM07000;
					}
					if(cameraIdx == 1)
					{
						useSpecial = AITD1_CAM07001;
					}
					break;
				}
			}
		}

		if(useSpecial != -1)
		{
			strcpy(name,"ITD_RESS");
			cameraIdx = useSpecial;
		}
	}

	if(!LoadPak(name,cameraIdx,aux))
	{
		fatalError(0,name);
	}

	if(g_gameId == AITD3)
	{
		//memmove(aux,aux+4,64000+0x300);
	}

	if(g_gameId >= JACK)
	{
		copyPalette(aux+64000,currentGamePalette);

		if(g_gameId == AITD3)
		{
            for (int i = 0; i < 16; i++) {
                currentGamePalette[i][0] = defaultPaletteAITD3[i * 3 + 0];
                currentGamePalette[i][1] = defaultPaletteAITD3[i * 3 + 1];
                currentGamePalette[i][2] = defaultPaletteAITD3[i * 3 + 2];
            }
		}
		else
		{
            for (int i = 0; i < 16; i++) {
                currentGamePalette[i][0] = defaultPalette[i * 3 + 0];
                currentGamePalette[i][1] = defaultPalette[i * 3 + 1];
                currentGamePalette[i][2] = defaultPalette[i * 3 + 2];
            }
		}
        convertPaletteIfRequired(currentGamePalette);

		osystem_setPalette(&currentGamePalette);
	}
}

struct sMaskStruct
{
	u16 x1;
	u16 y1;
	u16 x2;
	u16 y2;
	u16 deltaX;
	u16 deltaY;

	std::array<u8, 320*200> mask;
};

std::vector<std::vector<sMaskStruct>> g_maskBuffers;

void loadMask(int cameraIdx)
{
    if (g_gameId == TIMEGATE)
        return;

	char name[16];

    sprintf(name, "MASK%02d", g_currentFloor);

	if(g_MaskPtr)
	{
		free(g_MaskPtr);
	}

	g_MaskPtr = (unsigned char*)loadPak(name,cameraIdx);

    g_maskBuffers.clear();
    g_maskBuffers.resize(cameraDataTable[NumCamera]->numViewedRooms);
	for(int i=0; i<cameraDataTable[NumCamera]->numViewedRooms; i++)
	{
		cameraViewedRoomStruct* pRoomView = &cameraDataTable[NumCamera]->viewedRoomTable[i];
		unsigned char* pViewedRoomMask = g_MaskPtr + READ_LE_U32(g_MaskPtr + i*4);

        g_maskBuffers[i].reserve(pRoomView->masks.size());
		for(int j=0; j<pRoomView->masks.size(); j++)
		{
            sMaskStruct* pDestMask = &g_maskBuffers[i].emplace_back();
			unsigned char* pMaskData = pViewedRoomMask + READ_LE_U32(pViewedRoomMask + j*4);

            pDestMask->mask.fill(0);

			pDestMask->x1 = READ_LE_U16(pMaskData);
			pMaskData += 2;
			pDestMask->y1 = READ_LE_U16(pMaskData);
			pMaskData += 2;
			pDestMask->x2 = READ_LE_U16(pMaskData);
			pMaskData += 2;
			pDestMask->y2 = READ_LE_U16(pMaskData);
			pMaskData += 2;
			pDestMask->deltaX = READ_LE_U16(pMaskData);
			pMaskData += 2;
			pDestMask->deltaY = READ_LE_U16(pMaskData);
			pMaskData += 2;

			assert(pDestMask->deltaX == pDestMask->x2 - pDestMask->x1 + 1);
			assert(pDestMask->deltaY == pDestMask->y2 - pDestMask->y1 + 1);

			for(int k=0; k<pDestMask->deltaY; k++)
			{
				u16 uNumEntryForLine = READ_LE_U16(pMaskData);
				pMaskData += 2;

				unsigned char* pSourceBuffer = (unsigned char*)aux;

				int offset = pDestMask->x1 + pDestMask->y1 * 320 + k * 320;

				for(int l=0; l<uNumEntryForLine; l++)
				{
					unsigned char uNumSkip = *(pMaskData++);
					unsigned char uNumCopy = *(pMaskData++);

					offset += uNumSkip;

					for(int m=0; m<uNumCopy; m++)
					{						
                        pDestMask->mask[offset] = 0xFF;
						offset++;
					}
				}
			}

			osystem_createMask(pDestMask->mask, i, j, pDestMask->x1, pDestMask->y1, pDestMask->x2, pDestMask->y2);
		}
	}
}

void fillpoly(s16 * datas, int n, unsigned char c);
extern unsigned char* polyBackBuffer;

void createAITD1Mask()
{
	for(int viewedRoomIdx=0; viewedRoomIdx<cameraDataTable[NumCamera]->numViewedRooms; viewedRoomIdx++)
	{
		cameraViewedRoomStruct* pcameraViewedRoomData = &cameraDataTable[NumCamera]->viewedRoomTable[viewedRoomIdx];

		char* data2 = room_PtrCamera[NumCamera] + pcameraViewedRoomData->offsetToMask;
		char* data = data2;
		data+=2;

		int numMask = *(s16*)(data2);

		for(int maskIdx=0;maskIdx<numMask;maskIdx++)
		{
            sMaskStruct theMaskStruct;
            sMaskStruct* pDestMask = &theMaskStruct;
            pDestMask->mask.fill(0);
            polyBackBuffer = pDestMask->mask.data();

			int numMaskZone = READ_LE_U16(data);
			char* src = data2 + READ_LE_U16(data+2);

            int minX = 319;
            int maxX = 0;
            int minY = 199;
            int maxY = 0;

			/*if(isBgOverlayRequired( actorPtr->zv.ZVX1 / 10, actorPtr->zv.ZVX2 / 10,
			actorPtr->zv.ZVZ1 / 10, actorPtr->zv.ZVZ2 / 10,
			data+4,
			*(s16*)(data) ))*/
			{
				int numMaskPoly = READ_LE_U16(src);
				src += 2;

				for(int maskPolyIdx=0;maskPolyIdx<numMaskPoly;maskPolyIdx++)
				{
					int numPoints = READ_LE_U16(src);
					src+=2;

					memcpy(cameraBuffer, src, numPoints*4);

					fillpoly((short*)src, numPoints, 0xFF);

                    for (int verticeId = 0; verticeId <numPoints; verticeId++)
                    {
                        short verticeX = *(short*)(src + verticeId * 4 + 0);
                        short verticeY = *(short*)(src + verticeId * 4 + 2);

                        minX = std::min<int>(minX, verticeX);
                        minY = std::min<int>(minY, verticeY);
                        maxX = std::max<int>(maxX, verticeX);
                        maxY = std::max<int>(maxY, verticeY);
                    }

					src+=numPoints*4;
					//drawBgOverlaySub2(param);
				}

				//      blitOverlay(src);

                polyBackBuffer = nullptr;

			}

			osystem_createMask(pDestMask->mask, viewedRoomIdx, maskIdx, minX-1, minY-1, maxX+1, maxY+1);

			int numOverlay = READ_LE_U16(data);
			data+=2;
			data+=((numOverlay*4)+1)*2;
		}

		/*		unsigned char* pViewedRoomMask = g_MaskPtr + READ_LE_U32(g_MaskPtr + i*4);

		for(int j=0; j<pRoomView->numMask; j++)
		{
		unsigned char* pMaskData = pViewedRoomMask + READ_LE_U32(pViewedRoomMask + j*4);

		maskStruct* pDestMask = &g_maskBuffers[i][j];

		memset(pDestMask->mask, 0, 320*200);

		pDestMask->x1 = READ_LE_U16(pMaskData);
		pMaskData += 2;
		pDestMask->y1 = READ_LE_U16(pMaskData);
		pMaskData += 2;
		pDestMask->x2 = READ_LE_U16(pMaskData);
		pMaskData += 2;
		pDestMask->y2 = READ_LE_U16(pMaskData);
		pMaskData += 2;
		pDestMask->deltaX = READ_LE_U16(pMaskData);
		pMaskData += 2;
		pDestMask->deltaY = READ_LE_U16(pMaskData);
		pMaskData += 2;

		assert(pDestMask->deltaX == pDestMask->x2 - pDestMask->x1 + 1);
		assert(pDestMask->deltaY == pDestMask->y2 - pDestMask->y1 + 1);

		for(int k=0; k<pDestMask->deltaY; k++)
		{
		u16 uNumEntryForLine = READ_LE_U16(pMaskData);
		pMaskData += 2;

		unsigned char* pDestBuffer = pDestMask->mask;
		unsigned char* pSourceBuffer = (unsigned char*)aux;

		int offset = pDestMask->x1 + pDestMask->y1 * 320 + k * 320;

		for(int l=0; l<uNumEntryForLine; l++)
		{
		unsigned char uNumSkip = *(pMaskData++);
		unsigned char uNumCopy = *(pMaskData++);

		offset += uNumSkip;

		for(int m=0; m<uNumCopy; m++)
		{						
		pDestBuffer[offset] = 0xFF;
		offset++;
		}
		}
		}

		osystem_createMask(pDestMask->mask, i, j, (unsigned char*)aux, pDestMask->x1, pDestMask->y1, pDestMask->x2, pDestMask->y2);
		}*/
	}

	polyBackBuffer = NULL;
}


void SetAngleCamera(int x, int y, int z)
{
	transformX = x&0x3FF;
	if(transformX)
	{
		transformXCos = cosTable[transformX];
		transformXSin = cosTable[(transformX+0x100)&0x3FF];
		transformUseX = true;
	}
	else
	{
		transformUseX = false;
	}

	transformY = y&0x3FF;
	if(transformY)
	{
		transformYCos = cosTable[transformY];
		transformYSin = cosTable[(transformY+0x100)&0x3FF];
		transformUseY = true;
	}
	else
	{
		transformUseY = false;
	}

	transformZ = z&0x3FF;
	if(transformZ)
	{
		transformZCos = cosTable[transformZ];
		transformZSin = cosTable[(transformZ+0x100)&0x3FF];
		transformUseZ = true;
	}
	else
	{
		transformUseZ = false;
	}
}

void SetPosCamera(int x, int y, int z)
{
	translateX = x;
	translateY = y;
	translateZ = z;
}

void SetProjection(int centerX, int centerY, int x, int y, int z)
{
	cameraCenterX = centerX;
	cameraCenterY = centerY;

	cameraPerspective = x;
	cameraFovX = y;
	cameraFovY = z;
}

int isInViewList(int value)
{
	char* ptr = currentCameraVisibilityList;
	int var;

	while((var=*(ptr++))!=-1)
	{
		if(value == var)
		{
			return(1);
		}
	}

	return(0);
}

// setup visibility list
void InitViewedRoomList()
{
	u32 i;
	int j;
	int var_10;

	char* dataTabPos = currentCameraVisibilityList;

	*dataTabPos = -1;

	// visibility list: add linked rooms
	for(i=0;i<roomDataTable[currentRoom].numSceZone;i++)
	{
		if(roomDataTable[currentRoom].sceZoneTable[i].type == 0)
		{
			var_10 = roomDataTable[currentRoom].sceZoneTable[i].parameter;
			if(!isInViewList(var_10))
			{
				*(dataTabPos++) = var_10;
				*(dataTabPos) = -1;
			}
		}
	}

	// visibility list: add room seen by the current camera
	for(j=0;j<cameraDataTable[NumCamera]->numViewedRooms;j++)
	{
		if(!isInViewList(cameraDataTable[NumCamera]->viewedRoomTable[j].viewedRoomIdx))
		{
			*(dataTabPos++) = (char)cameraDataTable[NumCamera]->viewedRoomTable[j].viewedRoomIdx;
			*(dataTabPos) = -1;
		}
	}
}

void DeleteObjet(int index) // remove actor
{
	tObject *actorPtr = &ListObjets[index];

	if(actorPtr->indexInWorld == -2) // flow
	{
		actorPtr->indexInWorld = -1;

		if(actorPtr->ANIM == 4 )
		{
			CVars[getCVarsIdx(FOG_FLAG)] = 0;
		}

		HQ_Free_Malloc(HQ_Memory,actorPtr->frame);
	}
	else
	{
		if(actorPtr->indexInWorld >= 0)
		{
			tWorldObject* objectPtr = &ListWorldObjets[actorPtr->indexInWorld];

			objectPtr->objIndex = -1;
			actorPtr->indexInWorld = -1;

			objectPtr->body = actorPtr->bodyNum;
			objectPtr->anim = actorPtr->ANIM;
			objectPtr->frame = actorPtr->frame;
			objectPtr->animType = actorPtr->animType;
			objectPtr->animInfo = actorPtr->animInfo;
			objectPtr->flags = actorPtr->objectType & ~AF_BOXIFY;
			objectPtr->flags |= AF_SPECIAL * actorPtr->dynFlags; // ugly hack, need rewrite
			objectPtr->life = actorPtr->life;
			objectPtr->lifeMode = actorPtr->lifeMode;
			objectPtr->trackMode = actorPtr->trackMode;

			if(objectPtr->trackMode)
			{
				objectPtr->trackNumber = actorPtr->trackNumber;
				objectPtr->positionInTrack = actorPtr->positionInTrack;
				if(g_gameId != AITD1)
				{
					objectPtr->mark = actorPtr->MARK;
				}
			}

			objectPtr->x = actorPtr->roomX + actorPtr->stepX;
			objectPtr->y = actorPtr->roomY + actorPtr->stepY;
			objectPtr->z = actorPtr->roomZ + actorPtr->stepZ;

			objectPtr->alpha = actorPtr->alpha;
			objectPtr->beta = actorPtr->beta;
			objectPtr->gamma = actorPtr->gamma;

			objectPtr->stage = actorPtr->stage;
			objectPtr->room = actorPtr->room;

			FlagGenereAffList = 1;
		}
	}
}

bool pointRotateEnable = true;

int pointRotateCosX;
int pointRotateSinX;
int pointRotateCosY;
int pointRotateSinY;
int pointRotateCosZ;
int pointRotateSinZ;

void setupPointRotate(int alpha, int beta, int gamma)
{
	pointRotateEnable = true;

	pointRotateCosX = cosTable[alpha&0x3FF];
	pointRotateSinX = cosTable[((alpha&0x3FF) + 0x100) & 0x3FF];

	pointRotateCosY = cosTable[beta&0x3FF];
	pointRotateSinY = cosTable[((beta&0x3FF) + 0x100) & 0x3FF];

	pointRotateCosZ = cosTable[gamma&0x3FF];
	pointRotateSinZ = cosTable[((gamma&0x3FF) + 0x100) & 0x3FF];
}

void pointRotate(int x, int y, int z, int* destX, int* destY, int* destZ)
{
	if(pointRotateEnable)
	{
		{
			int tempX = x;
			int tempY = y;
			x = ((((tempX * pointRotateSinZ) - ( tempY * pointRotateCosZ)))>>16)<<1;
			y = ((((tempX * pointRotateCosZ) + ( tempY * pointRotateSinZ)))>>16)<<1;
		}

		{
			int tempX = x;
			int tempZ = z;

			x = ((((tempX * pointRotateSinY) - (tempZ * pointRotateCosY)))>>16)<<1;
			z = ((((tempX * pointRotateCosY) + (tempZ * pointRotateSinY)))>>16)<<1;
		}

		{
			int tempY = y;
			int tempZ = z;
			y = ((((tempY * pointRotateSinX ) - (tempZ * pointRotateCosX)))>>16)<<1;
			z = ((((tempY * pointRotateCosX ) + (tempZ * pointRotateSinX)))>>16)<<1;
		}

		*destX = x;
		*destY = y;
		*destZ = z;
	}
}

void CopyZV(ZVStruct* source, ZVStruct* dest)
{
	memcpy(dest,source,sizeof(ZVStruct));
}

void RefreshAux2(void)
{
	FastCopyScreen(aux,aux2);

	//TODO: implementer la suite
}

void InitDeplacement(int trackMode, int trackNumber)
{
	currentProcessedActorPtr->trackMode = trackMode;

	switch(trackMode)
	{
	case 2:
		{
			currentProcessedActorPtr->trackNumber = trackNumber;
			currentProcessedActorPtr->MARK = -1;
			break;
		}
	case 3:
		{
			currentProcessedActorPtr->trackNumber = trackNumber;
			currentProcessedActorPtr->positionInTrack = 0;
			currentProcessedActorPtr->MARK = -1;
			break;
		}
	}
}

s16 ObjSalleRel = 0;

int IsInCamera(int roomNumber)
{
	int numZone = cameraDataTable[NumCamera]->numViewedRooms;

	for(int i=0;i<numZone;i++)
	{
		if(cameraDataTable[NumCamera]->viewedRoomTable[i].viewedRoomIdx == roomNumber)
		{
			ObjSalleRel = i;
			return(1);
		}
	}

	ObjSalleRel = -1;

	return 0;
}

int IsInCamRectTestAITD2(int X, int Z) // TODO: not 100% exact
{
	// if(changeCameraSub1(X,X,Z,Z,&cameraDataTable[currentCamera]->cameraZoneDefTable[cameraVisibilityVar]))
	return 1;

	return 0;
}

void updateAllActorAndObjectsAITD2()
{
    for (int i = 0; i < NUM_MAX_OBJECT; i++)
    {
        tObject* pObject = &ListObjets[i];

        if (pObject->indexInWorld == -1)
        {
            continue;
        }

        pObject->lifeMode &= ~4;

        if (pObject->stage == g_currentFloor)
        {
            switch (pObject->lifeMode)
            {
            case 0: // OFF
                break;
            case 1: // STAGE
                continue;
            case 2: // ROOM
                if (pObject->room == currentRoom)
                {
                    continue;
                }
                break;
            case 3: // CAMERA
                if (isInViewList(pObject->room))
                {
                    continue;
                }
                break;
            default:
                break;
            }

            if (pObject->bodyNum != -1)
            {
                if (IsInCamera(pObject->room))
                {
                    if (IsInCamRectTestAITD2(pObject->roomX + pObject->stepX, pObject->roomZ + pObject->stepZ))
                    {
                        pObject->lifeMode |= 4;
                        continue;
                    }
                }
            }
        }
        DeleteObjet(i);
    }

    for (int i = 0; i < maxObjects; i++)
    {
        tWorldObject* currentObject = &ListWorldObjets[i];

        if (currentObject->objIndex != -1)
        {
            if (currentWorldTarget == i)
            {
                currentCameraTargetActor = currentObject->objIndex;
            }
            continue;
        }

        if (currentObject->stage != g_currentFloor)
            continue;

        bool isOk = false;
        switch (currentObject->lifeMode & 3)
        {
        case 0: // OFF
            isOk = false;
            break;
        case 1: // STAGE
            isOk = true;
            break;
        case 3: // CAMERA
            if (!isInViewList(currentObject->room))
            {
                isOk = false;
            }
            else
            {
                isOk = true;
            }
            break;
        case 2: // ROOM
            if (currentObject->room != currentRoom)
            {
                isOk = false;
            }
            else
            {
                isOk = true;
            }
            break;
        }

        if (!isOk) {
            if ((currentObject->body == -1) || (!IsInCamera(currentObject->room)) || (!IsInCamRectTestAITD2(currentObject->x, currentObject->z)))
            {
                continue;
            }
            else {
                currentObject->lifeMode |= 4;
            }
        }

        currentObject->objIndex = InitObjet(currentObject->body, currentObject->typeZV, currentObject->foundName,
            currentObject->flags & ~AF_SPECIAL,
            currentObject->x, currentObject->y, currentObject->z,
            currentObject->stage, currentObject->room,
            currentObject->alpha, currentObject->beta, currentObject->gamma,
            currentObject->anim,
            currentObject->frame, currentObject->animType, currentObject->animInfo);

        if (currentObject->objIndex != -1)
        {
            currentProcessedActorPtr = &ListObjets[currentObject->objIndex];
            currentProcessedActorIdx = currentObject->objIndex;

            if (currentWorldTarget == i)
            {
                currentCameraTargetActor = currentProcessedActorIdx;
            }

            currentProcessedActorPtr->dynFlags = (currentObject->flags & 0x20) / 0x20; // recheck
            currentProcessedActorPtr->life = currentObject->life;
            currentProcessedActorPtr->lifeMode = currentObject->lifeMode;

            currentProcessedActorPtr->indexInWorld = i;

            InitDeplacement(currentObject->trackMode, currentObject->trackNumber);

            currentProcessedActorPtr->positionInTrack = currentObject->positionInTrack;

            if (g_gameId != AITD1)
            {
                currentProcessedActorPtr->MARK = currentObject->mark;
            }

            FlagGenereAffList = 1;
        }
    }
    //FlagGenereActiveList = true;
}
					

void GenereActiveList()
{
	if(g_gameId > JACK)
	{
		updateAllActorAndObjectsAITD2();
		return;
	}

	for(int i=0;i<NUM_MAX_OBJECT;i++)
	{
        tObject* currentActor = &ListObjets[i];
        if (currentActor->indexInWorld == -1)
            continue;

		if(currentActor->stage == g_currentFloor)
		{
			if(currentActor->life != -1)
			{
				switch(currentActor->lifeMode)
				{
				case 0: // STAGE
                    continue;
				case 1: // ROOM
					if(currentActor->room == currentRoom)
					{
                        continue;
					}
					break;
				case 2: // CAMERA
					if(isInViewList(currentActor->room))
					{
                        continue;
					}
					break;
				default:
					{
						break;
					}
				}
			}
			else
			{
				if(isInViewList(currentActor->room))
				{
                    continue;
				}
			}
		}

        DeleteObjet(i);
	}

	for(int i=0;i<maxObjects;i++)
	{
        tWorldObject* currentObject = &ListWorldObjets[i];
		if(currentObject->objIndex != -1) {
			if(currentWorldTarget == i)
			{
				currentCameraTargetActor = currentObject->objIndex;
			}
            continue;
		}

        if (currentObject->stage != g_currentFloor) {
            continue;
        }

        if (currentObject->life != -1)
        {
            switch (currentObject->lifeMode)
            {
            case -1:
                continue;

            case 0: // Stage
                break;

            case 1: // Room
                if (currentObject->room != currentRoom)
                {
                    continue;
                }
                break;
            case 2: // Camera
                if (!isInViewList(currentObject->room))
                {
                    continue;
                }
                break;
            }
        }
        else
        {
            if (!isInViewList(currentObject->room)) {
                continue;
            }
        }

        currentObject->objIndex = InitObjet( currentObject->body, currentObject->typeZV, currentObject->foundName,
				currentObject->flags & ~AF_SPECIAL,
				currentObject->x, currentObject->y, currentObject->z,
				currentObject->stage, currentObject->room,
				currentObject->alpha, currentObject->beta, currentObject->gamma,
				currentObject->anim,
				currentObject->frame, currentObject->animType, currentObject->animInfo);

		if(currentObject->objIndex != -1)
		{
			currentProcessedActorPtr = &ListObjets[currentObject->objIndex];
			currentProcessedActorIdx = currentObject->objIndex;

			if(currentWorldTarget == i)
			{
				currentCameraTargetActor = currentProcessedActorIdx;
			}

			currentProcessedActorPtr->dynFlags = (currentObject->flags & 0x20) / 0x20; // recheck
			currentProcessedActorPtr->life = currentObject->life;
			currentProcessedActorPtr->lifeMode = currentObject->lifeMode;

			currentProcessedActorPtr->indexInWorld = i;

			InitDeplacement(currentObject->trackMode, currentObject->trackNumber);

			currentProcessedActorPtr->positionInTrack = currentObject->positionInTrack;

			FlagGenereAffList = 1;
		}
	}

	//  FlagGenereActiveList = 0;

	//TODO: object update
}

int checkActorInRoom(int room)
{
	int i;

	for(i=0;i<cameraDataTable[NumCamera]->numViewedRooms;i++)
	{
		if(cameraDataTable[NumCamera]->viewedRoomTable[i].viewedRoomIdx == room)
		{
			return(1);
		}
	}

	return(0);
}

void GenereAffList()
{
	NbAffObjets = 0;

	for(int i=0;i< ListObjets.size();i++)
	{
        tObject* actorPtr = &ListObjets[i];
		if(actorPtr->indexInWorld != -1 && actorPtr->bodyNum != -1)
		{
			extern bool g_firstPerson;
			if(g_firstPerson || checkActorInRoom(actorPtr->room))
			{
				Index[NbAffObjets] = i;
				if(!(actorPtr->objectType & (AF_SPECIAL & AF_ANIMATED)))
				{
					actorPtr->objectType |= AF_BOXIFY;
					//  FlagRefreshAux2 = 1;
				}
				NbAffObjets++;
			}
		}
	}
}

void InitView()
{
	int x;
	int y;
	int z;

	SaveTimerAnim();

    resetAnim2D();

	NumCamera = NewNumCamera;

	assert(NewNumCamera < roomDataTable[currentRoom].numCameraInRoom);

	loadCamera(roomDataTable[currentRoom].cameraIdxTable[NewNumCamera]);
	if(g_gameId >= JACK)
	{  
		loadMask(roomDataTable[currentRoom].cameraIdxTable[NewNumCamera]);
	}
	else
	{
		createAITD1Mask();
	}
	cameraBackgroundChanged = true;

    if (g_gameId >= JACK) {
        load2dAnims(roomDataTable[currentRoom].cameraIdxTable[NewNumCamera]);
    }

    cameraDataStruct* pCamera = cameraDataTable[NumCamera];

	SetAngleCamera(pCamera->alpha,pCamera->beta,pCamera->gamma);

#ifdef FITD_DEBUGGER
	if(debuggerVar_topCamera)
		SetAngleCamera(0x100,0,0);
#endif

	x = (pCamera->x - roomDataTable[currentRoom].worldX)*10;
	y = (roomDataTable[currentRoom].worldY - pCamera->y)*10;
	z = (roomDataTable[currentRoom].worldZ - pCamera->z)*10;

#ifdef FITD_DEBUGGER
	if(debuggerVar_topCamera)
	{
		if(currentCameraTargetActor != -1)
		{
			x = ListObjets[currentCameraTargetActor].worldX + ListObjets[currentCameraTargetActor].stepX;
			y = debufferVar_topCameraZoom;
			z = ListObjets[currentCameraTargetActor].worldZ + ListObjets[currentCameraTargetActor].stepZ;
		}
	}
#endif
	SetPosCamera(x,y,z); // setup camera position

	SetProjection(160,100,pCamera->focal1,pCamera->focal2,pCamera->focal3); // setup projection

#ifdef FITD_DEBUGGER
	if(debuggerVar_topCamera)
		SetProjection(160,100,1000,100,100);
#endif

	InitViewedRoomList();
	GenereActiveList();
	GenereAffList();
	//  TriListObjet();
	RefreshAux2();
	/*  InitScreenCoors();
	*/
	if(FlagInitView==2)
	{
		flagRedraw = 2;
	}
	else
	{
		if(flagRedraw!=2)
		{
			flagRedraw = 1;
		}
	}

	FlagInitView = 0;
	RestoreTimerAnim();

    for (int i = 0; i < currentCameraZoneList[NumCamera]->hybrids.size(); i++) {
        startAnim2d(i);
    }
}

s16 GiveDistance2D(int x1, int z1, int x2, int z2)
{
	//int axBackup = x1;
	x1 -= x2;
	if((s16)x1 < 0)
	{
		x1 = -(s16)x1;
	}

	z1 -= z2;
	if((s16)z1 < 0)
	{
		z1 = -(s16)z1;
	}

	if((x1+z1)> 0xFFFF)
	{
		return(0x7D00);
	}
	else
	{
		return(x1+z1);
	}
}

void InitRealValue(s16 startValue, s16 endValue, s16 time, RealValue* realValue)
{
	realValue->startValue = startValue;
	realValue->endValue = endValue;
	realValue->numSteps = time;
	realValue->memoTicks = timer;
}

s16 updateActorRotation(RealValue* rotatePtr)
{
	int timeDif;
	int angleDif;

	if(!rotatePtr->numSteps)
		return(rotatePtr->endValue);

	timeDif = timer - rotatePtr->memoTicks;

	if(timeDif>rotatePtr->numSteps)
	{
		rotatePtr->numSteps = 0;
		return(rotatePtr->endValue);
	}

	angleDif = (rotatePtr->endValue&0x3FF) - (rotatePtr->startValue&0x3FF);

	if(angleDif<=0x200)
	{
		if(angleDif>=-0x200)
		{
			int angle = (rotatePtr->endValue&0x3FF) - (rotatePtr->startValue&0x3FF);
			return (rotatePtr->startValue&0x3FF) + (angle*timeDif)/rotatePtr->numSteps;
		}
		else
		{
			s16 angle = ((rotatePtr->endValue&0x3FF)+0x400) - ((rotatePtr->startValue&0x3FF));
			return (((rotatePtr->startValue&0x3FF)) + ((angle*timeDif)/rotatePtr->numSteps));
		}
	}
	else
	{
		int angle = (rotatePtr->endValue&0x3FF) - ((rotatePtr->startValue&0x3FF)+0x400);
		return ((angle*timeDif)/rotatePtr->numSteps) + ((rotatePtr->startValue&0x3FF));
	}
}

void removeFromBGIncrust(int actorIdx)
{
	tObject* actorPtr = &ListObjets[actorIdx];

	actorPtr->objectType &= ~AF_BOXIFY;

	//  FlagRefreshAux2 = 1;

	BBox3D1 = actorPtr->screenXMin;

	if(BBox3D1 > -1)
	{
		BBox3D2 = actorPtr->screenYMin;
		BBox3D3 = actorPtr->screenXMax;
		BBox3D4 = actorPtr->screenYMax;

		//deleteSubSub();
	}
}

int findObjectInInventory(int objIdx)
{
	for(int i=0;i<numObjInInventoryTable[currentInventory];i++)
	{
		if(inventoryTable[currentInventory][i] == objIdx)
		{
			return(i);
		}
	}

	return(-1);
}

void DeleteInventoryObjet(int objIdx)
{
	int inventoryIdx;

	inventoryIdx = findObjectInInventory(objIdx);

	if(inventoryIdx != -1)
	{
		memmove(&inventoryTable[currentInventory][inventoryIdx],&inventoryTable[currentInventory][inventoryIdx+1],(30-inventoryIdx-1)*2);

		numObjInInventoryTable[currentInventory]--;
	}

	ListWorldObjets[objIdx].foundFlag &= 0x7FFF;
}

void deleteObject(int objIdx)
{
	tWorldObject* objPtr;
	int actorIdx;
	tObject* actorPtr;

	objPtr = &ListWorldObjets[objIdx];
	actorIdx = objPtr->objIndex;

	if(actorIdx != -1)
	{
		actorPtr = &ListObjets[actorIdx];

		actorPtr->room = -1;
		actorPtr->stage = -1;

		//    FlagGenereActiveList = 1;

		if(actorPtr->objectType & AF_BOXIFY)
		{
			removeFromBGIncrust(actorIdx);
		}
	}

	objPtr->room = -1;
	objPtr->stage = -1;

	DeleteInventoryObjet(objIdx);
}

#ifdef FITD_DEBUGGER
void line(int x1, int y1, int x2, int y2, char c);

void drawProjectedLine(s32 x1s, s32 y1s, s32 z1s, s32 x2s, s32 y2s, s32 z2s,int c)
{
	float x1 = (float)x1s;
	float x2 = (float)x2s;
	float y1 = (float)y1s;
	float y2 = (float)y2s;
	float z1 = (float)z1s;
	float z2 = (float)z2s;

	float transformedX1;
	float transformedX2;

	float transformedY1;
	float transformedY2;

	x1 -= translateX;
	x2 -= translateX;

#if !defined(AITD_UE4)
	y1 -= translateY;
	y2 -= translateY;
#endif

	z1 -= translateZ;
	z2 -= translateZ;

#if defined(AITD_UE4)
    osystem_draw3dLine(x1, y1, z1, x2, y2, z2, c);
#else
	transformPoint(&x1,&y1,&z1);
	transformPoint(&x2,&y2,&z2);

	z1 += cameraPerspective;
	z2 += cameraPerspective;

	transformedX1 = ((x1 * cameraFovX) / (float)z1) + cameraCenterX;
	transformedX2 = ((x2 * cameraFovX) / (float)z2) + cameraCenterX;

	transformedY1 = ((y1 * cameraFovY) / (float)z1) + cameraCenterY;
	transformedY2 = ((y2 * cameraFovY) / (float)z2) + cameraCenterY;

	if(z1>0 && z2>0)
		osystem_draw3dLine(transformedX1,transformedY1,z1,transformedX2,transformedY2,z2,c);
#endif
}

void drawZv(const ZVStruct& localZv) {
    // bottom
    drawProjectedLine(localZv.ZVX1, localZv.ZVY2, localZv.ZVZ1, localZv.ZVX1, localZv.ZVY2, localZv.ZVZ2, 10);
    drawProjectedLine(localZv.ZVX1, localZv.ZVY2, localZv.ZVZ2, localZv.ZVX2, localZv.ZVY2, localZv.ZVZ2, 10);
    drawProjectedLine(localZv.ZVX2, localZv.ZVY2, localZv.ZVZ2, localZv.ZVX2, localZv.ZVY2, localZv.ZVZ1, 10);
    drawProjectedLine(localZv.ZVX2, localZv.ZVY2, localZv.ZVZ1, localZv.ZVX1, localZv.ZVY2, localZv.ZVZ1, 10);

    // top
    drawProjectedLine(localZv.ZVX1, localZv.ZVY1, localZv.ZVZ1, localZv.ZVX1, localZv.ZVY1, localZv.ZVZ2, 10);
    drawProjectedLine(localZv.ZVX1, localZv.ZVY1, localZv.ZVZ2, localZv.ZVX2, localZv.ZVY1, localZv.ZVZ2, 10);
    drawProjectedLine(localZv.ZVX2, localZv.ZVY1, localZv.ZVZ2, localZv.ZVX2, localZv.ZVY1, localZv.ZVZ1, 10);
    drawProjectedLine(localZv.ZVX2, localZv.ZVY1, localZv.ZVZ1, localZv.ZVX1, localZv.ZVY1, localZv.ZVZ1, 10);

    drawProjectedLine(localZv.ZVX1, localZv.ZVY2, localZv.ZVZ1, localZv.ZVX1, localZv.ZVY1, localZv.ZVZ1, 10);
    drawProjectedLine(localZv.ZVX1, localZv.ZVY2, localZv.ZVZ2, localZv.ZVX1, localZv.ZVY1, localZv.ZVZ2, 10);
    drawProjectedLine(localZv.ZVX2, localZv.ZVY2, localZv.ZVZ2, localZv.ZVX2, localZv.ZVY1, localZv.ZVZ2, 10);
    drawProjectedLine(localZv.ZVX2, localZv.ZVY2, localZv.ZVZ1, localZv.ZVX2, localZv.ZVY1, localZv.ZVZ1, 10);
}

void drawZv(tObject* actorPtr)
{
	ZVStruct localZv;

	if( actorPtr->room != ListObjets[currentCameraTargetActor].room )
	{
        if (ListObjets[currentCameraTargetActor].room == -1) {
            return;
        }
		AdjustZV(&localZv, actorPtr->room, ListObjets[currentCameraTargetActor].room);
	}
	else
	{
		CopyZV(&actorPtr->zv,&localZv);
	}

    drawZv(localZv);
}

void drawConverZone(cameraZoneEntryStruct* zonePtr)
{
	int i;

	for(i=0;i<zonePtr->numPoints-1;i++)
	{
		drawProjectedLine(zonePtr->pointTable[i].x*10,0,zonePtr->pointTable[i].y*10,zonePtr->pointTable[i+1].x*10,0,zonePtr->pointTable[i+1].y*10,20);
	}

	// loop first and last

	i = zonePtr->numPoints-1;
	drawProjectedLine(zonePtr->pointTable[0].x*10,0,zonePtr->pointTable[0].y*10,zonePtr->pointTable[i].x*10,0,zonePtr->pointTable[i].y*10,20);
}

void drawConverZones()
{
	int i;
	for(i=0;i<numCameraInRoom;i++)
	{
		int j;
		for(j=0;j<cameraDataTable[i]->numViewedRooms;j++)
		{
			int k;

			if(cameraDataTable[i]->viewedRoomTable[j].viewedRoomIdx == currentRoom)
			{
				for(k=0;k<cameraDataTable[i]->viewedRoomTable[j].coverZones.size();k++)
				{
					drawConverZone(&cameraDataTable[i]->viewedRoomTable[j].coverZones[k]);
				}
			}
		}
	}
}

void drawAAQuad(s32 X1, s32 X2, s32 Z1, s32 Z2)
{
	drawProjectedLine(X1, 0, Z1, X1, 0, Z2, 20);
	drawProjectedLine(X1, 0, Z2, X2, 0, Z2, 20);
	drawProjectedLine(X2, 0, Z2, X2, 0, Z1, 20);
	drawProjectedLine(X2, 0, Z1, X1, 0, Z1, 20);
}

void drawMaskZone(cameraMaskStruct* maskZonePtr)
{
	for(int i=0; i<maskZonePtr->numTestRect; i++)
	{
		drawAAQuad(maskZonePtr->rectTests[i].zoneX1*10, maskZonePtr->rectTests[i].zoneX2*10, maskZonePtr->rectTests[i].zoneZ1*10, maskZonePtr->rectTests[i].zoneZ2*10);
	}
}

void drawMaskZones()
{
	{
		cameraDataStruct* pCamera = cameraDataTable[NumCamera];

		for(int j=0;j<pCamera->numViewedRooms;j++)
		{
			int k;

			//if(cameraDataTable[i]->viewedRoomTable[j].viewedRoomIdx == currentDisplayedRoom)
			{
				for(k=0;k<pCamera->viewedRoomTable[j].masks.size();k++)
				{
					drawMaskZone(&pCamera->viewedRoomTable[j].masks[k]);
				}
			}
		}
	}
}

#define DEPTH_THRESHOLD 1000

void drawProjectedQuad(float x1,float x2, float x3, float x4, float y1,float y2, float y3, float y4, float z1,float z2, float z3, float z4, int color, int transprency)
{
	float transformedX1;
	float transformedX2;
	float transformedX3;
	float transformedX4;

	float transformedY1;
	float transformedY2;
	float transformedY3;
	float transformedY4;

	x1 -= translateX;
	x2 -= translateX;
	x3 -= translateX;
	x4 -= translateX;

	y1 -= translateY;
	y2 -= translateY;
	y3 -= translateY;
	y4 -= translateY;

	z1 -= translateZ;
	z2 -= translateZ;
	z3 -= translateZ;
	z4 -= translateZ;

	transformPoint(&x1,&y1,&z1);
	transformPoint(&x2,&y2,&z2);
	transformPoint(&x3,&y3,&z3);
	transformPoint(&x4,&y4,&z4); 

	z1 += cameraPerspective;
	z2 += cameraPerspective;
	z3 += cameraPerspective;
	z4 += cameraPerspective;

	transformedX1 = ((x1 * cameraFovX) / (float)z1) + cameraCenterX;
	transformedX2 = ((x2 * cameraFovX) / (float)z2) + cameraCenterX;
	transformedX3 = ((x3 * cameraFovX) / (float)z3) + cameraCenterX;
	transformedX4 = ((x4 * cameraFovX) / (float)z4) + cameraCenterX;

	transformedY1 = ((y1 * cameraFovY) / (float)z1) + cameraCenterY;
	transformedY2 = ((y2 * cameraFovY) / (float)z2) + cameraCenterY;
	transformedY3 = ((y3 * cameraFovY) / (float)z3) + cameraCenterY;
	transformedY4 = ((y4 * cameraFovY) / (float)z4) + cameraCenterY;

	if(z1>DEPTH_THRESHOLD && z2>DEPTH_THRESHOLD && z3>DEPTH_THRESHOLD && z4>DEPTH_THRESHOLD)
	{
		osystem_draw3dQuad(transformedX1,transformedY1,z1, transformedX2,transformedY2,z2, transformedX3,transformedY3,z3, transformedX4,transformedY4,z4, color, transprency);
	}

	//osystem_draw3dQuad(x1,y1,z1, x2,y2,z2, x3,y3,z3, x4,y4,z4, color);
}

void drawProjectedBox(int x1,int x2,int y1,int y2,int z1,int z2, int color, int transprency)
{
	//bottom
	drawProjectedQuad((float)x1,(float)x1,(float)x2,(float)x2,(float)y1,(float)y1,(float)y1,(float)y1,(float)z1,(float)z2,(float)z2,(float)z1,color,transprency);
	//top
	drawProjectedQuad((float)x1,(float)x1,(float)x2,(float)x2,(float)y2,(float)y2,(float)y2,(float)y2,(float)z1,(float)z2,(float)z2,(float)z1,color,transprency);
	//left
	drawProjectedQuad((float)x1,(float)x1,(float)x1,(float)x1,(float)y1,(float)y2,(float)y2,(float)y1,(float)z1,(float)z1,(float)z2,(float)z2,color,transprency);
	//right
	drawProjectedQuad((float)x2,(float)x2,(float)x2,(float)x2,(float)y1,(float)y2,(float)y2,(float)y1,(float)z1,(float)z1,(float)z2,(float)z2,color,transprency);
	//front
	drawProjectedQuad((float)x1,(float)x2,(float)x2,(float)x1,(float)y1,(float)y1,(float)y2,(float)y2,(float)z1,(float)z1,(float)z1,(float)z1,color,transprency);
	//back
	drawProjectedQuad((float)x1,(float)x2,(float)x2,(float)x1,(float)y1,(float)y1,(float)y2,(float)y2,(float)z2,(float)z2,(float)z2,(float)z2,color,transprency);
}

void drawRoomZv(ZVStruct* zoneData, int color, int transparency)
{
	ZVStruct cameraZv = {-100,100,-100,100,-100,100};

	cameraZv.ZVX1 += translateX;
	cameraZv.ZVX2 += translateX;

	cameraZv.ZVY1 += translateY;
	cameraZv.ZVY2 += translateY;

	cameraZv.ZVZ1 += translateZ;
	cameraZv.ZVZ2 += translateZ;

	if(CubeIntersect(&cameraZv,zoneData))
	{
		return;
	}

	drawProjectedBox(zoneData->ZVX1,zoneData->ZVX2,zoneData->ZVY1,zoneData->ZVY2,zoneData->ZVZ1,zoneData->ZVZ2,color,transparency);
}

void drawRoomZvLine(ZVStruct* zoneData, int color)
{
	ZVStruct cameraZv = {-100,100,-100,100,-100,100};

	cameraZv.ZVX1 += translateX;
	cameraZv.ZVX2 += translateX;

	cameraZv.ZVY1 += translateY;
	cameraZv.ZVY2 += translateY;

	cameraZv.ZVZ1 += translateZ;
	cameraZv.ZVZ2 += translateZ;

	if(CubeIntersect(&cameraZv,zoneData))
	{
		return;
	}

	drawProjectedLine(zoneData->ZVX1,zoneData->ZVY1,zoneData->ZVZ1,zoneData->ZVX1,zoneData->ZVY1,zoneData->ZVZ2,color);
	drawProjectedLine(zoneData->ZVX1,zoneData->ZVY1,zoneData->ZVZ2,zoneData->ZVX2,zoneData->ZVY1,zoneData->ZVZ2,color);
	drawProjectedLine(zoneData->ZVX2,zoneData->ZVY1,zoneData->ZVZ2,zoneData->ZVX2,zoneData->ZVY1,zoneData->ZVZ1,color);
	drawProjectedLine(zoneData->ZVX2,zoneData->ZVY1,zoneData->ZVZ1,zoneData->ZVX1,zoneData->ZVY1,zoneData->ZVZ1,color);

	drawProjectedLine(zoneData->ZVX1,zoneData->ZVY2,zoneData->ZVZ1,zoneData->ZVX1,zoneData->ZVY2,zoneData->ZVZ2,color);
	drawProjectedLine(zoneData->ZVX1,zoneData->ZVY2,zoneData->ZVZ2,zoneData->ZVX2,zoneData->ZVY2,zoneData->ZVZ2,color);
	drawProjectedLine(zoneData->ZVX2,zoneData->ZVY2,zoneData->ZVZ2,zoneData->ZVX2,zoneData->ZVY2,zoneData->ZVZ1,color);
	drawProjectedLine(zoneData->ZVX2,zoneData->ZVY2,zoneData->ZVZ1,zoneData->ZVX1,zoneData->ZVY2,zoneData->ZVZ1,color);

	drawProjectedLine(zoneData->ZVX1,zoneData->ZVY1,zoneData->ZVZ1,zoneData->ZVX1,zoneData->ZVY2,zoneData->ZVZ1,color);
	drawProjectedLine(zoneData->ZVX1,zoneData->ZVY1,zoneData->ZVZ2,zoneData->ZVX1,zoneData->ZVY2,zoneData->ZVZ2,color);
	drawProjectedLine(zoneData->ZVX2,zoneData->ZVY1,zoneData->ZVZ2,zoneData->ZVX2,zoneData->ZVY2,zoneData->ZVZ2,color);
	drawProjectedLine(zoneData->ZVX2,zoneData->ZVY1,zoneData->ZVZ1,zoneData->ZVX2,zoneData->ZVY2,zoneData->ZVZ1,color);
}

void drawZone(char* zoneData,int color)
{
	int x1;
	int x2;

	int y1;
	int y2;

	int z1;
	int z2;

	int type;

	ZVStruct tempZv;

	ZVStruct cameraZv = {-100,100,-100,100,-100,100};

	type = *(s16*)(zoneData+0xE);

	x1 = *( s16*)(zoneData+0x0);
	x2 = *( s16*)(zoneData+0x2);
	y1 = *( s16*)(zoneData+0x4);
	y2 = *( s16*)(zoneData+0x6);
	z1 = *( s16*)(zoneData+0x8);
	z2 = *( s16*)(zoneData+0xA);

	cameraZv.ZVX1 += translateX;
	cameraZv.ZVX2 += translateX;

	cameraZv.ZVY1 += translateY;
	cameraZv.ZVY2 += translateY;

	cameraZv.ZVZ1 += translateZ;
	cameraZv.ZVZ2 += translateZ;

	tempZv.ZVX1 = READ_LE_S16(zoneData+0x00);
	tempZv.ZVX2 = READ_LE_S16(zoneData+0x02);
	tempZv.ZVY1 = READ_LE_S16(zoneData+0x04);
	tempZv.ZVY2 = READ_LE_S16(zoneData+0x06);
	tempZv.ZVZ1 = READ_LE_S16(zoneData+0x08);
	tempZv.ZVZ2 = READ_LE_S16(zoneData+0x0A);

	if(CubeIntersect(&cameraZv,&tempZv))
	{
		return;
	}

	drawProjectedBox(x1,x2,y1,y2,z1,z2,type,255);
}

void drawOverlayZone(char* zoneData,int color)
{
	int x1;
	int x2;

	int y1;
	int y2;

	int z1;
	int z2;

	x1 = *( s16*)(zoneData+0x0) * 10;
	z1 = *( s16*)(zoneData+0x2) * 10;
	x2 = *( s16*)(zoneData+0x4) * 10;
	z2 = *( s16*)(zoneData+0x6) * 10;

	y1=0;
	y2=0;

	drawProjectedBox(x1,x2,y1,y2,z1,z2,color,255);
}

void drawSceZone(int roomNumber)
{
	u32 i;
	ZVStruct dataLocal;

	for(i=0;i<roomDataTable[roomNumber].numSceZone;i++)
	{
		memcpy(&dataLocal,&roomDataTable[roomNumber].sceZoneTable[i].zv,sizeof(ZVStruct));
		if(roomNumber!=currentRoom)
		{
			AdjustZV(&dataLocal,roomNumber,currentRoom);
		}

//		if(roomDataTable[roomNumber].sceZoneTable[i].parameter == 4)
//			if(roomDataTable[roomNumber].sceZoneTable[i].type)
			{
				drawRoomZv(&dataLocal,20,40);
			}
	}
}

void drawHardCol(int roomNumber)
{
	ZVStruct dataLocal;

	for(u32 i=0;i<roomDataTable[roomNumber].numHardCol;i++)
	{
		/*if(roomDataTable[roomNumber].hardColTable[i].type != 9)
			continue;*/

		CopyZV(&roomDataTable[roomNumber].hardColTable[i].zv,&dataLocal);

		if(roomNumber!=currentRoom)
		{
			AdjustZV(&dataLocal,roomNumber,currentRoom);
		}

		switch(roomDataTable[roomNumber].hardColTable[i].type)
		{
		case 0: // objects
			drawRoomZv(&dataLocal,9,150);
			break;
		case 1: // walls
			drawRoomZv(&dataLocal,100,255);
			break;
		case 2: // dummy
			drawRoomZv(&dataLocal,180,255);
			break;
		case 3: // ground/climb
			drawRoomZv(&dataLocal,70,255);
			break;
		case 4: // over door zones
			drawRoomZv(&dataLocal,50,255);
			break;
		case 9: // scenario
			drawRoomZv(&dataLocal,60,255);
			break;
		case 10: // monsters
			drawRoomZv(&dataLocal,80,255);
			break;
		default:
			drawRoomZv(&dataLocal,40,40);
			break;
		}

	}
}
#endif


int isBgOverlayRequired( int X1, int X2, int Z1, int Z2, char* data, int param )
{
	int i;
	for(i=0;i<param;i++)
	{
		////////////////////////////////////// DEBUG
		//  drawOverlayZone(data, 80);
		/////////////////////////////////////

		int zoneX1 = *(s16*)(data);
		int zoneZ1 = *(s16*)(data+2);
		int zoneX2 = *(s16*)(data+4);
		int zoneZ2 = *(s16*)(data+6);

		if(X1 >= zoneX1 && Z1 >= zoneZ1 && X2 <= zoneX2 && Z2 <= zoneZ2)
		{
			return(1);
		}

		data+=0x8;
	}

	return(0);
}

void drawBgOverlay(tObject* actorPtr)
{
	char* data;
	char* data2;

	int numOverlayZone;

	actorPtr->screenXMin = BBox3D1;
	actorPtr->screenYMin = BBox3D2;
	actorPtr->screenXMax = BBox3D3;
	actorPtr->screenYMax = BBox3D4;

	//if(actorPtr->trackMode != 1)
	//	return;

	SetClip(BBox3D1, BBox3D2, BBox3D3, BBox3D4);

	cameraDataStruct* pCamera = cameraDataTable[NumCamera];

	// look for the correct room data of that camera
	cameraViewedRoomStruct* pcameraViewedRoomData = NULL;
	int relativeCameraIndex = -1;
	for(int i=0; i<pCamera->numViewedRooms; i++)
	{
		if(pCamera->viewedRoomTable[i].viewedRoomIdx == actorPtr->room)
		{
			pcameraViewedRoomData = &pCamera->viewedRoomTable[i];
			relativeCameraIndex = i;
			break;
		}
	}
	if(pcameraViewedRoomData == NULL)
		return;

	if(g_gameId == AITD1)
	{
		data2 = room_PtrCamera[NumCamera] + pcameraViewedRoomData->offsetToMask;
		data = data2;
		data+=2;

		numOverlayZone = *(s16*)(data2);

		for(int i=0;i<numOverlayZone;i++)
		{
			int numOverlay;
			char* src = data2 + *(u16*)(data+2);

			if(isBgOverlayRequired( actorPtr->zv.ZVX1 / 10, actorPtr->zv.ZVX2 / 10,
				actorPtr->zv.ZVZ1 / 10, actorPtr->zv.ZVZ2 / 10,
				data+4,
				*(s16*)(data) ))
			{
				osystem_setClip(clipLeft, clipTop, clipRight, clipBottom);
				osystem_drawMask(relativeCameraIndex, i);
				osystem_clearClip();

				/*
				int j;
				numOverlay = *(s16*)src;
				src += 2;

				for(j=0;j<numOverlay;j++)
				{
				int param = *(s16*)(src);
				src+=2;

				memcpy(cameraBuffer, src, param*4);

				src+=param*4;

				drawBgOverlaySub2(param);
				}
				*/

				//      blitOverlay(src);
			}

			numOverlay = *(s16*)(data);
			data+=2;
			data+=((numOverlay*4)+1)*2;
		}
	}
	else
	{
		for(int i=0;i<pcameraViewedRoomData->masks.size();i++)
		{
			cameraMaskStruct* pMaskZones = &pcameraViewedRoomData->masks[i];

			for(int j=0; j<pMaskZones->numTestRect; j++)
			{
				rectTestStruct* pRect = &pMaskZones->rectTests[j];

				int actorX1 = actorPtr->zv.ZVX1 / 10;
				int actorX2 = actorPtr->zv.ZVX2 / 10;
				int actorZ1 = actorPtr->zv.ZVZ1 / 10;
				int actorZ2 = actorPtr->zv.ZVZ2 / 10;

				if(actorX1 >= pRect->zoneX1 && actorZ1 >= pRect->zoneZ1 && actorX2 <= pRect->zoneX2 && actorZ2 <= pRect->zoneZ2)
				{
					osystem_setClip(clipLeft, clipTop, clipRight, clipBottom);
					osystem_drawMask(relativeCameraIndex, i);
					osystem_clearClip();
					break;
				}
			}
		}
	}

	SetClip(0,0,319,199);
}

void AffSpecialObjet(int actorIdx) // draw flow
{
	//actorStruct* actorPtr = &actorTable[actorIdx];

	//char* data = printTextSub2(hqrUnk, actorPtr->FRAME);

	// TODO: finish
}

void getHotPoint(int hotPointIdx, sBody* bodyPtr, point3dStruct* hotPoint)
{
    hotPoint->x = 0;
    hotPoint->y = 0;
    hotPoint->z = 0;

	if(bodyPtr->m_flags &2)
	{
		ASSERT(hotPointIdx < bodyPtr->m_groups.size());

		if(hotPointIdx < bodyPtr->m_groups.size())
		{
            auto& group = bodyPtr->m_groups[hotPointIdx];

			int pointIdx = group.m_baseVertices; // first point
            *hotPoint = pointBuffer[pointIdx];
		}
	}
}

// ---- Primeira pessoa (F1 liga/desliga, F2 vira a camera 180 graus) ----
bool g_firstPerson = false;
bool g_firstPersonFlip = false;
extern bool g_hideModel;

bool g_firstPersonHideBackground = false; // esconde so o fundo pintado; textos continuam
bool g_mouseCapture = true;               // F4 solta / prende o mouse
float g_mouseDX = 0.f;                    // movimento acumulado, lido em input.cpp
float g_mouseDY = 0.f;                    // idem, vertical

void firstPersonProcessEvents()
{
    g_firstPersonHideBackground = g_firstPerson;
    process_events();
    g_firstPersonHideBackground = false;
}

// gira o personagem com o mouse, so quando o jogador tem o controle
static void firstPersonMouseTurn(tObject* actorPtr)
{
    float dx = g_mouseDX;
    if (dx > 250.f) dx = 250.f; // evita um salto ao voltar de um menu
    if (dx < -250.f) dx = -250.f;

    static float rest = 0.f;
    float units = dx * 0.6f + rest; // sensibilidade: 1024 unidades = 360 graus
    int turn = (int)units;
    rest = units - turn;
    g_mouseDX = 0.f;

    if (turn != 0 && actorPtr->trackMode == 1)
    {
        actorPtr->beta = (actorPtr->beta - turn) & 0x3FF;
        actorPtr->rotate.numSteps = 0;
    }
}

static float g_fpPitch = 0.f;

static bool firstPersonMustLookStraight(); // mirando ou arremessando

// olhar para cima/baixo: inclina a camera (1024 unidades = 360 graus)
static float firstPersonMouseLook()
{
    float& pitch = g_fpPitch;              // positivo = olhando para cima
    const float sensitivity = 0.6f;        // use -0.6f para inverter o eixo
    const float maxUp = 100.f;             // ~35 graus
    const float maxDown = 220.f;           // ~77 graus

    float dy = g_mouseDY;
    if (dy > 250.f) dy = 250.f;
    if (dy < -250.f) dy = -250.f;
    g_mouseDY = 0.f;

    // no jogo tudo sai reto para a frente: a visao volta ao centro e fica presa ate terminar
    static unsigned int lastTime = 0;
    const float elapsed = fminf((float)(timer - lastTime), 10.f); // 60 = 1 segundo
    lastTime = timer;
    if (firstPersonMustLookStraight())
    {
        const float step = 12.f * elapsed; // velocidade da volta: no maximo 0,3 segundo
        pitch = pitch > 0.f ? fmaxf(pitch - step, 0.f) : fminf(pitch + step, 0.f);
        return pitch;
    }

    pitch -= dy * sensitivity;
    if (pitch > maxUp) pitch = maxUp;
    if (pitch < -maxDown) pitch = -maxDown;
    return pitch;
}

// a camera esta nos olhos do jogador? (o jogo as vezes mostra a visao de uma criatura)
static bool firstPersonIsPlayer()
{
    return g_gameId != AITD1
        || ListObjets[currentCameraTargetActor].indexInWorld == CVars[getCVarsIdx(WORLD_NUM_PERSO)];
}

void firstPersonApply()
{
    static bool wasOn = false;

    if (!g_firstPerson || currentCameraTargetActor == -1)
    {
        if (wasOn)
            FlagInitView = 1; // volta para a camera original
        wasOn = false;
        return;
    }
    if (!wasOn)
        FlagInitView = 1; // refaz a lista de objetos
    wasOn = true;

    tObject* actorPtr = &ListObjets[currentCameraTargetActor];
    firstPersonMouseTurn(actorPtr);

    int height = actorPtr->zv.ZVY2 - actorPtr->zv.ZVY1;
    int x = actorPtr->worldX + actorPtr->stepX;
    int y = actorPtr->worldY + actorPtr->stepY - (height * 7) / 8; // Y negativo = para cima
    int z = actorPtr->worldZ + actorPtr->stepZ;

    // na visao da criatura o olhar para cima/baixo do jogador nao vale
    const int pitch = firstPersonIsPlayer() ? (int)firstPersonMouseLook() : 0;
    SetAngleCamera(-pitch, (g_firstPersonFlip ? 0 : 0x200) - actorPtr->beta, 0);
    SetPosCamera(x, y, z);
    SetProjection(160, 100, 0, 180, 216);
}

#include <cmath>
extern char RGB_Pal[];

// cor da paleta atual do jogo mais parecida com o RGB pedido
static int firstPersonColor(int r, int g, int b)
{
    int best = 0;
    int bestDist = 0x7FFFFFFF;
    for (int i = 0; i < 256; i++)
    {
        int dr = (unsigned char)RGB_Pal[i * 3] - r;
        int dg = (unsigned char)RGB_Pal[i * 3 + 1] - g;
        int db = (unsigned char)RGB_Pal[i * 3 + 2] - b;
        int d = dr * dr + dg * dg + db * db;
        if (d < bestDist)
        {
            bestDist = d;
            best = i;
        }
    }
    return best;
}

// mesma cor, mais clara (k > 1) ou mais escura (k < 1)
static int firstPersonShade(int color, float k)
{
    int rgb[3];
    for (int i = 0; i < 3; i++)
    {
        rgb[i] = (int)((unsigned char)RGB_Pal[color * 3 + i] * k);
        if (rgb[i] > 255)
            rgb[i] = 255;
    }
    return firstPersonColor(rgb[0], rgb[1], rgb[2]);
}

// numero "aleatorio" fixo de 0 a 1, para variar o tom das tabuas
static float firstPersonNoise(int a, int b)
{
    unsigned int h = (unsigned int)a * 374761393u + (unsigned int)b * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return (float)((h ^ (h >> 16)) & 1023) / 1023.f;
}

// desenha um quadrilatero do mundo (coordenadas da sala atual), cortando no plano proximo
static void firstPersonQuad(const float quad[4][3], int color, float glassAlpha = 0.f)
{
    const float nearZ = 60.f;
    float cam[4][3];
    for (int i = 0; i < 4; i++)
    {
        cam[i][0] = quad[i][0] - translateX;
        cam[i][1] = quad[i][1] - translateY;
        cam[i][2] = quad[i][2] - translateZ;
        transformPoint(&cam[i][0], &cam[i][1], &cam[i][2]);
        cam[i][2] += cameraPerspective;
    }

    float clipped[8][3];
    int n = 0;
    for (int i = 0; i < 4; i++)
    {
        const float* a = cam[i];
        const float* b = cam[(i + 1) % 4];
        if (a[2] >= nearZ)
        {
            for (int k = 0; k < 3; k++)
                clipped[n][k] = a[k];
            n++;
        }
        if ((a[2] >= nearZ) != (b[2] >= nearZ))
        {
            float t = (nearZ - a[2]) / (b[2] - a[2]);
            for (int k = 0; k < 3; k++)
                clipped[n][k] = a[k] + (b[k] - a[k]) * t;
            n++;
        }
    }
    if (n < 3)
        return;

    float front[8 * 3];
    float back[8 * 3];
    for (int i = 0; i < n; i++)
    {
        float* v = &front[i * 3];
        v[0] = clipped[i][0] * cameraFovX / clipped[i][2] + cameraCenterX;
        v[1] = clipped[i][1] * cameraFovY / clipped[i][2] + cameraCenterY;
        v[2] = clipped[i][2];
        for (int k = 0; k < 3; k++)
            back[(n - 1 - i) * 3 + k] = v[k];
    }
    if (glassAlpha > 0.f) // vidro: mistura com o que ja esta na tela
    {
        osystem_drawGlass(front, n, color, glassAlpha);
        return;
    }
    // as duas orientacoes, porque o renderizador descarta um dos lados
    osystem_fillPoly(front, n, color, 0);
    osystem_fillPoly(back, n, color, 0);
}

// plano horizontal em tabuas; edge > 0 escurece perto das bordas
static void firstPersonPlane(float x1, float x2, float z1, float z2, float y, float width, float length, int colorA, int colorB, float edge = 0.f, bool alongX = false)
{
    if (alongX) // troca x e z: tabuas no mesmo sentido das vigas
    {
        float t1 = x1, t2 = x2;
        x1 = z1; x2 = z2; z1 = t1; z2 = t2;
    }
    int row = 0;
    for (float x = x1; x < x2; x += width, row++)
    {
        float xe = x + width < x2 ? x + width : x2;
        int board = 0;
        for (float start = z1 - length * firstPersonNoise(row, 7); start < z2; start += length, board++)
        {
            float z = start < z1 ? z1 : start;
            float ze = start + length < z2 ? start + length : z2;
            if (ze <= z)
                continue;
            float k = 0.86f + 0.26f * firstPersonNoise(row, board);
            if (edge > 0.f)
            {
                float cx = (x + xe) / 2, cz = (z + ze) / 2;
                float d = fminf(fminf(cx - x1, x2 - cx), fminf(cz - z1, z2 - cz));
                if (d < edge)
                    k *= 0.62f + 0.38f * d / edge;
            }
            float quad[4][3] = { { x, y, z }, { xe, y, z }, { xe, y, ze }, { x, y, ze } };
            if (alongX)
                for (int v = 0; v < 4; v++)
                {
                    float t = quad[v][0];
                    quad[v][0] = quad[v][2];
                    quad[v][2] = t;
                }
            firstPersonQuad(quad, firstPersonShade((row & 1) ? colorA : colorB, k));
        }
    }
}

// face vertical entre (ax,az) e (bx,bz), dividida em tabuas
static void firstPersonSide(float ax, float az, float bx, float bz, float top, float bottom, int colorA, int colorB)
{
    float length = fabsf(bx - ax) + fabsf(bz - az);
    int columns = (int)(length / 400.f) + 1;
    int rows = (bottom - top) > 1500.f ? 5 : 1;
    for (int c = 0; c < columns; c++)
    {
        float t0 = (float)c / columns;
        float t1 = (float)(c + 1) / columns;
        float x0 = ax + (bx - ax) * t0, z0 = az + (bz - az) * t0;
        float x1 = ax + (bx - ax) * t1, z1 = az + (bz - az) * t1;
        for (int r = 0; r < rows; r++)
        {
            float y0 = top + (bottom - top) * r / rows;
            float y1 = top + (bottom - top) * (r + 1) / rows;
            const float quad[4][3] = { { x0, y0, z0 }, { x1, y0, z1 }, { x1, y1, z1 }, { x0, y1, z0 } };
            float k = 0.96f + 0.08f * firstPersonNoise(c, (int)(ax + az));
            if (rows == 5)
            {
                const float light[5] = { 0.76f, 0.92f, 1.02f, 0.97f, 0.83f }; // do teto ao chao
                k *= light[r];
                if (fabsf((x0 + x1) / 2) > 6600.f && fabsf((z0 + z1) / 2) > 3900.f)
                    k *= 0.75f;
            }
            firstPersonQuad(quad, firstPersonShade((c & 1) ? colorA : colorB, k));
        }
    }
}

#include "firstPersonAttic.h"

static void firstPersonDrawWalls()
{
    const bool attic = g_gameId == AITD1 && g_currentFloor == 0 && currentRoom == 0;

    tObject* player = &ListObjets[currentCameraTargetActor];
    float floorY = (float)player->zv.ZVY2;
    float playerHeight = (float)(player->zv.ZVY2 - player->zv.ZVY1);
    float ceilingY = floorY - playerHeight * 1.7f;

    int wallA = firstPersonColor(98, 58, 62), wallB = firstPersonColor(82, 46, 52);
    int sideA = firstPersonColor(72, 40, 44), sideB = firstPersonColor(60, 32, 38);
    int woodA = firstPersonColor(112, 48, 30), woodB = firstPersonColor(80, 32, 20);
    int boxA = firstPersonColor(78, 38, 28), boxB = firstPersonColor(60, 28, 22);
    int top = firstPersonColor(125, 70, 48);
    int floorA = firstPersonColor(94, 70, 56), floorB = firstPersonColor(80, 60, 48);
    int ceiling = firstPersonColor(42, 28, 18);

    float minX = 100000, maxX = -100000, minZ = 100000, maxZ = -100000;

    for (int room = 0; room < getNumberOfRoom(); room++)
    {
        if (room != currentRoom && !checkActorInRoom(room))
            continue;

        for (u32 i = 0; i < roomDataTable[room].numHardCol; i++)
        {
            if (roomDataTable[room].hardColTable[i].type == 9) // zonas de script, invisiveis
                continue;

            ZVStruct zv;
            CopyZV(&roomDataTable[room].hardColTable[i].zv, &zv);
            if (room != currentRoom)
                AdjustZV(&zv, room, currentRoom);

            float x1 = zv.ZVX1, x2 = zv.ZVX2, y1 = zv.ZVY1, y2 = zv.ZVY2, z1 = zv.ZVZ1, z2 = zv.ZVZ2;
            if (x1 < minX) minX = x1;
            if (x2 > maxX) maxX = x2;
            if (z1 < minZ) minZ = z1;
            if (z2 > maxZ) maxZ = z2;

            if (attic && room == currentRoom && fpAtticSkip(x1, x2, z1, z2))
                continue; // desenhado por um modelo

            float sx = x2 - x1, sz = z2 - z1;
            float shortest = sx < sz ? sx : sz;
            float longest = sx < sz ? sz : sx;
            bool tall = (y2 - y1) >= playerHeight * 0.8f;
            bool post = tall && longest <= 600;
            bool wall = tall && longest >= 2000 && shortest <= 700;

            if ((post || wall) && y1 > ceilingY)
                y1 = ceilingY;

            int a = post ? woodA : wall ? wallA : boxA;
            int b = post ? woodB : wall ? wallB : boxB;
            int c = post ? woodB : wall ? sideA : boxB;
            int d = post ? woodB : wall ? sideB : boxB;

            firstPersonSide(x1, z1, x2, z1, y1, y2, a, b);
            firstPersonSide(x1, z2, x2, z2, y1, y2, a, b);
            firstPersonSide(x1, z1, x1, z2, y1, y2, c, d);
            firstPersonSide(x2, z1, x2, z2, y1, y2, c, d);

            if (y1 > translateY) // topo visivel apenas se abaixo dos olhos
            {
                const float quad[4][3] = { { x1, y1, z1 }, { x2, y1, z1 }, { x2, y1, z2 }, { x1, y1, z2 } };
                firstPersonQuad(quad, top);
            }
        }
    }

    if (minX < maxX && minZ < maxZ)
    {
        firstPersonPlane(minX, maxX, minZ, maxZ, floorY, 350.f, 1800.f, floorA, floorB, 1400.f, true);
        firstPersonPlane(minX, maxX, minZ, maxZ, ceilingY, 1500.f, 1500.f, ceiling, ceiling);

        // vigas do teto
        for (float z = -3000.f; z <= 3000.f; z += 3000.f) // em cima dos postes
            firstPersonPlane(minX, maxX, z - 150.f, z + 150.f, ceilingY + 10.f, 900.f, 300.f, woodA, woodB);
    }

    // sombra sob os objetos 3D do jogo apoiados no chao
    int shadow = firstPersonColor(46, 32, 26);
    for (int i = 0; i < NUM_MAX_OBJECT; i++)
    {
        tObject* obj = &ListObjets[i];
        if (i == currentCameraTargetActor || obj->indexInWorld == -1 || obj->bodyNum == -1 || obj->room != currentRoom)
            continue;
        float x1 = obj->zv.ZVX1, x2 = obj->zv.ZVX2, z1 = obj->zv.ZVZ1, z2 = obj->zv.ZVZ2;
        if (fabsf(obj->zv.ZVY2 - floorY) > 150.f || x2 - x1 > 3000.f || z2 - z1 > 3000.f)
            continue;
        const float quad[4][3] = { { x1, floorY - 30, z1 }, { x2, floorY - 30, z1 }, { x2, floorY - 30, z2 }, { x1, floorY - 30, z2 } };
        firstPersonQuad(quad, shadow);
    }

    if (attic)
    {
        const float rug[4][2] = { { 1650, -1100 }, { 4870, -600 }, { 4890, -2430 }, { 1900, -2580 } };
        const float trap[4][2] = { { -6000, 1490 }, { -4980, 1490 }, { -4980, 2450 }, { -5990, 2450 } };
        fpDrawAttic(rug, trap, floorY, ceilingY);
    }
}

// poligono em coordenadas de tela (320x200); z pequeno = na frente de tudo
static void firstPersonScreenPoly(const float (*p)[2], int n, float dx, float dy, float z, bool mirror, int color)
{
    float front[8 * 3];
    float back[8 * 3];
    for (int i = 0; i < n; i++)
    {
        front[i * 3] = mirror ? 320.f - (p[i][0] + dx) : p[i][0] + dx;
        front[i * 3 + 1] = p[i][1] + dy;
        front[i * 3 + 2] = z;
        for (int k = 0; k < 3; k++)
            back[(n - 1 - i) * 3 + k] = front[i * 3 + k];
    }
    osystem_fillPoly(front, n, color, 0);
    osystem_fillPoly(back, n, color, 0);
}

// mesmo ritmo da animacao em 3a pessoa: uma volta da animacao = um balanco completo
static void firstPersonAnimPhase(tObject* player, float& phase)
{
    if (player->ANIM != -1 && player->bodyNum != -1)
    {
        sAnimation* anim = HQR_Get(HQ_Anims, player->ANIM);
        sBody* body = HQR_Get(HQ_Bodys, player->bodyNum);
        if (anim && body && player->frame >= 0 && player->frame < anim->m_numFrames && body->m_scratchBuffer.size() >= 6)
        {
            int total = 0, before = 0;
            for (int i = 0; i < anim->m_numFrames; i++)
            {
                if (i == player->frame)
                    before = total;
                total += anim->m_frames[i].m_timestamp;
            }
            int length = anim->m_frames[player->frame].m_timestamp;
            int elapsed = (u16)((u16)timer - *(u16*)(body->m_scratchBuffer.data() + 4));
            if (elapsed > length)
                elapsed = length;
            if (total > 0)
                phase = 6.2831853f * (before + elapsed) / total;
        }
    }
}

// chute, calculado em firstPersonDrawArms e usado pela perna direita em 3D
static float g_fpKickUp = 0.f;  // 0..1 = levantando o joelho
static float g_fpKickOut = 0.f; // 0..1 = perna esticada

// pernas e quadril em 3D, presos aos pes do personagem
static void firstPersonDrawLegs()
{
    tObject* player = &ListObjets[currentCameraTargetActor];
    static float phase = 0.f;
    float stride = 0.f;
    if (player->trackMode == 1 && player->speed != 0)
    {
        firstPersonAnimPhase(player, phase);
        stride = player->speed == 5 ? 0.17f : 0.10f;
    }

    // tudo proporcional a altura do personagem
    const float h = (float)(player->zv.ZVY2 - player->zv.ZVY1);
    const float baseX = (float)(player->worldX + player->stepX);
    const float baseY = (float)(player->worldY + player->stepY);
    const float baseZ = (float)(player->worldZ + player->stepZ);
    const int yaw = ((g_firstPersonFlip ? 0 : 0x200) - player->beta) & 0x3FF;
    const float angle = yaw * 6.2831853f / 1024.f;
    const float s = sinf(angle), c = cosf(angle);

    // p = { lado (direita +), altura, frente }
    auto quad = [&](const float* a, const float* b, const float* d, const float* e, int color)
    {
        const float* local[4] = { a, b, d, e };
        float q[4][3];
        for (int i = 0; i < 4; i++)
        {
            q[i][0] = baseX + (local[i][0] * c + local[i][2] * s) * h;
            q[i][1] = baseY - local[i][1] * h;
            q[i][2] = baseZ + (local[i][2] * c - local[i][0] * s) * h;
        }
        firstPersonQuad(q, color);
    };

    // bloco que afina de baixo (centro a, meia largura aw, meia espessura ad) para cima (b)
    auto part = [&](float ax, float au, float af, float aw, float ad,
                    float bx, float bu, float bf, float bw, float bd, int color)
    {
        float v[8][3] = {
            { ax - aw, au, af - ad }, { ax + aw, au, af - ad }, { ax + aw, au, af + ad }, { ax - aw, au, af + ad },
            { bx - bw, bu, bf - bd }, { bx + bw, bu, bf - bd }, { bx + bw, bu, bf + bd }, { bx - bw, bu, bf + bd } };
        quad(v[0], v[1], v[5], v[4], firstPersonShade(color, 0.85f));
        quad(v[1], v[2], v[6], v[5], firstPersonShade(color, 0.8f));
        quad(v[2], v[3], v[7], v[6], color);
        quad(v[3], v[0], v[4], v[7], firstPersonShade(color, 0.8f));
        quad(v[4], v[5], v[6], v[7], color);
    };

    const bool emily = g_gameId == AITD1 && CVars[getCVarsIdx(CHOOSE_PERSO)] == 1;
    const int legColor = emily ? firstPersonColor(149, 96, 70) : firstPersonColor(66, 96, 96);
    const int shoeColor = emily ? firstPersonColor(62, 25, 14) : firstPersonColor(45, 45, 39);
    const float thick = emily ? 0.72f : 1.f; // Emily tem pernas mais finas

    for (int side = 0; side < 2; side++)
    {
        const float x = side ? -0.055f : 0.055f;
        const float p = phase + (side ? 3.14159f : 0.f);
        const float step = sinf(p) * stride * (emily ? 0.6f : 1.f);
        const float lift = stride > 0.f && cosf(p) > 0.f ? cosf(p) * stride * 0.12f : 0.f;

        const float footF = step + 0.01f, footU = 0.04f + lift;
        // quadril, joelho e tornozelo na mesma linha: a perna fica reta
        const float hipF = -0.09f;
        auto legF = [&](float u) { return footF + (hipF - footF) * (u - footU) / (0.48f - footU); };

        // chute: a perna direita sai do chao, presa ao quadril
        const float up = g_fpKickUp, out_ = g_fpKickOut;
        if (side == 0 && (up > 0.f || out_ > 0.f))
        {
            // { lado, altura, frente } em fracao da altura
            // parado, carregando (joelho aberto para o lado), impacto e a curva entre os dois
            auto joint = [&](float* p, const float* rest, const float* load, const float* kick, const float* curve)
            {
                for (int i = 0; i < 3; i++)
                    p[i] = rest[i] + (load[i] - rest[i]) * up + (kick[i] - rest[i]) * out_
                         + 2.f * up * out_ * (curve[i] - (load[i] + kick[i]) * 0.5f);
            };
            // Carnby: chute lateral. Emily: chute frontal, de baixo para cima
            const float hipRest[3] = { x, 0.48f, hipF },     kneeRest[3] = { x, 0.27f, -0.040f };
            const float footRest[3] = { x, footU, footF };
            const float cHipLoad[3] = { 0.07f, 0.49f, -0.04f },  eHipLoad[3] = { 0.05f, 0.49f, -0.06f };
            const float cHipKick[3] = { 0.04f, 0.50f, 0.00f },   eHipKick[3] = { 0.04f, 0.50f, 0.00f };
            const float cHipCurve[3] = { 0.06f, 0.50f, -0.02f }, eHipCurve[3] = { 0.045f, 0.495f, -0.03f };
            const float cKneeLoad[3] = { 0.28f, 0.60f, 0.16f },  eKneeLoad[3] = { 0.05f, 0.62f, 0.22f };
            const float cKneeKick[3] = { 0.04f, 0.60f, 0.32f },  eKneeKick[3] = { 0.035f, 0.59f, 0.30f };
            const float cKneeCurve[3] = { 0.28f, 0.66f, 0.30f }, eKneeCurve[3] = { 0.045f, 0.64f, 0.29f };
            const float cFootLoad[3] = { 0.40f, 0.46f, 0.02f },  eFootLoad[3] = { 0.05f, 0.38f, 0.22f };
            const float cFootKick[3] = { -0.03f, 0.71f, 0.64f }, eFootKick[3] = { 0.01f, 0.74f, 0.62f };
            const float cFootCurve[3] = { 0.45f, 0.80f, 0.65f }, eFootCurve[3] = { 0.035f, 0.52f, 0.52f };
            const float* hipLoad = emily ? eHipLoad : cHipLoad;
            const float* hipKick = emily ? eHipKick : cHipKick;
            const float* hipCurve = emily ? eHipCurve : cHipCurve;
            const float* kneeLoad = emily ? eKneeLoad : cKneeLoad;
            const float* kneeKick = emily ? eKneeKick : cKneeKick;
            const float* kneeCurve = emily ? eKneeCurve : cKneeCurve;
            const float* footLoad = emily ? eFootLoad : cFootLoad;
            const float* footKick = emily ? eFootKick : cFootKick;
            const float* footCurve = emily ? eFootCurve : cFootCurve;
            float hp[3], kp[3], fp[3];
            joint(hp, hipRest, hipLoad, hipKick, hipCurve);
            joint(kp, kneeRest, kneeLoad, kneeKick, kneeCurve);
            joint(fp, footRest, footLoad, footKick, footCurve);

            // trecho da perna em qualquer direcao (espessura perpendicular ao osso)
            auto limb = [&](const float* a, float wa, const float* b, float wb, int color)
            {
                float d[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
                const float len = sqrtf(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
                for (int i = 0; i < 3; i++)
                    d[i] /= len;
                // m: perpendicular ao osso no plano horizontal; n: perpendicular aos dois
                float m[3] = { d[2], 0.f, -d[0] };
                float ml = sqrtf(m[0] * m[0] + m[2] * m[2]);
                if (ml < 0.01f) { m[0] = 1.f; m[2] = 0.f; ml = 1.f; }
                m[0] /= ml;
                m[2] /= ml;
                const float n[3] = { d[1] * m[2] - d[2] * m[1], d[2] * m[0] - d[0] * m[2], d[0] * m[1] - d[1] * m[0] };
                static const float corner[4][2] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
                float v[8][3];
                for (int i = 0; i < 4; i++)
                    for (int k = 0; k < 3; k++)
                    {
                        v[i][k] = a[k] + (m[k] * corner[i][0] + n[k] * corner[i][1]) * wa;
                        v[i + 4][k] = b[k] + (m[k] * corner[i][0] + n[k] * corner[i][1]) * wb;
                    }
                quad(v[0], v[1], v[5], v[4], firstPersonShade(color, 0.8f));
                quad(v[1], v[2], v[6], v[5], firstPersonShade(color, 0.85f));
                quad(v[2], v[3], v[7], v[6], color);
                quad(v[3], v[0], v[4], v[7], firstPersonShade(color, 0.85f));
                quad(v[4], v[5], v[6], v[7], color);
            };
            limb(hp, 0.046f * thick, kp, 0.042f * thick, // Emily: a coxa fica coberta pela saia
                 emily ? firstPersonColor(36, 55, 44) : legColor);
            limb(kp, 0.040f * thick, fp, 0.033f * thick, legColor);
            // sapato: o bico aponta para o alvo (para a frente, para o centro e um pouco para cima)
            const float aimRest[3] = { 0.f, 0.f, 1.f },           aimLoad[3] = { -0.20f, -0.20f, 0.95f };
            const float aimKick[3] = { -0.55f, 0.45f, 0.70f },    aimCurve[3] = { -0.85f, 0.30f, 0.45f };
            const float eAimLoad[3] = { 0.f, -0.70f, 0.70f },     eAimKick[3] = { 0.f, 0.75f, 0.66f };
            const float eAimCurve[3] = { 0.f, -0.10f, 0.99f };
            float aim[3];
            joint(aim, aimRest, emily ? eAimLoad : aimLoad, emily ? eAimKick : aimKick, emily ? eAimCurve : aimCurve);
            const float aimLen = sqrtf(aim[0] * aim[0] + aim[1] * aim[1] + aim[2] * aim[2]);
            float heel[3], instep[3], tip[3];
            for (int i = 0; i < 3; i++)
            {
                const float d = aim[i] / aimLen;
                heel[i] = fp[i] - d * 0.028f;
                instep[i] = fp[i] + d * 0.055f;
                tip[i] = fp[i] + d * 0.135f;
            }
            limb(heel, 0.028f * thick, instep, 0.030f * thick, shoeColor);
            limb(instep, 0.030f * thick, tip, 0.007f * thick, firstPersonShade(shoeColor, 1.2f)); // bico fino
            continue;
        }

        if (emily)
        {
            // so a canela, abaixo da barra: a coxa fica dentro da saia
            part(x, footU, footF, 0.018f, 0.020f, x, 0.29f, legF(0.29f), 0.027f, 0.028f, legColor);
        }
        else
        {
            part(x, 0.27f, legF(0.27f), 0.034f, 0.035f, x, 0.48f, hipF, 0.040f, 0.038f, legColor);
            part(x, footU, footF, 0.027f, 0.028f, x, 0.27f, legF(0.27f), 0.034f, 0.035f, legColor);
        }

        // sapato: contorno arredondado, mais largo que o tornozelo
        const float w = 0.040f * thick, u0 = 0.004f + lift;
        const float out[6][2] = { { -0.7f, -0.030f }, { 0.7f, -0.030f }, { 1.f, 0.055f },
                                  { 0.45f, 0.100f }, { -0.45f, 0.100f }, { -1.f, 0.055f } };
        float low[6][3], high[6][3];
        for (int i = 0; i < 6; i++)
        {
            low[i][0] = high[i][0] = x + out[i][0] * w;
            low[i][2] = high[i][2] = footF + out[i][1];
            low[i][1] = u0;
            high[i][1] = u0 + 0.035f;
        }
        for (int i = 0; i < 6; i++)
            quad(low[i], low[(i + 1) % 6], high[(i + 1) % 6], high[i], firstPersonShade(shoeColor, 0.8f));
        quad(high[0], high[1], high[2], high[5], shoeColor);
        quad(high[5], high[2], high[3], high[4], firstPersonShade(shoeColor, 1.15f));
    }

    // tronco recuado, para nao tampar as pernas
    if (emily)
    {
        part(0.f, 0.29f, -0.050f, 0.090f, 0.035f, 0.f, 0.48f, -0.095f, 0.072f, 0.030f, firstPersonColor(36, 55, 44));
        part(0.f, 0.47f, -0.160f, 0.072f, 0.030f, 0.f, 0.56f, -0.185f, 0.078f, 0.028f, firstPersonColor(40, 40, 36));
    }
    else
    {
        part(0.f, 0.45f, -0.145f, 0.082f, 0.040f, 0.f, 0.56f, -0.185f, 0.092f, 0.030f, firstPersonColor(40, 62, 47));
        const float a[3] = { -0.010f, 0.562f, -0.180f }, b[3] = { 0.010f, 0.562f, -0.180f };
        const float d[3] = { 0.030f, 0.562f, -0.156f }, e[3] = { -0.030f, 0.562f, -0.156f };
        quad(a, b, d, e, firstPersonColor(100, 8, 35)); // colete
    }
}

// corpo 3D do item que esta na mao, ou nullptr
static sBody* firstPersonHandBody()
{
    const int item = inHandTable[currentInventory];
    // objeto 2 do AITD1 (OBJETS.ITD) = "acoes" (lutar, abrir, fechar, empurrar):
    // o modelo dele e um boneco, que nao deve aparecer na mao
    if (item == -1 || (g_gameId == AITD1 && item == 2))
        return nullptr;
    const int body = ListWorldObjets[item].foundBody;
    if (body == -1)
        return nullptr;
    return HQR_Get(HQ_Bodys, body);
}

// posicao do item e das maos; itens compridos (rifle, espada) apontam para a frente
struct sHandPose
{
    int turn, tilt, roll;     // angulos do modelo (1024 = 360 graus)
    float x, y, z;            // posicao do modelo na frente da camera
    float gripX, gripY;       // mao direita, na tela 320x200
    float supportX, supportY; // mao esquerda, ao mirar
    float muzzleX, muzzleY;   // ponta do cano, na tela
    float aim;                // 0 = segurando, 1 = mirando com as duas maos
    float drop;               // quanto a arma inteira desce na tela ao mirar
    bool isLong;
};

static float g_fpAim = 0.f;
static float g_fpRun = 0.f;      // 1 = correndo com a arma
static float g_fpRunPhase = 0.f; // fase do passo (andando ou correndo)
static float g_fpWalk = 0.f;     // 1 = andando

int firstPersonFirearm(); // 0 = sem arma de fogo, 1 = rifle, 2 = revolver

// a Emily segura o revolver so com a mao direita; o Carnby, com as duas
static bool firstPersonOneHanded()
{
    return g_gameId == AITD1 && CVars[getCVarsIdx(CHOOSE_PERSO)] == 1;
}

// ---- recuo do tiro ----
static int g_fpShotGun = 0;      // 0 = nenhum tiro em andamento, 1 = rifle, 2 = revolver
static float g_fpShotAge = 0.f;  // tempo desde o tiro (60 = 1 segundo)

// pose da arma em um momento do recuo
struct sKickPose
{
    float age;                // quando chega nesta pose
    float tilt, inward;       // inclinacao (256 = cano para cima) e giro para a esquerda
    float gripX, gripY;       // mao direita, na tela 320x200
    float distance;           // maior = arma mais longe (menor na tela)
    float weight;             // 0 = pose normal, 1 = pose do recuo
};

// Tirado das animacoes originais do tiro (LISTANIM / LISTANI2: 12 = rifle, 128 = revolver):
// o cano salta para cima, a arma fica em pe junto ao corpo e volta para a mira.
static bool firstPersonKick(sKickPose& out)
{
    static const sKickPose rifle[] = {
        {   0.f,  20.f,  25.f, 236.f, 200.f, 0.40f, 0.f },
        {  10.f, 222.f,  30.f, 236.f, 150.f, 0.75f, 1.f }, // tranco: cano para o alto
        {  30.f, 200.f,  70.f, 226.f, 138.f, 0.80f, 1.f }, // mao esquerda acima da cabeca
        {  50.f, 176.f, 120.f, 230.f, 166.f, 0.85f, 1.f }, // arma cruzada no peito
        {  70.f, 164.f, 128.f, 232.f, 172.f, 0.85f, 1.f },
        { 100.f,  20.f,  25.f, 236.f, 200.f, 0.40f, 0.f } };
    static const sKickPose revolver[] = {
        {   0.f,  12.f,  14.f, 184.f, 146.f, 2.60f, 0.f },
        {  10.f, 190.f,  40.f, 232.f,  82.f, 2.90f, 1.f }, // as duas maos sobem ao lado da cabeca
        {  14.f, 186.f,  40.f, 232.f,  84.f, 2.90f, 1.f },
        {  32.f,  12.f,  14.f, 184.f, 146.f, 2.60f, 0.f } };
    static const sKickPose revolverOneHand[] = {
        {   0.f,  12.f,  14.f, 184.f, 146.f, 2.60f, 0.f },
        {  10.f, 200.f, -25.f, 252.f,  96.f, 2.90f, 1.f }, // so a mao direita, para cima e para fora
        {  30.f,  90.f,  10.f, 222.f, 120.f, 2.80f, 1.f }, // desce com o cano ainda alto
        {  46.f,  12.f,  14.f, 184.f, 146.f, 2.60f, 0.f } };

    if (!g_fpShotGun)
        return false;
    const sKickPose* keys = g_fpShotGun == 1 ? rifle : firstPersonOneHanded() ? revolverOneHand : revolver;
    const int count = g_fpShotGun == 1 ? 6 : 4;
    if (g_fpShotAge >= keys[count - 1].age)
        return false;

    int i = 0;
    while (g_fpShotAge >= keys[i + 1].age)
        i++;
    const sKickPose& a = keys[i];
    const sKickPose& b = keys[i + 1];
    float t = (g_fpShotAge - a.age) / (b.age - a.age);
    t = i == 0 ? 1.f - (1.f - t) * (1.f - t) : t * t * (3.f - 2.f * t); // o tranco comeca rapido
    auto mix = [t](float from, float to) { return from + (to - from) * t; };
    out.tilt = mix(a.tilt, b.tilt);
    out.inward = mix(a.inward, b.inward);
    out.gripX = mix(a.gripX, b.gripX);
    out.gripY = mix(a.gripY, b.gripY);
    out.distance = mix(a.distance, b.distance);
    out.weight = mix(a.weight, b.weight);
    // na ida e na volta a pose do recuo fica fixa e so o peso muda, para ligar com qualquer pose normal
    if (a.weight != b.weight)
    {
        const sKickPose& full = a.weight > b.weight ? a : b;
        const float weight = out.weight;
        out = full;
        out.weight = weight;
    }
    return true;
}

// ---- como cada item fica na mao (AITD1, numero do objeto em OBJETS.ITD) ----
// Os modelos tem a ponta para -Z e o cabo para +Z; Y cresce para baixo.
enum { HOLD_ITEM, HOLD_WEAPON, HOLD_BOW };
struct sHoldStyle
{
    int item, kind;
    float gx, gy, gz;         // ponto do modelo que fica dentro da mao
    float tilt, inward, spin; // ponta para cima, para a esquerda, e giro em torno do proprio eixo (1024 = 360 graus)
    float gripX, gripY;       // mao na tela 320x200
    float distance;           // maior = menor na tela
};
static const sHoldStyle g_fpHoldStyles[] = {
    {  13, HOLD_ITEM,   0.f, -1520.f,     0.f,   0.f,  40.f,   0.f, 246.f, 112.f,  7000.f }, // lampiao: pela alca
    {  96, HOLD_ITEM,   0.f,   100.f,  1100.f,  16.f, 236.f,   0.f, 262.f, 146.f,  8200.f }, // jarra: pela asa
    {  25, HOLD_BOW,    0.f,     0.f,   -60.f,  20.f,  60.f,  30.f, 244.f, 156.f,  5200.f }, // arco
    {  38, HOLD_WEAPON, 0.f,     0.f,  1450.f, 120.f,  70.f,   0.f, 248.f, 170.f,  5200.f }, // sabre
    {  81, HOLD_WEAPON, 0.f,     0.f,  1350.f, 120.f,  70.f,   0.f, 248.f, 170.f,  5200.f }, // espada
    {  78, HOLD_WEAPON, 0.f,     0.f,  1000.f, 100.f,  80.f, 150.f, 244.f, 166.f,  9000.f }, // punhais
    { 111, HOLD_WEAPON, 0.f,     0.f,  1000.f, 100.f,  80.f, 150.f, 244.f, 166.f,  9000.f },
    { 112, HOLD_WEAPON, 0.f,  -100.f,   700.f, 100.f,  80.f, 150.f, 244.f, 166.f,  9000.f },
    { 172, HOLD_WEAPON, 0.f,     0.f,  1000.f, 100.f,  80.f, 150.f, 244.f, 166.f,  9000.f }, // facas
    { 173, HOLD_WEAPON, 0.f,     0.f,  1000.f, 100.f,  80.f, 150.f, 244.f, 166.f,  9000.f },
    {  37, HOLD_ITEM,   0.f,     0.f,  1700.f, 100.f, 110.f,   0.f, 240.f, 162.f, 13000.f }, // chaves: pela argola
    {  53, HOLD_ITEM,   0.f,     0.f,  1700.f, 100.f, 110.f,   0.f, 240.f, 162.f, 13000.f },
    { 108, HOLD_ITEM,   0.f,     0.f,  1500.f, 100.f, 110.f,   0.f, 240.f, 162.f, 13000.f },
    { 141, HOLD_ITEM,   0.f,     0.f,  1700.f, 100.f, 110.f,   0.f, 240.f, 162.f, 13000.f },
    { 144, HOLD_ITEM,   0.f,     0.f,  1600.f, 100.f, 110.f,   0.f, 240.f, 162.f, 13000.f },
    { 163, HOLD_ITEM,   0.f,     0.f,  1700.f, 100.f, 110.f,   0.f, 240.f, 162.f, 13000.f },
    { 232, HOLD_ITEM, -100.f, -100.f, -1500.f, 100.f, 580.f, -150.f, 244.f, 166.f,  9000.f }, // gancho: pela haste
};

static const sHoldStyle* firstPersonHoldStyle()
{
    if (g_gameId != AITD1)
        return nullptr;
    for (const sHoldStyle& style : g_fpHoldStyles)
        if (style.item == inHandTable[currentInventory])
            return &style;
    return nullptr;
}

// a visao fica reta enquanto uma arma esta apontada (barra de espaco) e enquanto
// um tiro ou objeto arremessado ainda nao saiu da mao
static bool firstPersonMustLookStraight()
{
    // animAction.cpp: 4 e 5 = tiro prestes a sair, 6 e 7 = objeto ainda na mao
    const int action = ListObjets[currentCameraTargetActor].animActionType;
    if (action >= 4 && action <= 7)
        return true;
    if (!Click)
        return false;
    const sHoldStyle* style = firstPersonHoldStyle();
    return firstPersonFirearm() != 0 || (style && style->kind != HOLD_ITEM);
}

// ---- golpes com arma branca e arremesso ----
// uma pose por quadro da animacao original (LISTANIM / LISTANI2), vista pelos olhos do personagem
struct sSwingKey
{
    float tilt, inward;
    float gripX, gripY;
    float distance;           // multiplica a distancia do item
};
struct sSwing
{
    int anim, count;
    bool twoHands;
    sSwingKey keys[4];
};
static const sSwing g_fpSwings[] = {
    { 37, 2, false, { {  40.f,  170.f, 104.f, 150.f, 1.00f }, {  30.f, -150.f, 306.f, 144.f, 1.00f } } }, // esquerda: corta da esquerda para a direita
    { 39, 2, false, { {  70.f,  -50.f, 318.f, 116.f, 0.90f }, { -10.f,   70.f, 136.f, 160.f, 1.15f } } }, // direita: arma atras e estoca para a frente
    { 40, 3, false, { {  90.f,  130.f, 112.f, 104.f, 0.95f }, { 120.f, -100.f, 286.f, 126.f, 1.00f }, { -40.f, -90.f, 296.f, 214.f, 1.00f } } }, // tras: do rosto para fora
    { 41, 2, true,  { { 300.f,    0.f, 186.f,  30.f, 0.90f }, { -50.f,    0.f, 170.f, 186.f, 1.05f } } }, // frente: as duas maos, de cima para baixo
    { 11, 4, false, { {  70.f,   60.f, 236.f, 165.f, 1.00f }, {  60.f,  -40.f, 326.f, 172.f, 0.90f }, { 290.f, -20.f, 256.f, 26.f, 0.90f }, { 30.f, 40.f, 150.f, 112.f, 1.25f } } }, // arremesso
};
static sSwingKey g_fpSwing = {};
static float g_fpSwingWeight = 0.f; // 0 = pose normal, 1 = pose do golpe
static bool g_fpSwingTwoHands = false;

// posicao do golpe em um quadro da animacao; t vai de 0 a 1 dentro do quadro
static void firstPersonSwingAt(const sSwing& swing, int frame, float t)
{
    g_fpSwingTwoHands = swing.twoHands;
    if (frame >= swing.count) // quadros finais: volta para a pose normal
    {
        g_fpSwing = swing.keys[swing.count - 1];
        g_fpSwingWeight = 1.f - t;
        return;
    }
    const sSwingKey& to = swing.keys[frame];
    if (frame == 0)
    {
        g_fpSwing = to;
        g_fpSwingWeight = t * (2.f - t);
        return;
    }
    const sSwingKey& from = swing.keys[frame - 1];
    const float e = t * t * (3.f - 2.f * t);
    g_fpSwing.tilt = from.tilt + (to.tilt - from.tilt) * e;
    g_fpSwing.inward = from.inward + (to.inward - from.inward) * e;
    g_fpSwing.gripX = from.gripX + (to.gripX - from.gripX) * e;
    g_fpSwing.gripY = from.gripY + (to.gripY - from.gripY) * e;
    g_fpSwing.distance = from.distance + (to.distance - from.distance) * e;
    g_fpSwingWeight = 1.f;
}

static bool firstPersonHandPose(sHandPose& pose)
{
    sBody* body = firstPersonHandBody();
    if (!body)
        return false;

    const ZVStruct16& zv = body->m_zv;
    const float sizeX = (float)(zv.ZVX2 - zv.ZVX1);
    const float sizeY = (float)(zv.ZVY2 - zv.ZVY1);
    const float sizeZ = (float)(zv.ZVZ2 - zv.ZVZ1);
    const bool alongZ = sizeZ >= sizeX;
    const float length = alongZ ? sizeZ : sizeX;
    const float width = alongZ ? sizeX : sizeZ;
    float size = length > sizeY ? length : sizeY;
    if (size < 1.f)
        return false;

    const sHoldStyle* style = firstPersonHoldStyle();
    pose.isLong = !style && length > width * 2.5f && length > sizeY * 2.5f;
    // o revolver e curto e tem pose propria
    const bool revolver = firstPersonFirearm() == 2;
    const float k = pose.isLong || revolver ? g_fpAim : 0.f;
    const float r = pose.isLong ? g_fpRun * (1.f - k) : 0.f; // mirar tem prioridade
    pose.aim = k > r ? k : r; // quanto a mao esquerda esta na arma
    const float bob = sinf(g_fpRunPhase) * g_fpRun * (1.f - k);
    // balanco suave ao andar (mirando, a arma fica firme)
    const float step = sinf(g_fpRunPhase) * g_fpWalk * (1.f - k) * (1.f - g_fpRun);

    // ajustes: posicao da mao, inclinacao e giro (1024 = 360 graus)
    // correndo: arma atravessada no peito, com o cano para cima
    // rifle: descanso (m), mirando (k) e correndo (r)
    const float m = 1.f - k - r;
    pose.gripX = (pose.isLong ? 232.f * m + 236.f * k + 228.f * r : 248.f) + bob * 4.f + step * 5.f;
    pose.gripY = (pose.isLong ? 200.f * m + 200.f * k + 172.f * r : 160.f) + fabsf(bob) * 9.f + fabsf(step) * 6.f;
    // descanso: ponta para o chao (tilt negativo), aparecendo a coronha e a mao
    float tilt = pose.isLong ? -140.f * m + 20.f * k + 210.f * r : 70.f;
    float inward = pose.isLong ? 30.f * m + 25.f * k + 145.f * r : 60.f;
    float distance = pose.isLong ? size * (0.9f - 0.5f * k) : size * 216.f / 55.f;
    float drop = 40.f * k;

    if (revolver)
    {
        // descanso (1 - k) e mirando (k): bracos esticados, cano logo abaixo da mira
        const float n = 1.f - k;
        pose.gripX = 244.f * n + 184.f * k + bob * 4.f + step * 5.f;
        pose.gripY = 168.f * n + 146.f * k + fabsf(bob) * 9.f + fabsf(step) * 6.f;
        tilt = 50.f * n + 12.f * k;
        inward = 60.f * n + 14.f * k;
        distance = size * (3.2f * n + 2.6f * k);
        drop = 0.f;
        if (firstPersonOneHanded())
            pose.aim = 0.f;
    }

    float spin = 0.f;
    const bool bow = style && style->kind == HOLD_BOW;
    const float draw = bow ? g_fpAim : 0.f; // arco sendo puxado
    if (style)
    {
        const float up = style->kind == HOLD_WEAPON ? g_fpAim : 0.f; // em guarda: ergue a arma
        const float sway = sinf(g_fpRunPhase) * (g_fpRun * 4.f + g_fpWalk * (1.f - g_fpRun) * 5.f);
        pose.gripX = style->gripX - 16.f * up - 78.f * draw + sway * (1.f - draw);
        pose.gripY = style->gripY - 14.f * up - 36.f * draw + fabsf(sway) * 1.6f * (1.f - draw);
        tilt = style->tilt * (1.f - draw) + 30.f * up;
        inward = style->inward * (1.f - draw) + 20.f * draw;
        spin = style->spin;
        distance = style->distance * (1.f + 0.35f * draw);
        drop = 0.f;
        pose.aim = draw;
    }

    // tiro: sai da pose normal para a do recuo e volta
    sKickPose kick;
    if ((pose.isLong || revolver) && firstPersonKick(kick))
    {
        const float w = kick.weight;
        tilt += (kick.tilt - tilt) * w;
        inward += (kick.inward - inward) * w;
        pose.gripX += (kick.gripX - pose.gripX) * w;
        pose.gripY += (kick.gripY - pose.gripY) * w;
        distance += (size * kick.distance - distance) * w;
        drop *= 1.f - w;
        if (pose.aim < w && !(revolver && firstPersonOneHanded()))
            pose.aim = w; // a mao esquerda continua na arma
    }
    // golpe ou arremesso
    if (g_fpSwingWeight > 0.f)
    {
        const float w = g_fpSwingWeight;
        // o gancho e segurado ao contrario: o giro do golpe soma a meia volta dele
        const float base = style && style->inward > 512.f ? 512.f : 0.f;
        tilt += (g_fpSwing.tilt - tilt) * w;
        inward += (g_fpSwing.inward + base - inward) * w;
        pose.gripX += (g_fpSwing.gripX - pose.gripX) * w;
        pose.gripY += (g_fpSwing.gripY - pose.gripY) * w;
        distance *= 1.f + (g_fpSwing.distance - 1.f) * w;
        drop *= 1.f - w;
        pose.aim += ((g_fpSwingTwoHands ? 1.f : 0.f) - pose.aim) * w;
    }
    pose.tilt = (int)tilt & 1023;
    pose.turn = (alongZ ? 512 : 768) + (int)inward; // cano para a frente

    // ponto do modelo que fica na mao: perto da coronha nos itens compridos
    float gx = (zv.ZVX1 + zv.ZVX2) * 0.5f;
    float gy = (zv.ZVY1 + zv.ZVY2) * 0.5f;
    float gz = (zv.ZVZ1 + zv.ZVZ2) * 0.5f;
    float ax = 0.f, az = 0.f; // do ponto da mao ate o apoio no cano
    if (pose.isLong)
    {
        if (alongZ) { gz = zv.ZVZ1 + sizeZ * 0.75f; az = -sizeZ * (0.35f + 0.25f * r); }
        else        { gx = zv.ZVX1 + sizeX * 0.75f; ax = -sizeX * (0.35f + 0.25f * r); }
    }
    if (revolver) // cabo da arma
    {
        gy = zv.ZVY1 + sizeY * 0.72f;
        gz = zv.ZVZ1 + sizeZ * 0.82f;
    }
    if (style)
    {
        gx = style->gx;
        gy = style->gy;
        gz = style->gz;
    }

    const float toRad = 6.2831853f / 1024.f;
    const float ct = cosf(pose.turn * toRad), st = sinf(pose.turn * toRad);
    const float ca = cosf(pose.tilt * toRad), sa = sinf(pose.tilt * toRad);
    const float cs = cosf(spin * toRad), ss = sinf(spin * toRad);
    auto rotate = [&](float x, float y, float z, float* out)
    {
        const float side = x;
        x = side * cs - y * ss;
        y = side * ss + y * cs;
        const float rz = x * st + z * ct;
        out[0] = x * ct - z * st;
        out[1] = y * ca - rz * sa;
        out[2] = y * sa + rz * ca;
    };

    float grip[3], offset[3];
    rotate(gx, gy, gz, grip);
    rotate(ax, 0.f, az, offset);

    const float handX = (pose.gripX - 160.f) * distance / 216.f;
    const float handY = (pose.gripY - 100.f) * distance / 216.f;
    pose.x = handX - grip[0];
    pose.y = handY - grip[1];
    pose.z = distance - grip[2];
    pose.supportX = 160.f + (handX + offset[0]) * 216.f / (distance + offset[2]);
    pose.supportY = 100.f + (handY + offset[1]) * 216.f / (distance + offset[2]);
    if (revolver || style || g_fpSwingWeight > 0.5f) // a mao esquerda fecha por cima da direita
    {
        pose.supportX = pose.gripX - 13.f;
        pose.supportY = pose.gripY + 5.f;
    }
    if (bow) // a esquerda passa a segurar o arco e a direita puxa a corda ate perto do rosto
    {
        const float pull = draw * (1.f - g_fpSwingWeight);
        pose.supportX = pose.gripX;
        pose.supportY = pose.gripY;
        pose.gripX += 62.f * pull;
        pose.gripY += 26.f * pull;
    }
    // mirando: desce a arma e as maos juntas, sem mudar o angulo nem o lado (maior = mais baixo)
    pose.drop = drop;
    pose.gripY += pose.drop;
    pose.supportY += pose.drop;

    // ponta do cano: media dos pontos do modelo na extremidade oposta a coronha
    pose.muzzleX = pose.supportX;
    pose.muzzleY = pose.supportY;
    if (pose.isLong || revolver)
    {
        const float tip = (alongZ ? zv.ZVZ1 : zv.ZVX1) + length * 0.04f;
        float sum[3] = { 0.f, 0.f, 0.f };
        int count = 0;
        for (const auto& vertex : body->m_vertices)
        {
            if ((alongZ ? vertex.z : vertex.x) > tip)
                continue;
            sum[0] += vertex.x;
            sum[1] += vertex.y;
            sum[2] += vertex.z;
            count++;
        }
        if (count > 0)
        {
            float muzzle[3];
            rotate(sum[0] / count, sum[1] / count, sum[2] / count, muzzle);
            const float depth = pose.z + muzzle[2];
            if (depth > 1.f)
            {
                pose.muzzleX = 160.f + (pose.x + muzzle[0]) * 216.f / depth;
                pose.muzzleY = 100.f + (pose.y + muzzle[1]) * 216.f / depth + pose.drop;
            }
        }
    }

    // mesmos angulos de cima, na ordem em que o motor gira o modelo (Y, Z, X)
    pose.roll = 0;
    if (spin != 0.f)
    {
        const float toUnits = 1.f / toRad;
        pose.roll = (int)(asinf(ss * ct) * toUnits) & 1023;
        pose.turn = (int)(atan2f(st, cs * ct) * toUnits) & 1023;
        pose.tilt = (pose.tilt + (int)(atan2f(-ss * st, cs) * toUnits)) & 1023;
    }
    return true;
}

// arma de fogo na mao? 0 = nao, 1 = rifle, 2 = revolver
// (reconhecidas pelo script do item: sao os dois unicos do AITD1 que atiram)
int firstPersonFirearm() // usada tambem na pose da arma e em input.cpp
{
    const int item = inHandTable[currentInventory];
    if (g_gameId != AITD1 || item == -1)
        return 0;
    const int life = ListWorldObjets[item].foundLife;
    return life == 12 ? 1 : life == 365 ? 2 : 0;
}

static bool g_fpShotFlash = false; // guarda a ponta do cano no primeiro quadro do tiro

// percebe o tiro e conta o tempo; chamada uma vez por quadro, antes dos bracos
static void firstPersonUpdateShot(const tObject* player)
{
    static bool wasShooting = false;
    static unsigned int shotTime = 0;
    const int firearm = firstPersonFirearm();
    // 5 = a bala sai neste quadro (GereFrappe); sem municao o jogo nao chega aqui
    const bool shooting = firearm && player->animActionType == 5;
    if (shooting && !wasShooting)
    {
        g_fpShotGun = firearm;
        g_fpShotFlash = true;
        shotTime = timer;
    }
    wasShooting = shooting;

    // golpe ou arremesso com o item da mao: acompanha a animacao do personagem
    const int item = inHandTable[currentInventory];
    const sSwing* swing = nullptr;
    if (g_gameId == AITD1 && item != -1 && item != 2)
        for (const sSwing& candidate : g_fpSwings)
            if (candidate.anim == player->ANIM)
                swing = &candidate;
    sAnimation* anim = swing ? HQR_Get(HQ_Anims, player->ANIM) : nullptr;
    sBody* playerBody = swing && player->bodyNum != -1 ? HQR_Get(HQ_Bodys, player->bodyNum) : nullptr;
    if (anim && playerBody && player->frame >= 0 && player->frame < anim->m_numFrames && playerBody->m_scratchBuffer.size() >= 6)
    {
        const int length = anim->m_frames[player->frame].m_timestamp;
        const int elapsed = (u16)((u16)timer - *(u16*)(playerBody->m_scratchBuffer.data() + 4));
        firstPersonSwingAt(*swing, player->frame, length > 0 && elapsed < length ? (float)elapsed / length : 1.f);
    }
    else
        g_fpSwingWeight = fmaxf(g_fpSwingWeight - 0.12f, 0.f);

    g_fpShotAge = (float)(timer - shotTime);
    if (g_fpShotAge > 120.f || firearm != g_fpShotGun)
        g_fpShotGun = 0;
}

static point3dStruct g_fpMuzzle = {}; // ponta do cano no modelo do personagem, de onde a bala sai
static bool g_fpMuzzleReady = false;  // o personagem esta com a arma apontada

// Onde a bala vai bater, na tela 320x200. No jogo o tiro sai do cano, abaixo dos olhos,
// e segue reto na horizontal, mesmo olhando para cima ou para baixo.
static void firstPersonShotPoint(const tObject* player, float& screenX, float& screenY)
{
    const int half = 150;  // mesma folga da bala no script do tiro (LM_FIRE)
    const float angle = player->beta * 6.2831853f / 1024.f;
    const float forwardX = sinf(angle), forwardZ = -cosf(angle);

    // caminha ate a parede ou a criatura mais proxima, como checkLineProjectionWithActors
    float travel = 0.f;
    bool blocked = false;
    while (!blocked && travel < 12000.f)
    {
        travel += half;
        const int x = player->roomX + g_fpMuzzle.x + (int)(forwardX * travel);
        const int y = player->roomY + g_fpMuzzle.y;
        const int z = player->roomZ + g_fpMuzzle.z + (int)(forwardZ * travel);
        ZVStruct zv;
        zv.ZVX1 = x - half; zv.ZVX2 = x + half;
        zv.ZVY1 = y - half; zv.ZVY2 = y + half;
        zv.ZVZ1 = z - half; zv.ZVZ2 = z + half;
        blocked = AsmCheckListCol(&zv, &roomDataTable[player->room]) > 0;
        for (size_t i = 0; i < ListObjets.size() && !blocked; i++)
        {
            tObject* other = &ListObjets[i];
            if (other == player || other->indexInWorld == -1 || (other->objectType & AF_SPECIAL))
                continue;
            ZVStruct local = zv;
            if (other->room != player->room)
                AdjustZV(&local, player->room, other->room);
            blocked = CubeIntersect(&local, &other->zv) != 0;
        }
    }

    // do ponto atingido para a tela, com a mesma camera de firstPersonApply
    const float dx = g_fpMuzzle.x + forwardX * travel;
    const float dz = g_fpMuzzle.z + forwardZ * travel;
    const float ahead = dx * forwardX + dz * forwardZ;
    const float side = dx * forwardZ - dz * forwardX;
    const float below = g_fpMuzzle.y + (player->zv.ZVY2 - player->zv.ZVY1) * 0.875f;
    const float pitch = (int)g_fpPitch * 6.2831853f / 1024.f;
    const float depth = fmaxf(ahead * cosf(pitch) - below * sinf(pitch), 300.f);
    screenX = 160.f + side * 180.f / depth;
    screenY = 100.f + (below * cosf(pitch) + ahead * sinf(pitch)) * 216.f / depth;
    // sempre visivel e sem ficar escondida atras da arma
    screenX = fminf(fmaxf(screenX, 110.f), 210.f);
    screenY = fminf(fmaxf(screenY, 12.f), 150.f);
}

// mira vermelha no ponto em que a bala vai bater, enquanto a arma esta apontada
static void firstPersonDrawCrosshair(const tObject* player, bool restart)
{
    static float aimX = 160.f, aimY = 100.f;
    float x, y;
    firstPersonShotPoint(player, x, y);
    const float follow = restart ? 1.f : 0.35f; // desliza ate o novo ponto, sem pular
    aimX += (x - aimX) * follow;
    aimY += (y - aimY) * follow;

    // ajustes: tamanho e grossura da mira, em pontos da tela 320x200
    const float size = 5.f, thick = 0.6f, border = 0.5f;
    const int black = firstPersonColor(0, 0, 0);
    const int red = firstPersonColor(255, 0, 0);
    for (int pass = 0; pass < 2; pass++) // contorno preto e depois o vermelho
    {
        const float a = pass ? size : size + border;
        const float b = pass ? thick : thick + border;
        const float across[4][2] = { { -a, -b }, { a, -b }, { a, b }, { -a, b } };
        const float down[4][2] = { { -b, -a }, { b, -a }, { b, a }, { -b, a } };
        firstPersonScreenPoly(across, 4, aimX, aimY, 50.001f, false, pass ? red : black);
        firstPersonScreenPoly(down, 4, aimX, aimY, 50.001f, false, pass ? red : black);
    }
}

// clarao e fumaca saindo do cano; age = tempo desde o tiro (60 = 1 segundo)
static void firstPersonDrawShot(float age, float x, float y, float scale)
{
    const float flashTime = 7.f, smokeTime = 45.f;
    float ring[8][2];

    // fumaca: tres nuvens que sobem, crescem e somem
    for (int i = 0; i < 3; i++)
    {
        const float t = (age - 3.f - i * 4.f) / (smokeTime - 8.f);
        if (t <= 0.f || t >= 1.f)
            continue;
        const float radius = (t < 0.4f ? 3.f + 12.f * t : 7.8f * (1.f - t) / 0.6f) * scale;
        for (int k = 0; k < 8; k++)
        {
            const float wobble = 0.8f + 0.4f * firstPersonNoise(k, i);
            ring[k][0] = radius * wobble * cosf(k * 0.7853982f);
            ring[k][1] = radius * wobble * sinf(k * 0.7853982f);
        }
        const float grey = 135.f - 45.f * t - i * 10.f;
        firstPersonScreenPoly(ring, 8, x + (i - 1) * 5.f * t, y - (10.f + 26.f * t) * scale + i * 3.f, 50.001f, false,
                              firstPersonColor((int)grey, (int)grey, (int)(grey * 0.95f)));
    }

    if (age >= flashTime)
        return;

    // clarao: pontas laranja e amarelas em volta de um miolo branco
    const float size = (1.f - 0.6f * age / flashTime) * scale;
    for (int layer = 0; layer < 2; layer++)
    {
        const int color = layer ? firstPersonColor(255, 220, 90) : firstPersonColor(235, 120, 30);
        for (int k = 0; k < 8; k++)
        {
            const float angle = k * 0.7853982f + 0.3f;
            const float reach = (layer ? 13.f : 22.f) * (0.65f + 0.5f * firstPersonNoise(k, 7)) * size;
            const float base = (layer ? 4.f : 6.f) * size;
            const float spike[3][2] = { { -base * sinf(angle), base * cosf(angle) },
                                        { reach * cosf(angle), reach * sinf(angle) },
                                        { base * sinf(angle), -base * cosf(angle) } };
            firstPersonScreenPoly(spike, 3, x, y, 50.001f, false, color);
        }
    }
    for (int k = 0; k < 8; k++)
    {
        ring[k][0] = 4.5f * size * cosf(k * 0.7853982f);
        ring[k][1] = 4.5f * size * sinf(k * 0.7853982f);
    }
    firstPersonScreenPoly(ring, 8, x, y, 50.001f, false, firstPersonColor(255, 255, 255));
}

// desenha o item na mao direita, com o mesmo modelo do inventario
static void firstPersonDrawHandItem()
{
    // levanta a arma enquanto a acao (espaco / botao esquerdo) esta pressionada
    g_fpAim += Click ? 0.25f : -0.2f;
    if (g_fpAim > 1.f) g_fpAim = 1.f;
    if (g_fpAim < 0.f) g_fpAim = 0.f;

    tObject* player = &ListObjets[currentCameraTargetActor];
    const bool running = player->trackMode == 1 && player->speed == 5;
    g_fpRun += running ? 0.2f : -0.2f;
    if (g_fpRun > 1.f) g_fpRun = 1.f;
    if (g_fpRun < 0.f) g_fpRun = 0.f;
    // speed: 4 = andando, 5 = correndo, -1 = de re
    const bool walking = player->trackMode == 1 && (player->speed == 4 || player->speed == -1);
    g_fpWalk += walking ? 0.2f : -0.2f;
    if (g_fpWalk > 1.f) g_fpWalk = 1.f;
    if (g_fpWalk < 0.f) g_fpWalk = 0.f;

    if (running || walking)
        firstPersonAnimPhase(player, g_fpRunPhase); // ritmo da animacao do personagem
    else if (g_fpRun <= 0.f && g_fpWalk <= 0.f)
        g_fpRunPhase = 0.f;

    sHandPose pose;
    if (!firstPersonHandPose(pose))
        return;
    sBody* body = firstPersonHandBody();

    // camera propria, so para o item (nao muda com o olhar para cima/baixo)
    const int angleX = transformX, angleY = transformY, angleZ = transformZ;
    const int posX = translateX, posY = translateY, posZ = translateZ;
    const int centerX = cameraCenterX, centerY = cameraCenterY;
    const int persp = cameraPerspective, fovX = cameraFovX, fovY = cameraFovY;

    SetAngleCamera(0, 0, 0);
    SetPosCamera(0, 0, 0);
    SetProjection(160, 100 + (int)pose.drop, 0, 216, 216);

    extern bool g_fpViewModel;
    g_fpViewModel = true;
    AffObjet((int)pose.x, (int)pose.y, (int)pose.z, pose.tilt, pose.turn, pose.roll, body);
    g_fpViewModel = false;

    SetAngleCamera(angleX, angleY, angleZ);
    SetPosCamera(posX, posY, posZ);
    SetProjection(centerX, centerY, persp, fovX, fovY);

    // dedos por cima do item, fechando a mao
    const bool emily = g_gameId == AITD1 && CVars[getCVarsIdx(CHOOSE_PERSO)] == 1;
    const int skin = emily ? firstPersonColor(149, 96, 70) : firstPersonColor(141, 111, 89);
    static const float fingers[4][2] = { { -9, -2 }, { 3, -8 }, { 8, 1 }, { -4, 8 } };
    firstPersonScreenPoly(fingers, 4, pose.gripX, pose.gripY, 50.001f, false, skin);
    if (pose.aim > 0.5f)
        firstPersonScreenPoly(fingers, 4, pose.supportX, pose.supportY, 50.001f, false, skin);

    // arma de fogo: mira e tiro. O clarao fica onde o cano estava ao disparar
    const int firearm = firstPersonFirearm();
    static float flashX = 0.f, flashY = 0.f;
    if (g_fpShotGun)
    {
        if (g_fpShotFlash)
        {
            flashX = pose.muzzleX;
            flashY = pose.muzzleY;
            g_fpShotFlash = false;
        }
        if (g_fpShotAge < 45.f)
            firstPersonDrawShot(g_fpShotAge, flashX, flashY, g_fpShotGun == 1 ? 1.f : 0.8f);
    }
    // durante o recuo a arma nao esta apontada: a mira some e volta com ela
    sKickPose kick;
    const bool kicked = firstPersonKick(kick) && kick.weight > 0.3f;
    static bool wasAiming = false;
    const bool aiming = firearm && g_fpMuzzleReady && g_fpAim > 0.5f && !kicked && !g_firstPersonFlip;
    if (aiming)
        firstPersonDrawCrosshair(player, !wasAiming);
    wasAiming = aiming;
}

// bracos do personagem balancando enquanto ele corre
static void firstPersonDrawArms()
{
    static float phase = 0.f;
    static float show = 0.f; // 0 = escondidos, 1 = na tela

    tObject* player = &ListObjets[currentCameraTargetActor];
    const bool running = player->trackMode == 1 && player->speed == 5;

    // empurrando: acoes na mao (objeto 2), modo 256 (vars[90]) e acao pressionada
    static float push = 0.f; // 0 = escondidas, 1 = as duas maos na frente
    const bool pushing = g_gameId == AITD1 && Click && inHandTable[currentInventory] == 2 && vars[90] == 256;
    push += pushing ? 0.2f : -0.2f;
    if (push > 1.f) push = 1.f;
    if (push < 0.f) push = 0.f;

    // procurando/abrindo: mesmo esquema, modo 64
    static float search = 0.f;
    const bool searching = g_gameId == AITD1 && Click && inHandTable[currentInventory] == 2 && vars[90] == 64;
    search += searching ? 0.2f : -0.2f;
    if (search > 1.f) search = 1.f;
    if (search < 0.f) search = 0.f;

    // luta: qualquer acao do objeto 2 que nao seja procurar (64), fechar (128) ou empurrar (256)
    static float guard = 0.f; // 0 = bracos escondidos, 1 = em guarda
    static int strike = 0;       // 8 = direita (abre e vem de lado), 4 = esquerda (gancho de baixo), 1 = chute
    static int lastDir = 8;      // ultima seta apertada durante a luta
    static int strikeAnim = -1;  // animacao de golpe do personagem em andamento
    static float windUp = 0.f;   // 0..1 = puxando o golpe
    static float reach = 0.f;    // 0..1 = golpe esticado
    const bool actions = g_gameId == AITD1 && inHandTable[currentInventory] == 2
        && vars[90] != 64 && vars[90] != 128 && vars[90] != 256;
    const bool fighting = actions && Click;
    if (fighting && JoyD)
        lastDir = (JoyD & 8) ? 8 : (JoyD & 4) ? 4 : 1;

    // o golpe segue a animacao do proprio personagem: mesma demora e mesmo momento do impacto
    if (strikeAnim != -1 && player->ANIM != strikeAnim)
        strikeAnim = -1;
    if (actions && strikeAnim == -1 && player->animActionType != 0 && player->ANIM == player->animActionANIM)
    {
        strikeAnim = player->ANIM;
        strike = lastDir;
    }
    if (strikeAnim != -1)
    {
        static float strikePhase = 0.f;
        firstPersonAnimPhase(player, strikePhase);
        const float t = strikePhase / 6.2831853f; // 0 = inicio, 1 = fim da animacao

        float hitAt = 0.65f; // momento do impacto dentro da animacao
        sAnimation* anim = HQR_Get(HQ_Anims, strikeAnim);
        if (anim && player->animActionFRAME > 0 && player->animActionFRAME < anim->m_numFrames)
        {
            int total = 0, before = 0;
            for (int i = 0; i < anim->m_numFrames; i++)
            {
                if (i == player->animActionFRAME)
                    before = total;
                total += anim->m_frames[i].m_timestamp;
            }
            if (total > 0)
                hitAt = (float)before / total;
        }
        if (hitAt < 0.3f) hitAt = 0.3f;
        if (hitAt > 0.85f) hitAt = 0.85f;

        const float snap = hitAt - 0.12f; // o golpe dispara pouco antes do impacto
        if (t < snap)
        {
            windUp = fminf(t / (snap * 0.6f), 1.f);
            reach = 0.f;
        }
        else if (t < hitAt + 0.1f)
        {
            reach = fminf((t - snap) / 0.12f, 1.f);
            windUp = 1.f - reach;
        }
        else
        {
            reach = fmaxf(1.f - (t - hitAt - 0.1f) / (0.9f - hitAt), 0.f);
            windUp = 0.f;
        }
    }
    else
    {
        windUp = fmaxf(windUp - 0.15f, 0.f);
        reach = fmaxf(reach - 0.15f, 0.f);
        if (windUp <= 0.f && reach <= 0.f)
            strike = 0;
    }

    guard += fighting || strikeAnim != -1 ? 0.2f : -0.2f;
    if (guard > 1.f) guard = 1.f;
    if (guard < 0.f) guard = 0.f;

    // o chute e desenhado em 3D, em firstPersonDrawLegs
    const bool kicking = strike == 1 && guard > 0.f;
    g_fpKickUp = kicking ? windUp : 0.f;
    g_fpKickOut = kicking ? reach : 0.f;

    show += running ? 0.25f : -0.2f;
    if (show > 1.f) show = 1.f;
    sHandPose pose;
    const bool holding = firstPersonHandPose(pose); // o braco direito segura o item
    if (show <= 0.f)
    {
        show = 0.f;
        phase = 0.f;
        if (!holding && push <= 0.f && search <= 0.f && guard <= 0.f)
            return;
    }
    if (running)
        firstPersonAnimPhase(player, phase);

    // CHOOSE_PERSO: 0 = Carnby, 1 = Emily
    const bool emily = g_gameId == AITD1 && CVars[getCVarsIdx(CHOOSE_PERSO)] == 1;
    // cores de cada personagem (ajuste o RGB aqui)
    int sleeve = emily ? firstPersonColor(51, 51, 44) : firstPersonColor(40, 62, 47);
    int shade = emily ? firstPersonColor(40, 40, 36) : firstPersonColor(36, 55, 44);
    int cuff = emily ? firstPersonColor(51, 51, 44) : firstPersonColor(40, 62, 47);
    int skin = emily ? firstPersonColor(149, 96, 70) : firstPersonColor(141, 111, 89);
    int skinShade = emily ? firstPersonColor(134, 85, 59) : firstPersonColor(120, 92, 72);

    // Carnby: braco mais largo
    static const float carnbyTop[4][2] = { { 258, 250 }, { 222, 160 }, { 246, 150 }, { 318, 244 } };
    static const float carnbySide[4][2] = { { 318, 244 }, { 246, 150 }, { 258, 151 }, { 344, 240 } };
    static const float carnbyCuff[4][2] = { { 226, 170 }, { 222, 160 }, { 246, 150 }, { 252, 158 } };
    static const float carnbyHand[6][2] = { { 222, 160 }, { 213, 148 }, { 215, 137 }, { 228, 132 }, { 242, 139 }, { 246, 150 } };
    static const float carnbyFingers[4][2] = { { 213, 148 }, { 215, 137 }, { 228, 132 }, { 224, 146 } };

    // Emily: braco e mao mais finos
    static const float emilyTop[4][2] = { { 270, 250 }, { 225, 159 }, { 243, 151 }, { 310, 244 } };
    static const float emilySide[4][2] = { { 310, 244 }, { 243, 151 }, { 254, 152 }, { 332, 240 } };
    static const float emilyCuff[4][2] = { { 229, 168 }, { 225, 159 }, { 243, 151 }, { 248, 158 } };
    static const float emilyHand[6][2] = { { 225, 159 }, { 218, 148 }, { 219, 138 }, { 228, 134 }, { 239, 140 }, { 243, 151 } };
    static const float emilyFingers[4][2] = { { 218, 148 }, { 219, 138 }, { 228, 134 }, { 226, 146 } };

    // mao aberta (correndo): chata e pontuda, sem polegar aparente, como na 3a pessoa
    static const float carnbyPalm[4][2] = { { 224, 159 }, { 216, 143 }, { 232, 138 }, { 244, 151 } };
    static const float carnbyTip[4][2] = { { 216, 143 }, { 209, 127 }, { 217, 124 }, { 232, 138 } };
    static const float emilyPalm[4][2] = { { 226, 158 }, { 220, 145 }, { 233, 142 }, { 242, 152 } };
    static const float emilyTip[4][2] = { { 220, 145 }, { 215, 132 }, { 221, 130 }, { 233, 142 } };

    const float (*armTop)[2] = emily ? emilyTop : carnbyTop;
    const float (*armSide)[2] = emily ? emilySide : carnbySide;
    const float (*cuffBand)[2] = emily ? emilyCuff : carnbyCuff;
    const float (*hand)[2] = emily ? emilyHand : carnbyHand;
    const float (*fingers)[2] = emily ? emilyFingers : carnbyFingers;

    // luta: punhos em guarda, socos e chute
    if (guard > 0.f)
    {
        static const float fist[6][2] = { { 214, 170 }, { 204, 154 }, { 208, 139 }, { 224, 134 }, { 238, 144 }, { 238, 160 } };
        static const float knuckles[4][2] = { { 204, 154 }, { 208, 139 }, { 224, 134 }, { 221, 150 } };
        // posicoes na tela 320x200 (lado direito; o esquerdo e espelhado): { mao x, mao y, cotovelo x, cotovelo y }
        static const float rest[4]     = { 221.f, 150.f, 296.f, 248.f };
        static const float swingOut[4] = { 305.f, 136.f, 352.f, 178.f }; // direita: abre o braco para o lado
        static const float swingEnd[4] = {  98.f, 122.f, 240.f, 176.f }; // e varre ate passar bem do centro (anim 263)
        static const float hookBack[4] = { 292.f, 190.f, 352.f, 222.f }; // esquerda: carrega embaixo, ao lado
        static const float hookEnd[4]  = { 112.f,  98.f, 226.f, 184.f }; // e sobe cruzando para o outro lado, na altura dos olhos (anim 265)
        // Emily: guarda fechada no peito, golpes de mao semifechada (8 = direita, 4 = esquerda)
        static const float eRest[4]      = { 196.f, 150.f, 270.f, 234.f };
        static const float eRightBack[4] = { 308.f, 126.f, 352.f, 170.f }; // abre o braco para o lado
        static const float eRightEnd[4]  = {  86.f, 134.f, 220.f, 174.f }; // e cruza ate passar do centro
        static const float eLeftBack[4]  = { 286.f, 168.f, 350.f, 216.f };
        static const float eLeftEnd[4]   = { 104.f, 128.f, 218.f, 184.f }; // cruza para o lado direito
        static const float eKickR[4]     = { 298.f, 150.f, 346.f, 200.f }; // chute: direita aberta para o lado
        static const float eKickL[4]     = { 262.f,  76.f, 334.f, 160.f }; // chute: esquerda erguida
        const float slim = emily ? 0.72f : 1.f; // bracos da Emily mais finos
        for (int side = 0; side < 2; side++)
        {
            const bool mirror = side == 1;
            const bool active = strike == (mirror ? 4 : 8);
            const float w = active ? windUp : 0.f;
            const float e = active ? reach : 0.f;
            const float* start = emily ? eRest : rest;
            const float* back = emily ? (mirror ? eLeftBack : eRightBack) : (mirror ? hookBack : swingOut);
            const float* end = emily ? (mirror ? eLeftEnd : eRightEnd) : (mirror ? hookEnd : swingEnd);

            float v[4];
            for (int i = 0; i < 4; i++)
                v[i] = start[i] + (back[i] - start[i]) * w + (end[i] - start[i]) * e;
            bool open = emily && active && (w > 0.05f || e > 0.05f); // mao semifechada
            if (emily)
            {
                if (active && !mirror) // golpe direito passa por cima, em arco
                    v[1] -= 72.f * w * e;
                if (!mirror && strike == 4) // golpe esquerdo: a direita vai junto a frente
                {
                    v[0] -= 16.f * reach;
                    v[1] += 16.f * reach;
                    open = reach > 0.05f;
                }
                if (strike == 1)
                {
                    const float pose = fminf(windUp + reach, 1.f);
                    const float* kick = mirror ? eKickL : eKickR;
                    for (int i = 0; i < 4; i++)
                        v[i] += (kick[i] - v[i]) * pose;
                    open = pose > 0.5f;
                }
            }
            else
            {
                if (mirror) // curva do gancho: abre para o lado e para baixo antes de subir
                {
                    const float arc = 4.f * w * e;
                    v[0] += 46.f * arc;
                    v[1] += 18.f * arc;
                    v[2] += 22.f * arc;
                    v[3] += 10.f * arc;
                }
                // no chute as maos abaixam: a esquerda fica visivel, mais baixa; a direita sai da tela
                if (strike == 1)
                {
                    const float drop = fminf(windUp + reach, 1.f);
                    v[0] += (mirror ? -22.f : 30.f) * drop; // lado (negativo = para o centro)
                    v[1] += (mirror ? 28.f : 75.f) * drop;  // mao para baixo
                    v[2] += (mirror ? 0.f : 20.f) * drop;
                    v[3] += (mirror ? 12.f : 60.f) * drop;  // cotovelo para baixo
                }
            }
            // balanco da guarda (anim 264): Carnby sobe e desce um punho de cada vez;
            // a Emily leva as duas maos juntas para um lado e para o outro
            const float calm = 1.f - fminf(windUp + reach, 1.f);
            const float shift = emily ? sinf(timer * 0.105f) * 9.f * calm * (mirror ? -1.f : 1.f) : 0.f;
            const float down = (1.f - guard) * 110.f
                + (emily ? sinf(timer * 0.21f) * 2.f : sinf(timer * 0.063f + side * 3.14159f) * 7.f * calm);
            const float hx = v[0] + shift, hy = v[1] + down, ex = v[2] + shift * 0.5f, ey = v[3] + down;

            // braco: faixa do cotovelo ate o punho, em qualquer direcao
            float ux = hx - ex, uy = hy - ey;
            const float len = sqrtf(ux * ux + uy * uy);
            ux /= len;
            uy /= len;
            const float wx = hx - ux * 14.f, wy = hy - uy * 14.f;
            const float a[4][2] = { { ex - uy * 30.f * slim, ey + ux * 30.f * slim }, { wx - uy * 13.f * slim, wy + ux * 13.f * slim },
                                    { wx + uy * 13.f * slim, wy - ux * 13.f * slim }, { ex + uy * 30.f * slim, ey - ux * 30.f * slim } };
            // parte de cima do braco: do cotovelo ao ombro (fora da tela)
            const float sx = 360.f, sy = 262.f + down;
            float vx = ex - sx, vy = ey - sy;
            const float armLen = sqrtf(vx * vx + vy * vy);
            vx /= armLen;
            vy /= armLen;
            const float upper[4][2] = { { sx - vy * 46.f * slim, sy + vx * 46.f * slim }, { ex - vy * 30.f * slim, ey + vx * 30.f * slim },
                                        { ex + vy * 30.f * slim, ey - vx * 30.f * slim }, { sx + vy * 46.f * slim, sy - vx * 46.f * slim } };
            float elbow[8][2]; // arredonda a junta, sem deixar fresta
            for (int i = 0; i < 8; i++)
            {
                elbow[i][0] = ex + 30.f * cosf(i * 0.7853982f);
                elbow[i][1] = ey + 30.f * sinf(i * 0.7853982f);
            }
            firstPersonScreenPoly(upper, 4, 0.f, 0.f, 63.f, mirror, shade);
            firstPersonScreenPoly(elbow, 8, 0.f, 0.f, 62.5f, mirror, shade);
            firstPersonScreenPoly(a, 4, 0.f, 0.f, 62.f, mirror, sleeve);
            if (open)
            {
                // { ao longo do braco, para o lado }: mao semifechada: palma, dedos dobrados e polegar recolhido
                static const float palm[4][2] = { { 0, -9 }, { 16, -13 }, { 16, 11 }, { 0, 9 } };
                static const float flat[4][2] = { { 16, -13 }, { 27, -9 }, { 28, 6 }, { 16, 11 } };
                static const float thumb[5][2] = { { 2, 8 }, { 12, 9 }, { 21, 11 }, { 18, 16 }, { 4, 14 } };
                auto part = [&](const float (*p)[2], int n, float z, int color)
                {
                    float q[5][2];
                    for (int i = 0; i < n; i++)
                    {
                        q[i][0] = wx + ux * p[i][0] - uy * p[i][1];
                        q[i][1] = wy + uy * p[i][0] + ux * p[i][1];
                    }
                    firstPersonScreenPoly(q, n, 0.f, 0.f, z, mirror, color);
                };
                part(palm, 4, 58.f, skin);
                part(thumb, 5, 57.f, skin);
                part(flat, 4, 56.f, skinShade);
            }
            else
            {
                // o punho foi desenhado em torno de (221, 150); o da Emily e menor
                const float size = emily ? 0.8f : 1.f;
                float f[6][2], k[4][2];
                for (int i = 0; i < 6; i++)
                {
                    f[i][0] = hx + (fist[i][0] - 221.f) * size;
                    f[i][1] = hy + (fist[i][1] - 150.f) * size;
                }
                for (int i = 0; i < 4; i++)
                {
                    k[i][0] = hx + (knuckles[i][0] - 221.f) * size;
                    k[i][1] = hy + (knuckles[i][1] - 150.f) * size;
                }
                firstPersonScreenPoly(f, 6, 0.f, 0.f, 58.f, mirror, skin);
                firstPersonScreenPoly(k, 4, 0.f, 0.f, 56.f, mirror, skinShade);
            }
        }
        return;
    }

    // procurando: maos para a frente, palmas para baixo, mexendo alternadas
    if (search > 0.f)
    {
        static const float arm[4][2] = { { 264, 250 }, { 202, 164 }, { 222, 154 }, { 318, 244 } };
        // mao aberta: palma, bloco dos dedos (juntos) e polegar virado para o centro
        static const float palm[4][2] = { { 202, 164 }, { 184, 147 }, { 208, 137 }, { 222, 154 } };
        static const float flat[4][2] = { { 184, 147 }, { 171, 127 }, { 192, 118 }, { 208, 137 } };
        static const float thumb[5][2] = { { 202, 164 }, { 188, 167 }, { 170, 159 }, { 172, 152 }, { 192, 155 } };
        for (int side = 0; side < 2; side++)
        {
            const bool mirror = side == 1;
            const float move = sinf(timer * 0.12f + (mirror ? 3.14159f : 0.f));
            const float dx = move * 4.f;
            const float dy = (1.f - search) * 110.f + (mirror ? -8.f : 4.f) + move * 6.f;
            firstPersonScreenPoly(arm, 4, dx, dy, 62.f, mirror, sleeve);
            firstPersonScreenPoly(palm, 4, dx, dy, 58.f, mirror, skin);
            firstPersonScreenPoly(thumb, 5, dx, dy, 57.f, mirror, skin);
            firstPersonScreenPoly(flat, 4, dx, dy, 56.f, mirror, skinShade);
        }
        return;
    }

    // empurrando: bracos esticados e maos abertas, no lugar do desenho normal
    if (push > 0.f)
    {
        static const float pushArm[4][2] = { { 262, 250 }, { 214, 150 }, { 238, 144 }, { 318, 244 } };
        static const float pushPalm[4][2] = { { 212, 150 }, { 207, 128 }, { 238, 123 }, { 240, 146 } };
        static const float pushFingers[4][2] = { { 207, 128 }, { 209, 108 }, { 235, 104 }, { 238, 123 } };
        static const float pushThumb[4][2] = { { 212, 150 }, { 194, 138 }, { 198, 130 }, { 210, 136 } };
        // sobem de baixo da tela e balancam devagar (0.05 = velocidade, 5 = altura)
        const float dy = (1.f - push) * 110.f + sinf(timer * 0.05f) * 5.f;
        for (int side = 0; side < 2; side++)
        {
            const bool mirror = side == 1;
            firstPersonScreenPoly(pushArm, 4, 0.f, dy, 62.f, mirror, sleeve);
            firstPersonScreenPoly(pushPalm, 4, 0.f, dy, 58.f, mirror, skin);
            firstPersonScreenPoly(pushThumb, 4, 0.f, dy, 57.f, mirror, skin);
            firstPersonScreenPoly(pushFingers, 4, 0.f, dy, 56.f, mirror, skinShade);
        }
        return;
    }

    for (int side = 0; side < 2; side++)
    {
        const bool mirror = side == 1;
        const bool grip = holding && !mirror;
        const bool support = holding && mirror && pose.aim > 0.f;
        const float visible = grip || support ? 1.f : show;
        if (visible <= 0.f)
            continue;
        const float swing = grip || support ? 0.f : sinf(phase + (mirror ? 3.14159f : 0.f));
        const float spread = 46.f; // afastamento do centro (maior = bracos mais separados)
        float dx = spread + swing * 6.f;
        float dy = swing * 24.f + (1.f - visible) * 90.f;
        // o centro da mao no desenho fica em (229, 144)
        if (grip)
        {
            dx = pose.gripX - 229.f;
            dy = pose.gripY - 144.f;
        }
        if (support) // a mao esquerda sobe de baixo ate o cano
        {
            dx = 320.f - pose.supportX - 229.f;
            dy = pose.supportY - 144.f + (1.f - pose.aim) * 90.f;
        }

        if (!grip && !support)
            // mao livre: a que sobe para mais baixo e a que desce some da tela
            dy = 48.f + swing * 40.f + (1.f - visible) * 90.f;
        // quando a mao sobe muito, estica o braco ate embaixo da tela
        float top[4][2], edge[4][2];
        for (int i = 0; i < 4; i++)
        {
            top[i][0] = armTop[i][0];
            edge[i][0] = armSide[i][0];
            top[i][1] = armTop[i][1] > 200.f && armTop[i][1] + dy < 245.f ? 245.f - dy : armTop[i][1];
            edge[i][1] = armSide[i][1] > 200.f && armSide[i][1] + dy < 245.f ? 245.f - dy : armSide[i][1];
            if (grip && g_fpSwingWeight > 0.f) // no golpe a mao cruza a tela, mas o ombro fica no lugar
            {
                const float shoulder = -dx * 0.7f * g_fpSwingWeight;
                if (armTop[i][1] > 200.f) top[i][0] += shoulder;
                if (armSide[i][1] > 200.f) edge[i][0] += shoulder;
            }
        }
        firstPersonScreenPoly(top, 4, dx, dy, 62.f, mirror, sleeve);
        firstPersonScreenPoly(edge, 4, dx, dy, 61.f, mirror, shade);
        firstPersonScreenPoly(cuffBand, 4, dx, dy, 59.f, mirror, cuff);
        if (grip || support) // segurando a arma: mao fechada
        {
            firstPersonScreenPoly(hand, 6, dx, dy, 58.f, mirror, skin);
            firstPersonScreenPoly(fingers, 4, dx, dy, 56.f, mirror, skinShade);
        }
        else // correndo com a mao livre: aberta
        {
            firstPersonScreenPoly(emily ? emilyPalm : carnbyPalm, 4, dx, dy, 58.f, mirror, skin);
            firstPersonScreenPoly(emily ? emilyTip : carnbyTip, 4, dx, dy, 56.f, mirror, skinShade);
        }
    }
}

// true enquanto o menu ESC redesenha a cena dentro do quadro
bool g_menuSceneRender = false;

void AllRedraw(int flagFlip)
{
    uiLayer.fill(0);

	//if(flagFlip == 2)
	{
		if(cameraBackgroundChanged)
		{
			osystem_CopyBlockPhys((unsigned char*)aux,0,0,320,200);
			cameraBackgroundChanged = false;
		}
	}

	if(flagFlip== 0)
	{
		//ClsAuxLog();
	}
	else
	{
		NbPhysBoxs = 0;
		FastCopyScreen(aux2,logicalScreen);
	}

	SetClip(0,0,319,199);
	NbLogBoxs = 0;

	for(int i=0;i<NbAffObjets + NbAnim2D;i++)
	{
		int currentDrawActor = Index[i];
        if (currentDrawActor & 0x8000) {
            // Anim2d
            SetClip(0, 0, 319, 199);
            int num = currentDrawActor & 0x7FFF;
            AffHyb(TabAnim2d[num].pAnim->id, 0, 0, PtrAnim2D);

            // TODO: Clipping stuff
            osystem_CopyBlockPhys((unsigned char*)logicalScreen, 0, 0, 320, 200);
        }
        else {
            tObject* actorPtr = &ListObjets[currentDrawActor];

            // this is commented out to draw actors backed into the background
            //if(actorPtr->_flags & (AF_ANIMATED + AF_DRAWABLE + AF_SPECIAL))
            {
                actorPtr->objectType &= ~AF_DRAWABLE;

                if (actorPtr->objectType & AF_SPECIAL)
                {
                    AffSpecialObjet(currentDrawActor);
                }
                else
                {
                    if (actorPtr->objectType & AF_OBJ_2D) {
                        sHybrid* pHybrid = HQR_Get(HQ_Hybrides, actorPtr->ANIM);
                        s16 numHybrid = pHybrid->animations[actorPtr->bodyNum].anims[actorPtr->frame].id;
                        AffHyb(numHybrid, 0, 0, pHybrid);

                        // TODO: bounding volume
                    }
                    else
                    {
                        sBody* bodyPtr = HQR_Get(HQ_Bodys, actorPtr->bodyNum);

                        if (HQ_Load)
                        {
                            //          initAnimInBody(actorPtr->FRAME, HQR_Get(listAnim, actorPtr->ANIM), bodyPtr);
                        }

                        // o modelo do jogador continua sendo calculado (ataques), so nao e desenhado
                        g_hideModel = g_firstPerson && (currentDrawActor == currentCameraTargetActor || fpIsWholeWindow(actorPtr));
                        AffObjet(actorPtr->worldX + actorPtr->stepX, actorPtr->worldY + actorPtr->stepY, actorPtr->worldZ + actorPtr->stepZ, actorPtr->alpha, actorPtr->beta, actorPtr->gamma, bodyPtr);
                        g_hideModel = false;
                        // guarda a ponta do cano enquanto os pontos do modelo do jogador estao calculados
                        if (g_firstPerson && currentDrawActor == currentCameraTargetActor && firstPersonIsPlayer())
                        {
                            const int gun = firstPersonFirearm();
                            const int point = gun == 1 ? 19 : 17; // pontos do LM_FIRE de cada arma
                            const bool aimPose = actorPtr->ANIM == (gun == 1 ? 13 : 127);
                            g_fpMuzzleReady = gun && aimPose && point < (int)bodyPtr->m_groups.size();
                            if (g_fpMuzzleReady)
                                getHotPoint(point, bodyPtr, &g_fpMuzzle);
                        }

                        if (actorPtr->animActionType != 0)
                        {
                            if (actorPtr->hotPointID != -1)
                            {
                                getHotPoint(actorPtr->hotPointID, bodyPtr, &actorPtr->hotPoint);
                            }
                        }
                    }
                }

                if (BBox3D1 < 0)
                    BBox3D1 = 0;
                if (BBox3D3 > 319)
                    BBox3D3 = 319;
                if (BBox3D2 < 0)
                    BBox3D2 = 0;
                if (BBox3D4 > 199)
                    BBox3D4 = 199;

                if (BBox3D1 <= 319 && BBox3D2 <= 199 && BBox3D3 >= 0 && BBox3D4 >= 0) // is the character on screen ?
                {
                    if (g_gameId == AITD1)
                    {
                        if (actorPtr->indexInWorld == CVars[getCVarsIdx(LIGHT_OBJECT)])
                        {
                            lightX = (BBox3D3 + BBox3D1) / 2;
                            lightY = (BBox3D4 + BBox3D2) / 2;
                        }
                    }

#ifdef FITD_DEBUGGER
                    if (backgroundMode == backgroundModeEnum_2D && !g_firstPerson)
#endif
                    {
                        //if(g_gameId == AITD1)
                        drawBgOverlay(actorPtr);
                    }
                    //addToRedrawBox();
                }
                else
                {
                    actorPtr->screenYMax = -1;
                    actorPtr->screenXMax = -1;
                    actorPtr->screenYMin = -1;
                    actorPtr->screenXMin = -1;
                }
            }
        }
	}

#ifdef FITD_DEBUGGER
    {
        if (backgroundMode == backgroundModeEnum_3D)
        {
            for (int i = 0; i < NUM_MAX_OBJECT; i++)
            {
                tObject* actorPtr = &ListObjets[i];

                if (actorPtr->indexInWorld != -1)
                {
                    drawZv(actorPtr);
                }
            }
        }

        /////////////////////////////////////
        for (int i = 0; i < getNumberOfRoom(); i++)
        {
            if (hardColDisplayMode != displayNone) {
                drawHardCol(i);
            }

            if (sceColDisplayMode != displayNone) {
                drawSceZone(i);
            }
        }

        //drawConverZones();
        //drawMaskZones();
    }
#endif

	if (g_firstPerson)
	{
		firstPersonDrawWalls();
		if (currentCameraTargetActor != -1 && firstPersonIsPlayer())
		{
			firstPersonUpdateShot(&ListObjets[currentCameraTargetActor]);
			firstPersonDrawLegs();
			firstPersonDrawArms();
			firstPersonDrawHandItem();
		}
		else if (currentCameraTargetActor != -1 && g_gameId == AITD1 && g_currentFloor == 0 && currentRoom == 0)
		{
			fpWindowGlass(); // visao da criatura: por ultimo, para a sala aparecer atraves do vidro
		}
	}

	if(!g_menuSceneRender && drawTextOverlay())
	{
		//addToRedrawBox();
	}

	if(!lightOff)
	{
		if(flagFlip)
		{
			if(flagFlip==2 || lightVar2)
			{
				//makeBlackPalette();
				osystem_flip(NULL);
				FadeInPhys(0x10,0);
				lightVar2 = 0;
			}
			else
			{
				//osystem_flip(NULL);
			}
		}
		else
		{
			//mainDrawSub1();
		}
	}
	else
	{
	}

	//    osystem_stopFrame();

	//	osystem_flip(NULL);

	flagRedraw = 0;
}

void walkStep(int angle1, int angle2, int angle3)
{
	Rotate(angle3,angle1,angle2,&animMoveZ,&animMoveX);
}

void addActorToBgInscrust(int actorIdx)
{
	ListObjets[actorIdx].objectType |= AF_BOXIFY + AF_DRAWABLE;
	ListObjets[actorIdx].objectType &= ~AF_ANIMATED;

	//FlagRefreshAux2 = 1;
}

int CubeIntersect(ZVStruct* zvPtr1,ZVStruct* zvPtr2)
{
	if(zvPtr1->ZVX1 >= zvPtr2->ZVX2)
		return 0;

	if(zvPtr2->ZVX1 >= zvPtr1->ZVX2)
		return 0;

	if(zvPtr1->ZVY1 >= zvPtr2->ZVY2)
		return 0;

	if(zvPtr2->ZVY1 >= zvPtr1->ZVY2)
		return 0;

	if(zvPtr1->ZVZ1 >= zvPtr2->ZVZ2)
		return 0;

	if(zvPtr2->ZVZ1 >= zvPtr1->ZVZ2)
		return 0;

	return 1;
}

void AdjustZV(ZVStruct* zvPtr, int startRoom, int destRoom)
{
	unsigned int Xdif = 10*(roomDataTable[destRoom].worldX - roomDataTable[startRoom].worldX);
	unsigned int Ydif = 10*(roomDataTable[destRoom].worldY - roomDataTable[startRoom].worldY);
	unsigned int Zdif = 10*(roomDataTable[destRoom].worldZ - roomDataTable[startRoom].worldZ);

	zvPtr->ZVX1 -= Xdif;
	zvPtr->ZVX2 -= Xdif;
	zvPtr->ZVY1 += Ydif;
	zvPtr->ZVY2 += Ydif;
	zvPtr->ZVZ1 += Zdif;
	zvPtr->ZVZ2 += Zdif;
}

int CheckObjectCol(int actorIdx, ZVStruct* zvPtr)
{
	int currentCollisionSlot = 0;
    
	int actorRoom = ListObjets[actorIdx].room;

	for(int i=0;i<3;i++)
	{
		currentProcessedActorPtr->COL[i] = -1;
	}

	for(int i=0;i<NUM_MAX_OBJECT;i++)
	{
        tObject* currentActor = &ListObjets.at(i);

        if (currentActor->indexInWorld == -1)
            continue;
        if (i == actorIdx)
            continue;

        ZVStruct* currentActorZv = &currentActor->zv;

        if (currentActor->room != actorRoom)
        {
            ZVStruct localZv;

            CopyZV(zvPtr, &localZv);

            AdjustZV(&localZv, actorRoom, currentActor->room);

            if (CubeIntersect(&localZv, currentActorZv))
            {
                currentProcessedActorPtr->COL[currentCollisionSlot++] = i;

                if (currentCollisionSlot == 3)
                    return(3);
            }
        }
        else
        {
            if (CubeIntersect(zvPtr, currentActorZv))
            {
                currentProcessedActorPtr->COL[currentCollisionSlot++] = i;

                if (currentCollisionSlot == 3)
                    return(3);
            }
        }
	}

	return(currentCollisionSlot);
}

void take(int objIdx)
{
	tWorldObject* objPtr = &ListWorldObjets[objIdx];

	if(numObjInInventoryTable[currentInventory] == 0)
	{
		inventoryTable[currentInventory][0] = objIdx;
	}
	else
	{
		int i;

		for(i=numObjInInventoryTable[currentInventory];i>0;i--)
		{
			inventoryTable[currentInventory][i+1] = inventoryTable[currentInventory][i];
		}

		inventoryTable[currentInventory][1] = objIdx;
	}

	numObjInInventoryTable[currentInventory]++;

	action = 0x800;

	executeFoundLife(objIdx);

	if(objPtr->objIndex != -1)
	{
		DeleteObjet(objPtr->objIndex);
	}

	objPtr->foundFlag &= 0xBFFF;
	objPtr->foundFlag |= 0x8000;

	objPtr->room = -1;
	objPtr->stage = -1;
}

void Glisser(int flag)
{
	switch(flag)
	{
	case 1:
	case 2:
		{
			hardColStepZ = 0;
			break;
		}
	case 4:
	case 8:
		{
			hardColStepX = 0;
			break;
		}
	default:
		{
			break;
		}
	}
}

void GereCollision(ZVStruct* oldZv, ZVStruct* animatedZv, ZVStruct* fixZv)
{
	s32 oldpos = 0;
	s32 oldtype;
	s32 halfX;
	s32 halfZ;
	s32 pos;
	s32 type;

	if(oldZv->ZVX2 > fixZv->ZVX1)
	{
		if(fixZv->ZVX2 <= oldZv->ZVX1)
		{
			oldpos = 8; // right
		}
        else {
            oldpos = 0; // center
        }
	}
	else
	{
		oldpos = 4; // left
	}

	if(oldZv->ZVZ2 > fixZv->ZVZ1)
	{
		if(oldZv->ZVZ1 >= fixZv->ZVZ2)
		{
			oldpos |= 2;
		}
        else {
            oldpos |= 0; // center
        }
	}
	else
	{
		oldpos |= 1;
	}

	if( (oldpos == 5) || (oldpos == 9) || (oldpos == 6) || (oldpos == 10) )
	{
		oldtype = 2; // corner
	}
	else
	{
		if(oldpos == 0)
		{
			oldtype = 0;

			hardColStepZ = 0;
			hardColStepX = 0;

			return;
		}
		else
		{
			oldtype = 1; // corner
		}
	}

	halfX = (animatedZv->ZVX1 + animatedZv->ZVX2) / 2;
	halfZ = (animatedZv->ZVZ1 + animatedZv->ZVZ2) / 2;

	if(fixZv->ZVX1 > halfX)
	{
		pos = 4; // left
	}
	else
	{
		if(fixZv->ZVX2 < halfX)
		{
			pos = 0; // center
		}
		else
		{
			pos = 8; // right
		}
	}

	if(fixZv->ZVZ1 > halfZ)
	{
		pos |= 1; // up
	}
	else
	{
		if(fixZv->ZVZ2 < halfZ)
		{
			pos |= 0; // center
		}
		else
		{
			pos |= 2; // bellow
		}
	}

	if( (pos == 5) || (pos == 9) || (pos == 6) || (pos == 10) )
	{
		type = 2; // corner
	}
	else
	{
		if(pos == 0)
		{
			type = 0; // center
		}
		else
		{
			type = 1; // border
		}
	}

	if(oldtype == 1) // border
	{
		Glisser(oldpos);
	}
    else
    {
        if ((type == 1) && (pos & oldpos))
        {
            Glisser(pos);
        }
        else {
            if ((pos == oldpos) || (pos+oldpos == 15))
            {
                int Xmod = abs(animatedZv->ZVX1 - oldZv->ZVX1); // recheck
                int Zmod = abs(animatedZv->ZVZ1 - oldZv->ZVZ1);

                if (Xmod > Zmod)
                {
                    hardColStepZ = 0;
                }
                else
                {
                    hardColStepX = 0;
                }
            }
            else
            {
                if ((type == 0) || ((type == 1) && ((pos & oldpos) == 0)))
                {
                    hardColStepZ = 0;
                    hardColStepX = 0;
                }
                else
                {
                    Glisser(oldpos & pos);
                }
            }
        }
    }
}

int AsmCheckListCol(ZVStruct* zvPtr, roomDataStruct* pRoomData)
{
	u16 i;
	int hardColVar = 0;
	hardColStruct* pCurrentEntry = pRoomData->hardColTable.data();

#ifdef FITD_DEBUGGER
	if(debuggerVar_noHardClip)
		return 0;
#endif

	for(i=0;i<pRoomData->numHardCol;i++)
	{
		if(((pCurrentEntry->zv.ZVX1) < (zvPtr->ZVX2)) && ((zvPtr->ZVX1) < (pCurrentEntry->zv.ZVX2)))
		{
			if(((pCurrentEntry->zv.ZVY1) < (zvPtr->ZVY2)) && ((zvPtr->ZVY1) < (pCurrentEntry->zv.ZVY2)))
			{
				if(((pCurrentEntry->zv.ZVZ1) < (zvPtr->ZVZ2)) && ((zvPtr->ZVZ1) < (pCurrentEntry->zv.ZVZ2)))
				{
					ASSERT(hardColVar < 10);
					hardColTable[hardColVar++] = pCurrentEntry;
				}
			}
		}

		pCurrentEntry++;
	}

	return hardColVar;
}

void menuWaitVSync()
{
}

int testCrossProduct(int x1, int z1, int x2, int z2, int x3, int z3, int x4, int z4)
{
	int returnFlag = 0;

	int xAB = x1 - x2;
	int yCD = z3 - z4;
	int xCD = x3 - x4;
	int yAB = z1 - z2;

	int xAC = x1 - x3;
	int yAC = z1 - z3;

	int DotProduct = (xAB * yCD) - (xCD * yAC);

	if(DotProduct)
	{
		int Dda = xAC*yCD - xCD*yAC;
		int Dmu = -xAB*yAC + xAC*yAB;

		if(DotProduct<0)
		{
			DotProduct = -DotProduct;
			Dda = -Dda;
			Dmu = -Dmu;
		}

		if(Dda >= 0 && Dmu >= 0 && DotProduct >= Dda && DotProduct >= Dmu)
			returnFlag = 1;

	}

	return(returnFlag);
}

int isInPoly(int x1, int x2, int z1, int z2, cameraViewedRoomStruct* pCameraZoneDef)
{
	int xMid = (x1+x2)/2;
	int zMid = (z1+z2)/2;

	int i;

	for(i=0;i<pCameraZoneDef->coverZones.size();i++)
	{
		int j;
		int flag = 0;

		for(j=0;j<pCameraZoneDef->coverZones[i].numPoints;j++)
		{
			int zoneX1;
			int zoneZ1;
			int zoneX2;
			int zoneZ2;

			zoneX1= pCameraZoneDef->coverZones[i].pointTable[j].x;
			zoneZ1= pCameraZoneDef->coverZones[i].pointTable[j].y;
			zoneX2= pCameraZoneDef->coverZones[i].pointTable[j+1].x;
			zoneZ2= pCameraZoneDef->coverZones[i].pointTable[j+1].y;

			if(testCrossProduct(xMid,zMid,xMid-10000,zMid,zoneX1,zoneZ1,zoneX2,zoneZ2))
			{
				flag |= 1;
			}

			if(testCrossProduct(xMid,zMid,xMid+10000,zMid,zoneX1,zoneZ1,zoneX2,zoneZ2))
			{
				flag |= 2;
			}
		}

		if(flag == 3)
		{
			return(1);
		}
	}

	return(0);
}

int findBestCamera(void)
{
	int foundAngle = 32000;
	int foundCamera = -1;

	tObject* actorPtr = &ListObjets[currentCameraTargetActor];

	int x1 = actorPtr->zv.ZVX1/10;
	int x2 = actorPtr->zv.ZVX2/10;
	int z1 = actorPtr->zv.ZVZ1/10;
	int z2 = actorPtr->zv.ZVZ2/10;

	int i;

	for(i=0;i<numCameraInRoom;i++)
	{
		ASSERT(i<NUM_MAX_CAMERA_IN_ROOM);
        if(currentCameraZoneList[i])
		if(isInPoly(x1,x2,z1,z2,currentCameraZoneList[i])) // if in camera zone ?
		{
			// we try to select the best camera that looks behind the player
			int newAngle = actorPtr->beta + (((cameraDataTable[i]->beta)+0x200)&0x3FF);

			if(newAngle <0 )
			{
				newAngle = -newAngle;
			}

			if(newAngle < foundAngle)
			{
				foundAngle = newAngle;
				foundCamera = i;
			}
		}
	}

	return(foundCamera);
}

void GereSwitchCamera(void)
{
	int localCurrentCam = NumCamera;
	int newCamera;

	if(NumCamera!=-1)
	{
        if (currentCameraTargetActor == -1)
        {
            // TODO: Happens at the start of AITD3, likely a bug
            return;
        }

		tObject* actorPtr;
		int zvx1;
		int zvx2;
		int zvz1;
		int zvz2;

		actorPtr = &ListObjets[currentCameraTargetActor];

		zvx1 = actorPtr->zv.ZVX1/10;
		zvx2 = actorPtr->zv.ZVX2/10;

		zvz1 = actorPtr->zv.ZVZ1/10;
		zvz2 = actorPtr->zv.ZVZ2/10;

		if(isInPoly(zvx1,zvx2,zvz1,zvz2,currentCameraZoneList[NumCamera])) // is still in current camera zone ?
		{
			return;
		}
	}

#ifdef FITD_DEBUGGER
	//printf("Exited current camera cover zone...\n");
#endif

	newCamera = findBestCamera(); // find new camera

	if(newCamera!=-1)
	{
		localCurrentCam = newCamera;
	}

	if(NumCamera != localCurrentCam)
	{
		NewNumCamera = localCurrentCam;
		FlagInitView = 1;
	}

#ifdef FITD_DEBUGGER
	/* if(newCamera == -1)
	{
	printf("No new camera found...\n");
	}*/
#endif
}

bool isPointInZV(int x, int y, int z, ZVStruct* pZV)
{
	if(pZV->ZVX1 <= x && pZV->ZVX2 >= x)
	{
		if(pZV->ZVY1 <= y && pZV->ZVY2 >= y)
		{
			if(pZV->ZVZ1 <= z && pZV->ZVZ2 >= z)
			{
				return(true);
			}
		}
	}

	return false;
}

sceZoneStruct* processActor2Sub(int x, int y, int z, roomDataStruct* pRoomData)
{
	u32 i;
	sceZoneStruct* pCurrentZone;  

	pCurrentZone = pRoomData->sceZoneTable.data();

	for(i=0;i<pRoomData->numSceZone;i++)
	{
		if(pCurrentZone->zv.ZVX1 <= x && pCurrentZone->zv.ZVX2 >= x)
		{
			if(pCurrentZone->zv.ZVY1 <= y && pCurrentZone->zv.ZVY2 >= y)
			{
				if(pCurrentZone->zv.ZVZ1 <= z && pCurrentZone->zv.ZVZ2 >= z)
				{
					return(pCurrentZone);
				}
			}
		}

		pCurrentZone++;
	}

	return(NULL);

}

void GereDec()
{
	bool onceMore = false;
	bool flagFloorChange = false;
	int zoneIdx = 0;

	do
	{
		onceMore = false;
		roomDataStruct* pRoomData = &roomDataTable[currentProcessedActorPtr->room];
		for(u32 i=0;i<pRoomData->numSceZone;i++)
		{
			sceZoneStruct* pCurrentZone = &pRoomData->sceZoneTable[i];

			if(isPointInZV(	currentProcessedActorPtr->roomX + currentProcessedActorPtr->stepX,
				currentProcessedActorPtr->roomY + currentProcessedActorPtr->stepY,
				currentProcessedActorPtr->roomZ + currentProcessedActorPtr->stepZ,
				&pCurrentZone->zv))
			{
				switch(pCurrentZone->type)
				{
				case 0:
					{
						int oldRoom = currentProcessedActorPtr->room;

						currentProcessedActorPtr->room = (short)pCurrentZone->parameter;

                        int x = (roomDataTable[currentProcessedActorPtr->room].worldX - roomDataTable[oldRoom].worldX) * 10;
                        int y = (roomDataTable[currentProcessedActorPtr->room].worldY - roomDataTable[oldRoom].worldY) * 10;
                        int z = (roomDataTable[currentProcessedActorPtr->room].worldZ - roomDataTable[oldRoom].worldZ) * 10;

						currentProcessedActorPtr->roomX -= x;
						currentProcessedActorPtr->roomY += y;
						currentProcessedActorPtr->roomZ += z;

						currentProcessedActorPtr->zv.ZVX1 -= x;
						currentProcessedActorPtr->zv.ZVX2 -= x;

						currentProcessedActorPtr->zv.ZVY1 += y;
						currentProcessedActorPtr->zv.ZVY2 += y;

						currentProcessedActorPtr->zv.ZVZ1 += z;
						currentProcessedActorPtr->zv.ZVZ2 += z;

						onceMore = true;
						if(currentProcessedActorIdx == currentCameraTargetActor)
						{
							FlagChangeSalle = 1;
							NewNumSalle = (short)pCurrentZone->parameter;
                            if (g_gameId > AITD1)
                            {
                                ChangeSalle(NewNumSalle);

                                // Hack: this wasn't in the original game, but is required here, or else we would use the current camera index in the new room and potentially go out of bound
                                InitView();
                            }
						}
						else
						{
							FlagGenereAffList = 1;
						}

						startChrono(&currentProcessedActorPtr->ROOM_CHRONO);


						break;
					}
				case 8:
					{
						assert(g_gameId != AITD1);
						if(g_gameId != AITD1)
						{
							currentProcessedActorPtr->hardMat = (short)pCurrentZone->parameter;
						}
						break;
					}
				case 9: // Scenar
					{
						if((g_gameId == AITD1) || !flagFloorChange)
						{
							currentProcessedActorPtr->HARD_DEC = (short)pCurrentZone->parameter;
						}
						break;
					}
				case 10: // stage
					{
                        int life = ListWorldObjets[currentProcessedActorPtr->indexInWorld].floorLife;

						if(life==-1)
							return;

						currentProcessedActorPtr->life = life;

						currentProcessedActorPtr->HARD_DEC = (short)pCurrentZone->parameter;
						flagFloorChange = true;
						break;
					}
				}

				if(g_gameId == AITD1) // AITD1 stops at the first zone
					return;
			}
			if(onceMore)
				break;
		}
	}while(onceMore);
}

int checkLineProjectionWithActors( int actorIdx, int X, int Y, int Z, int beta, int room, int param )
{
	ZVStruct localZv;
	int foundFlag = -2;
	int tempX;
	int tempZ;

	localZv.ZVX1 = X - param;
	localZv.ZVX2 = X + param;
	localZv.ZVY1 = Y - param;
	localZv.ZVY2 = Y + param;
	localZv.ZVZ1 = Z - param;
	localZv.ZVZ2 = Z + param;

	walkStep(param * 2, 0, beta);

	while(foundFlag == -2)
	{
		localZv.ZVX1 += animMoveX;
		localZv.ZVX2 += animMoveX;

		localZv.ZVZ1 += animMoveZ;
		localZv.ZVZ2 += animMoveZ;

		tempX = X;
		tempZ = Z;

		X += animMoveX;
		Z += animMoveZ;

		if(X > 20000 || X < -20000 || Z > 20000 || Z < -20000)
		{
			foundFlag = -1;
			break;
		}

		if(AsmCheckListCol(&localZv, &roomDataTable[room]) > 0)
		{
			foundFlag = -1;
		}
		else
		{
			for(int i=0;i<ListObjets.size();i++)
			{
                tObject* currentActorPtr = &ListObjets[i];
				if(currentActorPtr->indexInWorld != -1 && i != actorIdx && !(currentActorPtr->objectType & AF_SPECIAL))
				{
					ZVStruct* zvPtr = &currentActorPtr->zv;

					if(room != currentActorPtr->room)
					{
						ZVStruct localZv2;

						CopyZV(&localZv, &localZv2);
						AdjustZV(&localZv2, room, currentActorPtr->room);

						if(!CubeIntersect(&localZv2,zvPtr))
						{
							currentActorPtr++;
							continue;
						}
					}
					else
					{
						if(!CubeIntersect(&localZv,zvPtr))
						{
							currentActorPtr++;
							continue;
						}
					}

					foundFlag = i;
					break;
				}
			}
		}
	}

	animMoveX = tempX;
	animMoveY = Y;
	animMoveZ = tempZ;

	return(foundFlag);
}

void PutAtObjet(int objIdx, int objIdxToPutAt)
{
	tWorldObject* objPtr = &ListWorldObjets[objIdx];
	tWorldObject* objPtrToPutAt = &ListWorldObjets[objIdxToPutAt];

	if(objPtrToPutAt->objIndex != -1)
	{
		tObject* actorToPutAtPtr = &ListObjets[objPtrToPutAt->objIndex];

		DeleteInventoryObjet(objIdx);

		if(objPtr->objIndex == -1)
		{
			objPtr->x = actorToPutAtPtr->roomX;
			objPtr->y = actorToPutAtPtr->roomY;
			objPtr->z = actorToPutAtPtr->roomZ;
			objPtr->room = actorToPutAtPtr->room;
			objPtr->stage = actorToPutAtPtr->stage;
			objPtr->alpha = actorToPutAtPtr->alpha;
			objPtr->beta = actorToPutAtPtr->beta;
			objPtr->gamma = actorToPutAtPtr->gamma;

			objPtr->foundFlag |= 0x4000;
			objPtr->flags |= 0x80;

			//      FlagGenereActiveList = 1;
			//      FlagRefreshAux2 = 1;
		}
		else
		{
			currentProcessedActorPtr->roomX = actorToPutAtPtr->roomX;
			currentProcessedActorPtr->roomY = actorToPutAtPtr->roomY;
			currentProcessedActorPtr->roomZ = actorToPutAtPtr->roomZ;
			currentProcessedActorPtr->room = actorToPutAtPtr->room;
			currentProcessedActorPtr->stage = actorToPutAtPtr->stage;
			currentProcessedActorPtr->alpha = actorToPutAtPtr->alpha;
			currentProcessedActorPtr->beta = actorToPutAtPtr->beta;
			currentProcessedActorPtr->gamma = actorToPutAtPtr->gamma;

			ListWorldObjets[currentProcessedActorPtr->indexInWorld].foundFlag |= 0x4000;
			ListWorldObjets[currentProcessedActorPtr->indexInWorld].flags |= 0x80;

			//      FlagGenereActiveList = 1;
			//      FlagRefreshAux2 = 1;
		}

	}
	else
	{
		DeleteInventoryObjet(objIdx);

		if(objPtr->objIndex == -1)
		{
			objPtr->x = objPtrToPutAt->x;
			objPtr->y = objPtrToPutAt->y;
			objPtr->z = objPtrToPutAt->z;
			objPtr->room = objPtrToPutAt->room;
			objPtr->stage = objPtrToPutAt->stage;
			objPtr->alpha = objPtrToPutAt->alpha;
			objPtr->beta = objPtrToPutAt->beta;
			objPtr->gamma = objPtrToPutAt->gamma;

			objPtr->foundFlag |= 0x4000;
			objPtr->flags |= 0x80;

			//      FlagGenereActiveList = 1;
			//      FlagRefreshAux2 = 1;
		}
		else
		{
			currentProcessedActorPtr->roomX = objPtrToPutAt->x;
			currentProcessedActorPtr->roomY = objPtrToPutAt->y;
			currentProcessedActorPtr->roomZ = objPtrToPutAt->z;
			currentProcessedActorPtr->room = objPtrToPutAt->room;
			currentProcessedActorPtr->stage = objPtrToPutAt->stage;
			currentProcessedActorPtr->alpha = objPtrToPutAt->alpha;
			currentProcessedActorPtr->beta = objPtrToPutAt->beta;
			currentProcessedActorPtr->gamma = objPtrToPutAt->gamma;

			ListWorldObjets[currentProcessedActorPtr->indexInWorld].foundFlag |= 0x4000;
			ListWorldObjets[currentProcessedActorPtr->indexInWorld].flags |= 0x80;

			//      FlagGenereActiveList = 1;
			//      FlagRefreshAux2 = 1;
		}
	}
}

void throwStoppedAt(int x, int z)
{
	int x2;
	int y2;
	int z2;
	int foundPosition;
	int step;

	ZVStruct zvCopy;
	ZVStruct zvLocal;

	sBody* bodyPtr = HQR_Get(HQ_Bodys,currentProcessedActorPtr->bodyNum);

	GiveZVObjet(bodyPtr,&zvLocal);

	x2 = x;
	y2 = (currentProcessedActorPtr->roomY/2000)*2000;
	z2 = z;

	foundPosition = 0;
	step = 0;

	while(!foundPosition)
	{
		walkStep(0,-step,currentProcessedActorPtr->beta+0x200);
		CopyZV(&zvLocal,&zvCopy);

		x2 = x + animMoveX;
		z2 = z + animMoveZ;

		zvCopy.ZVX1 += x2;
		zvCopy.ZVX2 += x2;

		zvCopy.ZVY1 += y2;
		zvCopy.ZVY2 += y2;

		zvCopy.ZVZ1 += z2;
		zvCopy.ZVZ2 += z2;

		if(!AsmCheckListCol(&zvCopy,&roomDataTable[currentProcessedActorPtr->room]))
		{
			foundPosition = 1;
		}

		if(foundPosition)
		{
			if(y2<-500)
			{
				zvCopy.ZVY1 += 100; // is the object reachable ? (100 is Carnby height. If hard col at Y + 100, carnby can't reach that spot)
				zvCopy.ZVY2 += 100;

				if(!AsmCheckListCol(&zvCopy,&roomDataTable[currentProcessedActorPtr->room]))
				{
					y2 += 2000;
					foundPosition = 0;
				}
				else
				{
					zvCopy.ZVY1 -= 100;
					zvCopy.ZVY2 -= 100;
				}
			}
		}
		else
		{
			step+=100;
		}
	}

	currentProcessedActorPtr->worldX = x2;
	currentProcessedActorPtr->roomX = x2;
	currentProcessedActorPtr->worldY = y2;
	currentProcessedActorPtr->roomY = y2;
	currentProcessedActorPtr->worldZ = z2;
	currentProcessedActorPtr->roomZ = z2;

	currentProcessedActorPtr->stepX = 0;
	currentProcessedActorPtr->stepZ = 0;

	currentProcessedActorPtr->animActionType = 0;
	currentProcessedActorPtr->speed = 0;
	currentProcessedActorPtr->gamma = 0;

	GiveZVObjet(bodyPtr,&currentProcessedActorPtr->zv);

	currentProcessedActorPtr->zv.ZVX1 += x2;
	currentProcessedActorPtr->zv.ZVX2 += x2;
	currentProcessedActorPtr->zv.ZVY1 += y2;
	currentProcessedActorPtr->zv.ZVY2 += y2;
	currentProcessedActorPtr->zv.ZVZ1 += z2;
	currentProcessedActorPtr->zv.ZVZ2 += z2;

	ListWorldObjets[currentProcessedActorPtr->indexInWorld].foundFlag |= 0x4000;
	ListWorldObjets[currentProcessedActorPtr->indexInWorld].foundFlag &= 0xEFFF;

	addActorToBgInscrust(currentProcessedActorIdx);
}

void startGame(int startupFloor, int startupRoom, int allowSystemMenu)
{
	LoadWorld();
	initVars();

	LoadEtage(startupFloor);

	NumCamera = -1;

	ChangeSalle(startupRoom);

	NewNumCamera = 0;
	FlagInitView = 2;

	InitView();

	PlayWorld(allowSystemMenu, 1);

	/*freeScene();

	fadeOut(8,0);*/
}

int parseAllSaves(int arg)
{
	return(0);
	// TODO : make real implementation
}

void detectGame(void)
{
	if(fileExists("LISTBOD2.PAK"))
	{
		g_gameId = AITD1;
        CVars.resize(45);
		currentCVarTable = AITD1KnownCVars;

		printf("Detected Alone in the Dark\n");
#ifndef AITD_UE4
        SDL_SetWindowTitle(gWindowBGFX, "Alone in the Dark");
#endif
		return;
	}
	if(fileExists("PERE.PAK"))
	{
		g_gameId = JACK;
        CVars.resize(70);
		currentCVarTable = AITD2KnownCVars;

		printf("Detected Jack in the Dark\n");
#ifndef AITD_UE4
        SDL_SetWindowTitle(gWindowBGFX, "Jack in the Dark");
#endif
		return;
	}
	if(fileExists("MER.PAK"))
	{
		g_gameId = AITD2;
        CVars.resize(70);
		currentCVarTable = AITD2KnownCVars;

		printf("Detected Alone in the Dark 2\n");
#ifndef AITD_UE4
        SDL_SetWindowTitle(gWindowBGFX, "Alone in the Dark 2");
#endif
		return;
	}
	if(fileExists("AN1.PAK"))
	{
		g_gameId = AITD3;
        CVars.resize(70);
		currentCVarTable = AITD2KnownCVars;

		printf("Detected Alone in the Dark 3\n");
#ifndef AITD_UE4
        SDL_SetWindowTitle(gWindowBGFX, "Alone in the Dark 3");
#endif
		return;
	}
	if(fileExists("PURSUIT.PAK"))
	{
		g_gameId = TIMEGATE;
        CVars.resize(100); // TODO: figure this
		currentCVarTable = AITD2KnownCVars; // TODO: figure this

		printf("Detected Time Gate\n");
#ifndef AITD_UE4
        SDL_SetWindowTitle(gWindowBGFX, "Time Gate");
#endif
		return;
	}

	printf("FATAL: Game detection failed...\n");
	assert(0);
}

extern "C" {
	int FitdMain(int argc, char* argv[]);
	void setCurrentContext(void);
}

int FitdMain(int argc, char* argv[])
{
#ifndef AITD_UE4
    initBgfxGlue(argc, argv);
#endif

	osystem_startOfFrame();

	//  int protectionToBeDone = 1;

	OpenProgram();

	paletteFill(currentGamePalette,0,0,0);

	loadPalette();
	
	switch(g_gameId)
	{
	case AITD1:
		startAITD1();
		break;
	case JACK:
		startJACK();
		break;
	case AITD2:
		startAITD2();
		break;
	case AITD3:
		startAITD3();
		break;
    case TIMEGATE:
        startGame(0, 5, 1);
        break;
	default:
		assert(0);
		break;
	}

	return(0);
}

int drawTextOverlay(void)
{
	int var_14 = 0;
	int var_10 = 183;
	messageStruct* currentMessage;

	BBox3D4 = 199;
	BBox3D1 = 319;
	BBox3D3 = 0;

	currentMessage = messageTable;

	if(lightOff==0)
	{
		int i;

		for(i=0;i<5;i++)
		{
			if(currentMessage->string)
			{
				int width = currentMessage->string->width;
				int X = 160 - width/2;
				int Y = X + width;

				if(X<BBox3D1)
				{
					BBox3D1 = X;
				}

				if(Y>BBox3D3)
				{
					BBox3D3 = Y;
				}

				if((currentMessage->time++)>55)
				{
					currentMessage->string = NULL;
				}
				else
				{
					if(currentMessage->time<26)
					{
						SetFont(PtrFont,16);
					}
					else
					{
						SetFont(PtrFont,16+(currentMessage->time-26)/2);
					}

					PrintFont(X,var_10+1,logicalScreen,currentMessage->string->textPtr);
				}

				var_10 -= 16;
				var_14 = 1;

			}

			currentMessage++;
		}
	}
	else
	{
	}

	BBox3D2 = var_10;
	return(var_14);
}

void makeMessage(int messageIdx)
{
	textEntryStruct* messagePtr;

	messagePtr = getTextFromIdx(messageIdx);

	if(messagePtr)
	{
		int i;

		for(i=0;i<5;i++)
		{
			if(messageTable[i].string == messagePtr)
			{
				messageTable[i].time = 0;
				return;
			}
		}

		for(i=0;i<5;i++)
		{
			if(messageTable[i].string == NULL)
			{
				messageTable[i].string = messagePtr;
				messageTable[i].time = 0;
				return;
			}
		}
	}
}

void hit(int animNumber,int arg_2,int arg_4,int arg_6,int hitForce,int arg_A)
{
	if(InitAnim(animNumber, 0, arg_A))
	{
		currentProcessedActorPtr->animActionANIM = animNumber;
		currentProcessedActorPtr->animActionFRAME = arg_2;
		currentProcessedActorPtr->animActionType = 1;
		currentProcessedActorPtr->animActionParam = arg_6;
		currentProcessedActorPtr->hotPointID = arg_4;
		currentProcessedActorPtr->hitForce = hitForce;
	}
}

void SetClip(int left, int top, int right, int bottom)
{
	clipLeft = left;
	clipTop = top;
	clipRight = right;
	clipBottom = bottom;
}

extern "C" {
	void Sound_Quit(void);
}

void cleanupAndExit(void)
{
	Sound_Quit();

	HQR_Free(listMus);
	HQR_Free(listSamp);
	HQR_Free(HQ_Memory);
	HQR_Free(listLife);
	HQR_Free(listTrack);
	HQR_Free(HQ_Bodys);
	HQR_Free(HQ_Anims);

	/* free(tabTextes);
	free(aux);
	free(aux2);
	free(bufferAnim);

	free(screen); */

	destroyMusicDriver();

	exit(0);
}
