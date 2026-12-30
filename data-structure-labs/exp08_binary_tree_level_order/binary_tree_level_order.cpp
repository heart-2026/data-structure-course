#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

int idx = 0;

// 根据字符串形式的先序序列创建二叉树，# 表示空结点
BiTree CreateBiTree(const char *s) {
    if (s[idx] == '\0') {
        return NULL;
    }
    char ch = s[idx++];
    if (ch == '#') {
        return NULL;
    }

    BiTree T = (BiTree)malloc(sizeof(BiTNode));
    T->data = ch;
    T->lchild = CreateBiTree(s);
    T->rchild = CreateBiTree(s);
    return T;
}

void LevelOrder(BiTree T) {
    if (!T) {
        return;
    }
    BiTree queue[100];
    int front = 0, rear = 0;
    queue[rear++] = T;

    while (front < rear) {
        BiTree p = queue[front++];
        printf("%c ", p->data);
        if (p->lchild) {
            queue[rear++] = p->lchild;
        }
        if (p->rchild) {
            queue[rear++] = p->rchild;
        }
    }
    printf("\n");
}

int CountNode(BiTree T) {
    if (!T) {
        return 0;
    }
    return CountNode(T->lchild) + CountNode(T->rchild) + 1;
}

int CountLeaf(BiTree T) {
    if (!T) {
        return 0;
    }
    if (!T->lchild && !T->rchild) {
        return 1;
    }
    return CountLeaf(T->lchild) + CountLeaf(T->rchild);
}

int TreeDepth(BiTree T) {
    if (!T) {
        return 0;
    }
    int l = TreeDepth(T->lchild);
    int r = TreeDepth(T->rchild);
    return l > r ? l + 1 : r + 1;
}

void DestroyBiTree(BiTree T) {
    if (T != NULL) {
        DestroyBiTree(T->lchild);
        DestroyBiTree(T->rchild);
        free(T);
    }
}

int main() {
    char str[100];
    printf("请输入先序序列（#代表空）：");
    if (scanf("%99s", str) != 1) {
        return 1;
    }

    idx = 0;
    BiTree root = CreateBiTree(str);
    printf("层次遍历：");
    LevelOrder(root);
    printf("结点总数：%d\n", CountNode(root));
    printf("叶子数量：%d\n", CountLeaf(root));
    printf("树深度：%d\n", TreeDepth(root));

    DestroyBiTree(root);
    return 0;
}
