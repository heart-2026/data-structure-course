#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>
#include <stdlib.h>

typedef char DataType;

typedef struct LinkStack {
    DataType data;
    struct LinkStack *next;
} LinkStack;

// 初始化链栈（带不存放数据的头结点）
LinkStack* InitStack() {
    LinkStack *s = (LinkStack *)malloc(sizeof(LinkStack));
    s->next = NULL;
    return s;
}

bool StackEmpty(LinkStack *s) {
    return s->next == NULL;
}

bool Push(LinkStack *s, DataType ch) {
    LinkStack *p = (LinkStack *)malloc(sizeof(LinkStack));
    p->data = ch;
    p->next = s->next;
    s->next = p;
    return true;
}

bool Pop(LinkStack *s, DataType *e) {
    if (StackEmpty(s)) {
        return false;
    }
    LinkStack *p = s->next;
    *e = p->data;
    s->next = p->next;
    free(p);
    return true;
}

// 获取栈顶元素
bool GetTop(LinkStack *s, DataType *e) {
    if (StackEmpty(s)) {
        return false;
    }
    *e = s->next->data;
    return true;
}

// 释放链栈中的所有结点和头结点
void DestroyStack(LinkStack *s) {
    DataType e;
    while (Pop(s, &e)) {
    }
    free(s);
}

// 判断括号字符串是否有效
bool IsValid(const char *str) {
    if (str == NULL) {
        return false;
    }

    LinkStack *st = InitStack();
    bool flag = true;
    int i = 0;
    char ch, topCh;

    while (str[i] != '\0' && flag) {
        ch = str[i];
        if (ch == '(' || ch == '[' || ch == '{') {
            Push(st, ch);
        } else if (ch == ')') {
            if (!StackEmpty(st) && GetTop(st, &topCh) && topCh == '(') {
                Pop(st, &topCh);
            } else {
                flag = false;
            }
        } else if (ch == ']') {
            if (!StackEmpty(st) && GetTop(st, &topCh) && topCh == '[') {
                Pop(st, &topCh);
            } else {
                flag = false;
            }
        } else if (ch == '}') {
            if (!StackEmpty(st) && GetTop(st, &topCh) && topCh == '{') {
                Pop(st, &topCh);
            } else {
                flag = false;
            }
        }
        i++;
    }

    bool result = (flag && StackEmpty(st));
    DestroyStack(st);
    return result;
}

int main() {
    char buf[100];
    printf("请输入括号字符串：");
    if (scanf("%99s", buf) != 1) {
        return 1;
    }

    if (IsValid(buf)) {
        printf("匹配\n");
    } else {
        printf("不匹配\n");
    }
    return 0;
}
