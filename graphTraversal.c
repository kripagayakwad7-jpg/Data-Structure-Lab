#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

/* Simple dynamic adjacency list structure */
typedef struct {
    int *arr;
    int size;
    int cap;
} AdjList;

void initList(AdjList *l) {
    l->size = 0;
    l->cap = 2;
    l->arr = malloc(l->cap * sizeof(int));
}

void appendList(AdjList *l, int val) {
    if (l->size == l->cap) {
        l->cap *= 2;
        l->arr = realloc(l->arr, l->cap * sizeof(int));
    }
    l->arr[l->size++] = val;
}

void freeList(AdjList *l) {
    free(l->arr);
}

/* Queue for BFS */
typedef struct {
    int *data;
    int front, rear, cap;
} Queue;

void initQueue(Queue *q, int n) {
    q->cap = n + 5;
    q->data = malloc(q->cap * sizeof(int));
    q->front = q->rear = 0;
}

bool isEmptyQ(Queue *q) {
    return q->front == q->rear;
}

void enqueue(Queue *q, int x) {
    q->data[q->rear++] = x;
    if (q->rear == q->cap) q->rear = 0; // circular
}

int dequeue(Queue *q) {
    int val = q->data[q->front++];
    if (q->front == q->cap) q->front = 0;
    return val;
}

void freeQueue(Queue *q) {
    free(q->data);
}

/* DFS util (recursive) */
void dfsUtil(int u, AdjList *adj, bool visited[]) {
    visited[u] = true;
    printf("%d ", u);
    for (int i = 0; i < adj[u].size; ++i) {
        int v = adj[u].arr[i];
        if (!visited[v]) dfsUtil(v, adj, visited);
    }
}

/* BFS */
void bfs(int src, int V, AdjList *adj) {
    bool *visited = malloc(V * sizeof(bool));
    for (int i = 0; i < V; ++i) visited[i] = false;

    Queue q;
    initQueue(&q, V);

    visited[src] = true;
    enqueue(&q, src);

    while (!isEmptyQ(&q)) {
        int u = dequeue(&q);
        printf("%d ", u);
        for (int i = 0; i < adj[u].size; ++i) {
            int v = adj[u].arr[i];
            if (!visited[v]) {
                visited[v] = true;
                enqueue(&q, v);
            }
        }
    }

    free(visited);
    freeQueue(&q);
}

int main() {
    int V, E;
    printf("Enter number of vertices: ");
    if (scanf("%d", &V) != 1) return 0;
    printf("Enter number of edges: ");
    if (scanf("%d", &E) != 1) return 0;

    AdjList *adj = malloc(V * sizeof(AdjList));
    for (int i = 0; i < V; ++i) initList(&adj[i]);

    printf("Enter edges (u v) one per line:\n");
    for (int i = 0; i < E; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (u < 0 || u >= V || v < 0 || v >= V) {
            printf("Invalid edge (%d %d). Vertex must be in [0..%d].\n", u, v, V-1);
            --i; // ignore this edge input
            continue;
        }
        appendList(&adj[u], v);
        appendList(&adj[v], u); // comment this line for directed graph
    }

    int S;
    printf("Enter starting vertex: ");
    scanf("%d", &S);
    if (S < 0 || S >= V) {
        printf("Invalid starting vertex.\n");
    } else {
        printf("BFS Traversal: ");
        bfs(S, V, adj);
        printf("\n");

        bool *visited = malloc(V * sizeof(bool));
        for (int i = 0; i < V; ++i) visited[i] = false;

        printf("DFS Traversal: ");
        dfsUtil(S, adj, visited);
        printf("\n");

        free(visited);
    }

    for (int i = 0; i < V; ++i) freeList(&adj[i]);
    free(adj);
    return 0;
}