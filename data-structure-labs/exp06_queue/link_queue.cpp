#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>
#include <stdlib.h>

typedef int Datatype;

struct Node {
    Datatype data;
    struct Node *next;
};

struct LinkQueue {
    struct Node *front;
    struct Node *rear;
};

void InitLinkQueue(struct LinkQueue *q) {
    q->front = q->rear = (struct Node *)malloc(sizeof(struct Node));
    q->front->next = NULL;
}

int IsEmptyLink(struct LinkQueue *q) {
    return q->front == q->rear;
}

void EnQueueLink(struct LinkQueue *q, Datatype x) {
    struct Node *p = (struct Node *)malloc(sizeof(struct Node));
    p->data = x;
    p->next = NULL;
    q->rear->next = p;
    q->rear = p;
}

int DeQueueLink(struct LinkQueue *q, Datatype *e) {
    if (IsEmptyLink(q)) {
        return 0;
    }
    struct Node *p = q->front->next;
    *e = p->data;
    q->front->next = p->next;
    if (q->rear == p) {
        q->rear = q->front;
    }
    free(p);
    return 1;
}

int GetFrontLink(struct LinkQueue *q, Datatype *e) {
    if (IsEmptyLink(q)) {
        return 0;
    }
    *e = q->front->next->data;
    return 1;
}

void DestroyLinkQueue(struct LinkQueue *q) {
    Datatype e;
    while (DeQueueLink(q, &e)) {
    }
    free(q->front);
    q->front = q->rear = NULL;
}

int main() {
    struct LinkQueue q;
    Datatype e;

    InitLinkQueue(&q);
    EnQueueLink(&q, 10);
    EnQueueLink(&q, 20);

    if (GetFrontLink(&q, &e)) {
        printf("队首：%d\n", e);
    }
    if (DeQueueLink(&q, &e)) {
        printf("出队：%d\n", e);
    }

    DestroyLinkQueue(&q);
    return 0;
}
