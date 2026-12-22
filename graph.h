typedef struct vertex
{
    void*       dataPtr;
    int         inDegree;
    int         outDegree;
    short       inTree;
    struct arc* pArc;
} VERTEX;

typedef struct arc
{
    int         destination; // 도착 정점의 인덱스
    struct arc* pNextArc;
    int         weight;
} ARC;

typedef struct
{
    int     count;
    int     capacity;
    VERTEX* vertex;
} GRAPH;

// 그래프를 생성한다.
// vertexCount개의 정점 배열을 만든다.
// 반환값: 성공하면 그래프 포인터, 실패하면 NULL
GRAPH* graphCreate(int vertexCount);

// 간선, 정점 데이터, 정점 배열, 그래프를 해제한다.
void graphDestroy(GRAPH* graph);

// 새로운 정점을 배열의 마지막 원소로 삽입한다.
// 반환값: 성공하면 1, 실패하면 0 (중복 또는 overflow)
int graphInsertVertex(GRAPH* graph, void* dataIn);

// from에서 to로의 arc를 삽입한다.
// 반환값: 성공하면 1, 실패하면 0
int graphInsertArc(GRAPH* graph, int from, int to, int weight);

// .net 파일을 읽어 그래프를 생성한다.
// path: 파일 경로
// 반환값: 성공하면 그래프 포인터, 실패하면 NULL
GRAPH* graphLoadNet(const char* path);

// 정점 배열과 각 정점의 간선 리스트를 출력한다.
void graphPrint(GRAPH* graph);
