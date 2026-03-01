#include <ui_elements.h>
#include <screen_res.h>
#include <stddef.h>
#include <raylib.h>
#include <stdlib.h>
#include <string.h>

void DrawButton(ButtonInfo* button, Color color)
{
    if(button == NULL)
    {
        return;
    }

    DrawRectangleLinesEx(button->rectangle, 12.0f, color); 
    if(button->label != NULL)
    {
        DrawText(button->label, button->rectangle.x + (STD_UI_BUTTON_LABEL_FONT_SIZE / 2), 
                                button->rectangle.y + (button->labelHeight * (STD_UI_BUTTON_LABEL_FONT_SIZE / 5)) / 4, STD_UI_BUTTON_LABEL_FONT_SIZE, BLACK);
    }
}

void SetNewTextButton(ButtonInfo* button, const char* newText)
{
    if(newText == NULL || button == NULL)
    {
        return;
    }
    
    if(strlen(newText) != 0)
    {
        button->label = newText;
        TraceLog(LOG_INFO, "Current label: %s", button->label);
        button->labelHeight = GetFontDefault().baseSize;
        button->labelWidth =  MeasureText(button->label, STD_UI_BUTTON_LABEL_FONT_SIZE);
        button->rectangle.height = button->labelHeight * (STD_UI_BUTTON_LABEL_FONT_SIZE / 5);
        button->rectangle.width = button->labelWidth + STD_UI_BUTTON_LABEL_FONT_SIZE;
        button->rectangle.x = button->initX - (button->rectangle.width / 2);
        button->rectangle.y = button->initY - (button->rectangle.height / 2);
    }else
    {
        button->label = NULL;
        button->rectangle.height = STD_UI_BUTTON_HEIGHT;
        button->rectangle.width = STD_UI_BUTTON_WIDTH;
        button->rectangle.x = button->initX - (button->rectangle.width / 2);
        button->rectangle.y = button->initY - (button->rectangle.height / 2);
    }

}

ButtonInfo InitButton(int x, int y, const char* label)
{
    ButtonInfo button;
    button.initX = x;
    button.initY = y;
    if(label != NULL)
    {
        button.label = label;
        button.labelHeight = GetFontDefault().baseSize;
        button.labelWidth =  MeasureText(button.label, STD_UI_BUTTON_LABEL_FONT_SIZE);
        button.rectangle.height = button.labelHeight * (STD_UI_BUTTON_LABEL_FONT_SIZE / 5);
        button.rectangle.width = button.labelWidth + STD_UI_BUTTON_LABEL_FONT_SIZE;
        button.rectangle.x = x - (button.rectangle.width / 2);
        button.rectangle.y = y - (button.rectangle.height / 2);
    }else
    {
        button.label = NULL;
        button.rectangle.height = STD_UI_BUTTON_HEIGHT;
        button.rectangle.width = STD_UI_BUTTON_WIDTH;
        button.rectangle.x = x - (button.rectangle.width / 2);
        button.rectangle.y = y - (button.rectangle.height / 2);
    }
    return button;
}


void DrawSortAlgoVisGraph(SortAlgoVisGraphInfo* graph)
{   
    if(graph == NULL || graph->sortValRects == NULL || graph->sortVals == NULL)
    {
        return;
    }

    DrawRectangleRec(graph->backgroundRect, RED);

    for(int i = 0; i < graph->numSortVals; i++)
    {
        DrawRectangleRec(graph->sortValRects[i], BLACK);
    }

}

void DrawSortAlgoVisGraphColorDone(SortAlgoVisGraphInfo* graph, Color color, int index)
{
    if(graph == NULL || graph->sortValRects == NULL || graph->sortVals == NULL)
        return;

    DrawRectangleRec(graph->backgroundRect, RED);
    for (int i = 0; i < graph->numSortVals; i++)
    {
        if (i <= index)
        {
            DrawRectangleRec(graph->sortValRects[i], color);
        }
        else
        {
            DrawRectangleRec(graph->sortValRects[i], BLACK);
        }
    }
}

void ResizeSortAlgoVisGraph(SortAlgoVisGraphInfo* graph, int newNumSortVals)
{
    if(graph == NULL || graph->sortValRects == NULL || graph->sortVals == NULL)
    {
        return;
    }
    graph->numSortVals = newNumSortVals;
    graph->sortValRects = (Rectangle*) realloc(graph->sortValRects, graph->numSortVals * sizeof(Rectangle));
    if(graph->sortValRects == NULL)
    {
        FreeSortAlgoVisGraph(graph);
        return;
    }
    graph->sortVals = (int*) realloc(graph->sortVals, graph->numSortVals * sizeof(int));
    if(graph->sortVals == NULL)
    {
        FreeSortAlgoVisGraph(graph);
        return;
    }
    RandomizeSortAlgoVisGraph(graph);
}

void ResetSortAlgoVisGraphRects(SortAlgoVisGraphInfo* graph)
{
    graph->backgroundRect.width = 1200;
    graph->backgroundRect.height = 500;
    graph->backgroundRect.x = SCREEN_CENTER_WIDTH - (graph->backgroundRect.width / 2);
    graph->backgroundRect.y = SCREEN_CENTER_HEIGHT - (graph->backgroundRect.height / 2) - 75;

    float SORT_VALUE_WIDTH = graph->backgroundRect.width / graph->numSortVals;
    float currOffset = 0;
    for(int i = 0; i < graph->numSortVals; i++)
    {
        int currSortVal = graph->sortVals[i];
        Rectangle currRect;
        currRect.width = SORT_VALUE_WIDTH;
        currRect.height = currSortVal * 4;
        currRect.x = graph->backgroundRect.x + currOffset;
        currRect.y = graph->backgroundRect.y + graph->backgroundRect.height - currRect.height;
        graph->sortValRects[i] = currRect;
        currOffset += SORT_VALUE_WIDTH;
    }
}

void RandomizeSortAlgoVisGraph(SortAlgoVisGraphInfo* graph)
{
    if(graph == NULL || graph->sortValRects == NULL || graph->sortVals == NULL)
    {
        return;
    }

    int arrToSort [graph->numSortVals];
    for(int i = 0; i < graph->numSortVals; i++)
    {
        graph->sortVals[i] = GetRandomValue(1, 100);
    }

    ResetSortAlgoVisGraphRects(graph);
}

SortAlgoVisGraphInfo* InitSortAlgoVisGraph(int numSortVals)
{
    SortAlgoVisGraphInfo* ret = (SortAlgoVisGraphInfo*) calloc(1, sizeof(SortAlgoVisGraphInfo));
    if(ret == NULL)
    {
        return NULL;
    }

    ret->numSortVals = numSortVals;
    ret->sortValRects = (Rectangle*) calloc(ret->numSortVals, sizeof(Rectangle));
    if(ret->sortValRects == NULL)
    {
        FreeSortAlgoVisGraph(ret);
        return NULL;
    }

    ret->sortVals = (int*) calloc(ret->numSortVals, sizeof(int));
    if(ret->sortVals == NULL)
    {
        FreeSortAlgoVisGraph(ret);
        return NULL;
    }

    RandomizeSortAlgoVisGraph(ret);

    return ret;
}

void FreeSortAlgoVisGraph(SortAlgoVisGraphInfo* graph)
{
    if(graph == NULL)
    {
        return;
    }

    if(graph->sortValRects != NULL)
    {
        free(graph->sortValRects);
        graph->sortValRects = NULL;
    }

    if(graph->sortVals != NULL);
    {
        free(graph->sortVals);
        graph->sortVals = NULL;
    }

    free(graph);
    graph = NULL;
}