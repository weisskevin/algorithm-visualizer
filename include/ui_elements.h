#ifndef UI_ELEMENTS_H
#define UI_ELEMENTS_H
#include <raylib.h>

#define STD_UI_BUTTON_HEIGHT 100
#define STD_UI_BUTTON_WIDTH 400
#define STD_UI_BUTTON_LABEL_FONT_SIZE 60

typedef struct ButtonInfoStruct
{
    Rectangle rectangle;
    char const* label;
    int labelWidth;
    int labelHeight;
    int initX;
    int initY;
}ButtonInfo;

typedef struct SortAlgoVisGraphInfoStruct
{
    Rectangle backgroundRect;
    Rectangle* sortValRects;
    int* sortVals;
    int numSortVals;
}SortAlgoVisGraphInfo;

SortAlgoVisGraphInfo* InitSortAlgoVisGraph(int numSortVals);
void FreeSortAlgoVisGraph(SortAlgoVisGraphInfo* graph);
void DrawSortAlgoVisGraph(SortAlgoVisGraphInfo* graph);
void DrawSortAlgoVisGraphColorDone(SortAlgoVisGraphInfo* graph, Color color, int index);

void RandomizeSortAlgoVisGraph(SortAlgoVisGraphInfo* graph);
void ResetSortAlgoVisGraphRects(SortAlgoVisGraphInfo* graph);
void ResizeSortAlgoVisGraph(SortAlgoVisGraphInfo* graph, int newNumSortVals);
ButtonInfo InitButton(int x, int y, const char* label);
void SetNewTextButton(ButtonInfo* button, const char* newText);
void DrawButton(ButtonInfo* button, Color color);
#endif