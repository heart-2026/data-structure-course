#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>
#include <stdlib.h>

typedef int DataType;

struct Stack {
    int top;            // 栈顶指针，指向栈顶元素的下标
    int maxsize;        // 顺序栈的最大空间
    DataType *elements; // 存放顺序栈元素
};

typedef struct Stack SeqStack;

// 1. 初始化空栈
void InitStack(SeqStack *s, int size) {
    s->maxsize = size;
    s->top = -1;
    s->elements = (DataType *)malloc(sizeof(DataType) * size);
}

// 2. 判空
int IsEmpty(SeqStack *s) {
    return s->top == -1;
}

// 3. 判满
int IsFull(SeqStack *s) {
    return s->top == s->maxsize - 1;
}

// 4. 入栈
int Push(SeqStack *s, DataType val) {
    if (IsFull(s)) {
        printf("栈已满，入栈失败\n");
        return 0;
    }
    s->top++;
    s->elements[s->top] = val;
    return 1;
}

// 5. 出栈
int Pop(SeqStack *s, DataType *val) {
    if (IsEmpty(s)) {
        printf("栈为空，出栈失败\n");
        return 0;
    }
    *val = s->elements[s->top];
    s->top--;
    return 1;
}

// 6. 取栈顶
int GetTop(SeqStack *s, DataType *val) {
    if (IsEmpty(s)) {
        printf("栈为空，无法取栈顶\n");
        return 0;
    }
    *val = s->elements[s->top];
    return 1;
}

// 将十进制整数转换为 2~9 进制
void DecToBase(int number, int base) {
    if (base < 2 || base > 9) {
        printf("进制超出范围（支持 2~9 进制）\n");
        return;
    }

    SeqStack st;
    InitStack(&st, 32);
    unsigned int value = (number < 0) ? (0u - (unsigned int)number) : (unsigned int)number;

    if (value == 0) {
        printf("转换结果：0\n");
        free(st.elements);
        return;
    }

    while (value > 0) {
        Push(&st, value % base);
        value = value / base;
    }

    printf("转换结果：");
    if (number < 0) {
        printf("-");
    }
    while (!IsEmpty(&st)) {
        int temp;
        Pop(&st, &temp);
        printf("%d", temp);
    }
    printf("\n");
    free(st.elements);
}

int main() {
    SeqStack s;
    InitStack(&s, 10);
    Push(&s, 10);
    Push(&s, 20);

    int t;
    GetTop(&s, &t);
    printf("栈顶元素：%d\n", t);
    Pop(&s, &t);
    printf("出栈元素：%d\n", t);

    DecToBase(10, 2);
    DecToBase(25, 8);
    DecToBase(-10, 2);

    free(s.elements);
    return 0;
}
