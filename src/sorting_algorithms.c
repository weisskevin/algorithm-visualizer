#include <ui_elements.h>
#include <stddef.h>

void visualizeSortGraphIteration(SortAlgoVisGraphInfo* graph, int index)
{
    ResetSortAlgoVisGraphRects(graph);
    BeginDrawing();
    ClearBackground(GRAY);
    DrawSortAlgoVisGraphColorDone(graph, GREEN, index);
    EndDrawing();
}

void selectionSort(SortAlgoVisGraphInfo* graph)
{
    int smallestIndex;
    for(int i = 0; i < graph->numSortVals; i++)
    {
        smallestIndex = i;
        for(int j = i + 1; j < graph -> numSortVals; j++)
        {
            if(graph->sortVals[j] < graph->sortVals[smallestIndex])
            {
                smallestIndex = j;
            }
        }
        int swap = graph->sortVals[i];
        graph->sortVals[i] = graph->sortVals[smallestIndex];
        graph->sortVals[smallestIndex] = swap;
        visualizeSortGraphIteration(graph, i);
    }
}