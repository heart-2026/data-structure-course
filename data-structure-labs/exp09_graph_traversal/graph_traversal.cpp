#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>

#define MAXV 6
#define INF 99999

char vex[MAXV] = {'A', 'B', 'C', 'D', 'E', 'F'};
int graph[MAXV][MAXV];
bool visited[MAXV];

void InitGraph() {
    for (int i = 0; i < MAXV; i++) {
        for (int j = 0; j < MAXV; j++) {
            graph[i][j] = INF;
        }
    }
}

void AddEdge(int u, int v, int w) {
    graph[u][v] = w;
    graph[v][u] = w;
}

void BuildGraph() {
    InitGraph();
    AddEdge(0, 1, 20);
    AddEdge(0, 4, 51);
    AddEdge(1, 2, 85);
    AddEdge(1, 3, 21);
    AddEdge(2, 3, 66);
    AddEdge(2, 5, 37);
    AddEdge(3, 4, 26);
    AddEdge(4, 5, 43);
}

void PrintMatrix() {
    printf("    A   B   C   D   E   F\n");
    for (int i = 0; i < MAXV; i++) {
        printf("%-4c", vex[i]);
        for (int j = 0; j < MAXV; j++) {
            if (graph[i][j] == INF) {
                printf("∞   ");
            } else {
                printf("%-4d", graph[i][j]);
            }
        }
        printf("\n");
    }
}

void DFS(int v) {
    visited[v] = true;
    printf("%c ", vex[v]);
    for (int w = 0; w < MAXV; w++) {
        if (graph[v][w] != INF && !visited[w]) {
            DFS(w);
        }
    }
}

void DFSTraverse(int start) {
    if (start < 0 || start >= MAXV) {
        return;
    }
    for (int i = 0; i < MAXV; i++) {
        visited[i] = false;
    }
    printf("\nDFS 遍历结果：");
    DFS(start);
    printf("\n");
}

void BFSTraverse(int start) {
    if (start < 0 || start >= MAXV) {
        return;
    }
    int queue[MAXV], front = 0, rear = 0;
    for (int i = 0; i < MAXV; i++) {
        visited[i] = false;
    }

    visited[start] = true;
    queue[rear++] = start;
    printf("BFS 遍历结果：");

    while (front < rear) {
        int u = queue[front++];
        printf("%c ", vex[u]);
        for (int w = 0; w < MAXV; w++) {
            if (graph[u][w] != INF && !visited[w]) {
                visited[w] = true;
                queue[rear++] = w;
            }
        }
    }
    printf("\n");
}

int main() {
    BuildGraph();
    printf("===== 邻接矩阵 =====\n");
    PrintMatrix();

    // 从顶点 A（下标 0）出发遍历
    DFSTraverse(0);
    BFSTraverse(0);
    return 0;
}
