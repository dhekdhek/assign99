#include "graph.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

GRAPH* graphCreate(int vertexCount){
    GRAPH* graph;

    if (vertexCount <= 0)
        return NULL;

    graph = (GRAPH*)malloc(sizeof(GRAPH));
    if (graph == NULL)
        return NULL;

    // calloc: dataPtr, pArc = NULL / inDegree, outDegree, inTree = 0 으로 초기화
    graph->vertex = (VERTEX*)calloc(vertexCount, sizeof(VERTEX));
    if (graph->vertex == NULL) {
        free(graph);
        return NULL;
    }

    graph->count    = 0;
    graph->capacity = vertexCount;
    return graph;
}

void graphDestroy(GRAPH* graph){
    int i;

    if (graph == NULL)
        return;

    for (i = 0; i < graph->count; i++) {
        ARC* arc = graph->vertex[i].pArc;

        // 1) 정점 i의 인접 리스트(간선) 해제
        while (arc != NULL) {
            ARC* next = arc->pNextArc;
            free(arc);
            arc = next;
        }
        // 2) 정점 데이터(이름 문자열) 해제
        free(graph->vertex[i].dataPtr);
    }

    // 3) 정점 배열 해제  4) 그래프 해제
    free(graph->vertex);
    free(graph);
}

int graphInsertVertex(GRAPH* graph, void* dataIn){
    int     i;
    VERTEX* v;

    if (graph == NULL || dataIn == NULL)
        return 0;

    // overflow: 배열이 꽉 참
    if (graph->count >= graph->capacity)
        return 0;

    // 중복: 같은 데이터가 이미 들어 있음
    // (dataPtr이 void*라서 내용은 알 수 없으므로 포인터로 비교)
    for (i = 0; i < graph->count; i++)
        if (graph->vertex[i].dataPtr == dataIn)
            return 0;

    v = &graph->vertex[graph->count];
    v->dataPtr   = dataIn;
    v->inDegree  = 0;
    v->outDegree = 0;
    v->inTree    = 0;
    v->pArc      = NULL;

    graph->count++;
    return 1;
}

int graphInsertArc(GRAPH* graph, int from, int to, int weight){
    ARC* newArc;
    ARC* walk;

    if (graph == NULL)
        return 0;
    if (from < 0 || from >= graph->count || to < 0 || to >= graph->count)
        return 0;

    newArc = (ARC*)malloc(sizeof(ARC));
    if (newArc == NULL)
        return 0;

    newArc->destination = to;
    newArc->weight      = weight;
    newArc->pNextArc    = NULL;

    // 인접 리스트의 맨 끝에 붙인다 (파일에 나온 순서 유지)
    if (graph->vertex[from].pArc == NULL) {
        graph->vertex[from].pArc = newArc;
    }
    else {
        walk = graph->vertex[from].pArc;
        while (walk->pNextArc != NULL)
            walk = walk->pNextArc;
        walk->pNextArc = newArc;
    }

    graph->vertex[from].outDegree++;
    graph->vertex[to].inDegree++;
    return 1;
}

GRAPH* graphLoadNet(const char* path);

void graphPrint(GRAPH* graph){
    int i;

    if (graph == NULL)
        return;

    for (i = 0; i < graph->count; i++) {
        VERTEX* v   = &graph->vertex[i];
        ARC*    arc = v->pArc;

        printf("[%d] %s (in=%d, out=%d) ->", i, (char*)v->dataPtr,
               v->inDegree, v->outDegree);

        if (arc == NULL)
            printf(" (none)");

        while (arc != NULL) {
            printf(" %s(%d)", (char*)graph->vertex[arc->destination].dataPtr,
                   arc->weight);
            arc = arc->pNextArc;
        }
        printf("\n");
    }
}
