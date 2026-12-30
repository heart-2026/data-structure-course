#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>
#include <stdlib.h>

typedef int Datatype;

struct SeqQueue {
    int front;
    int rear;
    int maxsize;
    Datatype *elements;
};

void InitSeqQueue(struct SeqQueue *q, int size) {
    q->maxsize = size;
    q->front = q->rear = 0;
    q->elements = (Datatype *)malloc(sizeof(Datatype) * size);
}

int IsEmptySeq(struct SeqQueue *q) {
    return q->front == q->rear;
}

int IsFullSeq(struct SeqQueue *q) {
    return (q->rear + 1) % q->maxsize == q->front;
}

int EnQueueSeq(struct SeqQueue *q, Datatype x) {
    if (IsFullSeq(q)) {
        return 0;
    }
    q->elements[q->rear] = x;
    q->rear = (q->rear + 1) % q->maxsize;
    return 1;
}

int DeQueueSeq(struct SeqQueue *q, Datatype *e) {
    if (IsEmptySeq(q)) {
        return 0;
    }
    *e = q->elements[q->front];
    q->front = (q->front + 1) % q->maxsize;
    return 1;
}

int GetFrontSeq(struct SeqQueue *q, Datatype *e) {
    if (IsEmptySeq(q)) {
        return 0;
    }
    *e = q->elements[q->front];
    return 1;
}

void DestroySeqQueue(struct SeqQueue *q) {
    free(q->elements);
    q->elements = NULL;
    q->front = q->rear = q->maxsize = 0;
}

int main() {
    struct SeqQueue q;
    Datatype e;

    InitSeqQueue(&q, 5);
    EnQueueSeq(&q, 10);
    EnQueueSeq(&q, 20);

    if (GetFrontSeq(&q, &e)) {
        printf("队首：%d\n", e);
    }
    if (DeQueueSeq(&q, &e)) {
        printf("出队：%d\n", e);
    }

    DestroySeqQueue(&q);
    return 0;
}
