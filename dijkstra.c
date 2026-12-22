#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "graph.h"

#define INF 1000000000

// 정점 목록을 보여주고 선택 번호를 받는다.
// 반환값: 선택한 정점의 인덱스 (종료는 -1)
static int getStartVertex(GRAPH* graph);

// backtrace를 따라 경로 문자열을 만든다. 예: "A-B-D"
// printShortestPaths에서 호출함
// backtrace: 선행 정점 배열
// target: 도착 정점의 인덱스
// buf: 경로 문자열을 저장할 버퍼
// 반환값: 성공하면 1, 실패하면 0
static int buildPath(GRAPH* graph, int* backtrace, int target, char* buf);

// 시작 정점에서 각 정점까지의 거리와 경로를 출력한다.
// start_index: 시작 정점의 인덱스
// dist: 거리 배열
// backtrace: 선행 정점 배열
void printShortestPaths(GRAPH* graph, int start_index, int* dist, int* backtrace);

// 시작 정점에서 모든 정점까지의 최단 거리를 구한다.
// start_index: 시작 정점의 인덱스
// dist: 거리 배열
// backtrace: 선행 정점 배열
// 반환값: 성공하면 1, 실패하면 0
int dijkstra(GRAPH* graph, int start_index, int* dist, int* backtrace);

///////////////////////////////////////////////////////////////////////////////
// 정점 목록을 보여주고 선택 번호를 받는다. (종료는 -1)
static int getStartVertex(GRAPH* graph)
{
    int i;

    while (1) {
        int choice;
        int ch;

        printf("\n시작 정점을 선택하세요. (0. 종료)\n");
        for (i = 0; i < graph->count; i++) {
            // 정점 번호와 이름을 출력
            // 5개씩 줄바꿈
            printf("%3d. %s%s", i + 1, (char*)graph->vertex[i].dataPtr,
                   (i + 1) % 5 == 0 || i + 1 == graph->count ? "\n" : "\t");
        }
        printf("선택: ");

        if (scanf("%d", &choice) != 1) {
            fprintf(stderr, "번호를 입력하세요.\n");
            while ((ch = getchar()) != '\n' && ch != EOF)
                ;
            continue;
        }
        if (choice == 0) // 종료
            return -1;
        if (choice < 1 || choice > graph->count) {
            fprintf(stderr, "0부터 %d 사이의 번호를 선택하세요.\n", graph->count);
            continue;
        }
        return choice - 1;
    }
}

///////////////////////////////////////////////////////////////////////////////
int main(int argc, char* argv[])
{
    const char* path;
    GRAPH*      graph;

    if (argc != 2) {
        fprintf(stderr, "[Usage] %s FILE(.net)\n", argv[0]);
        return 1;
    }

    path = argv[1];

    graph = graphLoadNet(path);
    
	if (graph == NULL)
        return 1;

    graphPrint(graph);

    while (1) {
        int start_index;
        int dist[graph->count];
        int backtrace[graph->count];
        int ret;

        start_index = getStartVertex(graph);
        
        if (start_index == -1)
            break;

        ret = dijkstra(graph, start_index, dist, backtrace);
        
        if (ret == 1) {
            printShortestPaths(graph, start_index, dist, backtrace);
		}
        else
		{
            fprintf(stderr, "최단 경로를 구할 수 없습니다.\n");
		}
    }
    graphDestroy(graph);
    return 0;
}


static int buildPath(GRAPH* graph, int* backtrace, int target, char* buf){
    int* stack; 
    int  top = 0;
    int  cur;
    int  i;

    if (graph == NULL || backtrace == NULL || buf == NULL)
        return 0;
    if (target < 0 || target >= graph->count)
        return 0;

    stack = (int*)malloc(sizeof(int) * graph->count);
    if (stack == NULL)
        return 0;

    cur = target;
    while (cur != -1) {
        if (top >= graph->count) { 
            free(stack);
            return 0;
        }
        stack[top++] = cur;
        cur          = backtrace[cur];
    }

    buf[0] = '\0';
    for (i = top - 1; i >= 0; i--) {
        strcat(buf, (char*)graph->vertex[stack[i]].dataPtr);
        if (i > 0)
            strcat(buf, "-");
    }

    free(stack);
    return 1;
}

void printShortestPaths(GRAPH* graph, int start_index, int* dist, int* backtrace){
    char*  buf;
    size_t bufSize = 1;
    int    i;

    if (graph == NULL || dist == NULL || backtrace == NULL)
        return;

    for (i = 0; i < graph->count; i++)
        bufSize += strlen((char*)graph->vertex[i].dataPtr) + 1;

    buf = (char*)malloc(bufSize);
    if (buf == NULL)
        return;

    printf("\nShortest paths from %s\n", (char*)graph->vertex[start_index].dataPtr);

    for (i = 0; i < graph->count; i++) {
        printf("%s\t", (char*)graph->vertex[i].dataPtr);

        if (dist[i] == INF) {
            printf("도달 불가\n");
            continue;
        }

        if (buildPath(graph, backtrace, i, buf))
            printf("%d분\t%s\n", dist[i], buf);
        else
            printf("%d분\n", dist[i]);
    }

    free(buf);
}

int dijkstra(GRAPH* graph, int start_index, int* dist, int* backtrace){
    int i;
    int treeComplete;

    if (graph == NULL || dist == NULL || backtrace == NULL)
        return 0;
    if (start_index < 0 || start_index >= graph->count)
        return 0;

    for (i = 0; i < graph->count; i++) {
        graph->vertex[i].inTree = 0;
        dist[i]                 = INF;
        backtrace[i]            = -1;
    }

    graph->vertex[start_index].inTree = 1;
    dist[start_index]                 = 0;

    treeComplete = 0;
    while (!treeComplete) {
        int minFrom = -1; 
        int minTo   = -1;
        int bestLen = INF;

        treeComplete = 1;

        for (i = 0; i < graph->count; i++) {
            VERTEX* v = &graph->vertex[i];
            ARC*    arc;

            if (!v->inTree || v->outDegree <= 0)
                continue;

            for (arc = v->pArc; arc != NULL; arc = arc->pNextArc) {
                int w = arc->destination;

                if (graph->vertex[w].inTree)
                    continue;

                treeComplete = 0;
                if (dist[i] + arc->weight < bestLen) {
                    bestLen = dist[i] + arc->weight;
                    minFrom = i;
                    minTo   = w;
                }
            }
        }

        if (minTo != -1) {
            graph->vertex[minTo].inTree = 1;
            dist[minTo]                 = bestLen;
            backtrace[minTo]            = minFrom; 
        }
    }

    return 1;
}