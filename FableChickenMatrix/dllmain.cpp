#include "core.h"
#include "vector"

#include "fable/CThing.h"
#include "fable/CGameDefinitionManager.h"

#include "input/bad_apple_data.h" // your input video header file from 

struct ChickenDisplay {
    int m_dWidth = 48;
    int m_dHeight = 36;
    std::vector<CThing*> m_vPixels;
    bool m_bInitialized = false;
    bool m_bPaused = false;
    int m_dFramesDelay = 30;
    CVector m_vDisplayPos = { 2291, 4024.5f, 99.785 }; // Arena inside
    float m_fStep = 0.6;
} g_Display;

void UpdateChickensFrame(std::vector<uint8_t> frameData)
{
    for (int y = 0; y < g_Display.m_dHeight; y++)
    {
        for (int x = 0; x < g_Display.m_dWidth; x++)
        {
            int chickenIndex = y * g_Display.m_dWidth + x;

            // reflect along X
            int flippedX = (g_Display.m_dWidth - 1) - x;
            int dataIndex = y * g_Display.m_dWidth + flippedX;

            if (chickenIndex >= g_Display.m_vPixels.size()) continue;

            CThing* t = g_Display.m_vPixels[chickenIndex];

            if (!t) continue;

            CTCGraphicAppearance* ga = (CTCGraphicAppearance*)t->GetTC(TCI_GRAPHIC_APPEARANCE_NEW);

            CRGBAFloat targetColor = (frameData[dataIndex] == 0) ? CRGBAFloat{ 0, 0, 0, 0 } : CRGBAFloat{ 1, 1, 1, 1 }; // Black or white

            ga->SetColor(targetColor.GetUINTColor(), ga);
        }
    }
}

void ChickensRoutine() 
{
    int pixels = g_Display.m_dWidth * g_Display.m_dHeight;
    int totalFrames = sizeof(bad_apple_frames) / pixels;
    int currentFrame = 0;

    if (totalFrames > 0) {
        g_Display.m_bPaused = false;
        printf("[CHICKEN DISPLAY] Playing video..\n");
        Sleep(2000);
    }

    while (true)
    {
        if (g_Display.m_bPaused)
            continue;

        std::vector<uint8_t> frameData(bad_apple_frames[currentFrame],
            bad_apple_frames[currentFrame] + pixels);

        UpdateChickensFrame(frameData);

        currentFrame++;
        if (currentFrame >= totalFrames) 
            currentFrame = 0;

        Sleep(g_Display.m_dFramesDelay);
    }
}

void InitDisplay()
{
    g_Display.m_vPixels.clear();
    g_Display.m_vPixels.reserve(g_Display.m_dWidth * g_Display.m_dHeight);

    CGameDefinitionManager* defManager = CGameDefinitionManager::GetDefinitionManager();
    int result[1];
    result[0] = 0;
    defManager->GetOpinionPersonalitDef(422, result);

    for (int y = 0; y < g_Display.m_dHeight; y++)
    {
        for (int x = 0; x < g_Display.m_dWidth; x++)
        {
            CVector currentPos = {
                g_Display.m_vDisplayPos.X + (x * g_Display.m_fStep),
                g_Display.m_vDisplayPos.Y + (y * g_Display.m_fStep),
                g_Display.m_vDisplayPos.Z
            };

            CThing* t = CreateCreature(1476, &currentPos, 0); // White chicken with definition CREATURE_NEW_CHICKEN_03

            if (t)
            {
                t->SetNewBrain(result[0]);

                g_Display.m_vPixels.push_back(t);
            }
        }
    }

    g_Display.m_bInitialized = true;
    printf("[CHICKEN DISPLAY] Display was successfully created at %f %f %f!\n", g_Display.m_vDisplayPos.X, g_Display.m_vDisplayPos.Y, g_Display.m_vDisplayPos.Z);
}

void UninitDisplay()
{
    for (CThing* t : g_Display.m_vPixels) {
        if (t) t->Kill(0);
    }

    g_Display.m_vPixels.clear();
    g_Display.m_bInitialized = false;

    printf("[CHICKEN MATRIX] Chicken display is KILLED!1\n");
}

void CmdHandler() {
    while (true)
    {
        char cmd[256];
        std::cin.getline(cmd, 256);

        if (strcmp(cmd, "/create") == 0)
        {
            if (g_Display.m_bInitialized) {
                printf("[CHICKEN MATRIX] Display already initialized!\nDo you want uninitialize them? y / n\n");

                std::cin.getline(cmd, 256);

                if (strcmp(cmd, "y") == 0) {
                    UninitDisplay();
                }

                continue;
            }

            InitDisplay();
        }
        else if (strcmp(cmd, "/play") == 0) 
        {
            if (!g_Display.m_bInitialized) {
                printf("[CHICKEN MATRIX] First create a display! Command /create\n");
            }
            CreateThread(NULL, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(ChickensRoutine), 0, NULL, 0);
		}
        else if (strcmp(cmd, "/stop") == 0)
        {
            UninitDisplay();
        }
        else if (strcmp(cmd, "/pause") == 0)
        {
            g_Display.m_bPaused = true;

            printf("[CHICKEN MATRIX] You paused the video.\n");
        }
        else if (strcmp(cmd, "/resume") == 0)
        {
            g_Display.m_bPaused = false;

            printf("[CHICKEN MATRIX] Video resumed.");
        }
        else if (strcmp(cmd, "/moving") == 0)
        {
            CCharString brainName((char*)"BRAIN_CHICKEN");
            CGameDefinitionManager* defManager = CGameDefinitionManager::GetDefinitionManager();

            int brainIndex = defManager->GetDefGlobalIndexFromName(&brainName);
            int result[1];
            result[0] = 0;

            defManager->GetOpinionPersonalitDef(brainIndex, result);

            for (CThing* t : g_Display.m_vPixels)
                t->SetNewBrain(result[0]);

            printf("[CHICKEN MATRIX] Chickens can now move!");
        }
        else if (strcmp(cmd, "/help") == 0)
        {
            printf("[CHICKEN MATRIX] All Commands:\n /play - plays the customized video.\n /pause - pause video.\n /resume - resume video\n /moving - restores the ability to move to chickens.\n");
        }
        else
        {
            printf("[CHICKEN MATRIX] Enter /help to see list of commands.\n");
        }
    }
}

BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
                     )
{
    switch (ul_reason_for_call)
    {
    case DLL_PROCESS_ATTACH:

        AllocConsole();
        freopen("CONIN$", "r", stdin);
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);

        CreateThread(NULL, 0, reinterpret_cast<LPTHREAD_START_ROUTINE>(CmdHandler), 0, NULL, 0);
        break;
    case DLL_THREAD_ATTACH:
    case DLL_THREAD_DETACH:
    case DLL_PROCESS_DETACH:
        break;
    }
    return TRUE;
}

