#include <stdio.h>
#include <ui_elements.h>
#include <screen_res.h>
#include <sorting_algorithms.h>

typedef enum WindowStateEnum
{
    MAIN_MENU,
    ALGO_SELECTION_MENU,
    ALGO_VIS_MENU,
}WindowState;

typedef enum SortingAlgoEnum
{
    BUBBLE_SORT,
    MERGE_SORT,
    QUICK_SORT,
}SortingAlgo;

SortAlgoVisGraphInfo* sortVisGraph;

void mainMenu(bool* exitWindow, WindowState* nextState)
{
    const char* mainMenuTitle = "Algorithm Visualizer";
    ButtonInfo startButton = InitButton(SCREEN_CENTER_WIDTH, SCREEN_CENTER_HEIGHT + 50, "Start");
    ButtonInfo exitButton =  InitButton(SCREEN_CENTER_WIDTH, SCREEN_CENTER_HEIGHT + 200, "Exit");
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 currMousePos = GetMousePosition();
        if(CheckCollisionPointRec(currMousePos, startButton.rectangle))
        {
            *nextState = ALGO_SELECTION_MENU;
        }else if (CheckCollisionPointRec(currMousePos, exitButton.rectangle))
        {
            *exitWindow = true;
        }
    }

    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText(mainMenuTitle, SCREEN_CENTER_WIDTH - (MeasureText(mainMenuTitle, 100) / 2) , SCREEN_CENTER_HEIGHT - 200, 100, BLACK);
        DrawButton(&startButton, GREEN);
        DrawButton(&exitButton, RED);
    EndDrawing();
}

void algoSelectionMenu(bool* exitWindow, WindowState* nextState)
{
    ButtonInfo bubbleSortButton =  InitButton(250, 100, "Bubble Sort");
    ButtonInfo mergeSortButton = InitButton(250, 250, "Merge Sort");
    ButtonInfo quickSortButton = InitButton(250, 400, "Quick Sort");
    ButtonInfo backButton =  InitButton(SCREEN_CENTER_WIDTH, SCREEN_CENTER_HEIGHT + 250, "Back To Main Menu");

    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 currMousePos = GetMousePosition();
        if(CheckCollisionPointRec(currMousePos, backButton.rectangle))
        {
            *nextState = MAIN_MENU;
        }else if(CheckCollisionPointRec(currMousePos,mergeSortButton.rectangle))
        {
            *nextState = ALGO_VIS_MENU;
        }
    }

    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawButton(&bubbleSortButton, GREEN);
        DrawButton(&mergeSortButton, PURPLE);
        DrawButton(&quickSortButton, BROWN);
        DrawButton(&backButton, RED);
    EndDrawing();
}

const char* currentAlgoVisLabel = "n=100";
void algoVisualizationMenu(bool* exitWindow, WindowState* nextState)
{
    ButtonInfo backButton =  InitButton(SCREEN_CENTER_WIDTH, SCREEN_CENTER_HEIGHT + 250, "Back");
    ButtonInfo solveButton =  InitButton(SCREEN_CENTER_WIDTH - 250, SCREEN_CENTER_HEIGHT + 250, "Solve");
    ButtonInfo randomizeButton =  InitButton(SCREEN_CENTER_WIDTH - 500, SCREEN_CENTER_HEIGHT + 250, "RNG");
    ButtonInfo decNumberValuesButton =  InitButton(SCREEN_CENTER_WIDTH + 250, SCREEN_CENTER_HEIGHT + 250, "<");
    ButtonInfo sortValNumLabelButton =  InitButton(SCREEN_CENTER_WIDTH + 400, SCREEN_CENTER_HEIGHT + 250, currentAlgoVisLabel);
    ButtonInfo incNumberValuesButton =  InitButton(SCREEN_CENTER_WIDTH + 550, SCREEN_CENTER_HEIGHT + 250, ">");

    if (sortVisGraph == NULL)
    {
        sortVisGraph = InitSortAlgoVisGraph(100);
    }

    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 currMousePos = GetMousePosition();
        if(CheckCollisionPointRec(currMousePos, backButton.rectangle))
        {
            *nextState = ALGO_SELECTION_MENU;
        }else if(CheckCollisionPointRec(currMousePos, solveButton.rectangle))
        {
            selectionSort(sortVisGraph);
        }else if(CheckCollisionPointRec(currMousePos, randomizeButton.rectangle))
        {
            RandomizeSortAlgoVisGraph(sortVisGraph);
        }else if(CheckCollisionPointRec(currMousePos, decNumberValuesButton.rectangle))
        {
            if(sortVisGraph->numSortVals > 100)
            {
                ResizeSortAlgoVisGraph(sortVisGraph, sortVisGraph->numSortVals - 100);
                currentAlgoVisLabel = TextFormat("n=%d",sortVisGraph->numSortVals);
            }else if(sortVisGraph->numSortVals > 10)
            {
                ResizeSortAlgoVisGraph(sortVisGraph, sortVisGraph->numSortVals - 10);
                currentAlgoVisLabel = TextFormat("n=%d",sortVisGraph->numSortVals);
            }
            
        }else if(CheckCollisionPointRec(currMousePos, incNumberValuesButton.rectangle))
        {
            if(sortVisGraph->numSortVals >= 100)
            {
                TraceLog(LOG_INFO, "CurrNumSortVals: %d",sortVisGraph->numSortVals);
                ResizeSortAlgoVisGraph(sortVisGraph, sortVisGraph->numSortVals + 100);
                currentAlgoVisLabel = TextFormat("n=%d",sortVisGraph->numSortVals);
            }else if(sortVisGraph->numSortVals < 100)
            {
                TraceLog(LOG_INFO, "CurrNumSortVals: %d",sortVisGraph->numSortVals);
                ResizeSortAlgoVisGraph(sortVisGraph, sortVisGraph->numSortVals + 10);
                currentAlgoVisLabel = TextFormat("n=%d",sortVisGraph->numSortVals);
            }
        }
    }
    BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawButton(&backButton, RED);
        DrawButton(&solveButton, GREEN);
        DrawButton(&randomizeButton, PURPLE);
        DrawButton(&decNumberValuesButton, BLUE);
        DrawButton(&sortValNumLabelButton, BLUE);
        DrawButton(&incNumberValuesButton, BLUE);
        DrawSortAlgoVisGraph(sortVisGraph);
    EndDrawing();
}

int main(void)
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Algorithm Visualizer");
    SetWindowTitle("Algorithm Visualizer");
    SetTargetFPS(60);

    bool exitButtonClicked = false;
    WindowState current_state = MAIN_MENU;
    while (!WindowShouldClose() && !exitButtonClicked)
    {
        switch(current_state)
        {
            case MAIN_MENU:
                mainMenu(&exitButtonClicked, &current_state);
                break;
            case ALGO_SELECTION_MENU:
                algoSelectionMenu(&exitButtonClicked, &current_state);
                break;
            case ALGO_VIS_MENU:
                algoVisualizationMenu(&exitButtonClicked, &current_state);
                break;
        }
    }

    FreeSortAlgoVisGraph(sortVisGraph);
    CloseWindow();
    return 0;
}