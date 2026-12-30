#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>
#include <stdlib.h>

typedef struct BiTNode {
    char data;
    struct BiTNode *lchild, *rchild;
} BiTNode, *BiTree;

// 按先序序列创建二叉树，# 表示空结点
void CreateBiTree(BiTree *T) {
    char ch;
    if (scanf(" %c", &ch) != 1 || ch == '#') {
        *T = NULL;
    } else {
        *T = (BiTree)malloc(sizeof(BiTNode));
        (*T)->data = ch;
        CreateBiTree(&(*T)->lchild);
        CreateBiTree(&(*T)->rchild);
    }
}

void PreOrderTraverse(BiTree T) {
    if (T != NULL) {
        printf("%c", T->data);
        PreOrderTraverse(T->lchild);
        PreOrderTraverse(T->rchild);
    }
}

void InOrderTraverse(BiTree T) {
    if (T != NULL) {
        InOrderTraverse(T->lchild);
        printf("%c", T->data);
        InOrderTraverse(T->rchild);
    }
}

void PostOrderTraverse(BiTree T) {
    if (T != NULL) {
        PostOrderTraverse(T->lchild);
        PostOrderTraverse(T->rchild);
        printf("%c", T->data);
    }
}

void DestroyBiTree(BiTree T) {
    if (T != NULL) {
        DestroyBiTree(T->lchild);
        DestroyBiTree(T->rchild);
        free(T);
    }
}

int main() {
    BiTree T = NULL;
    printf("输入先序序列（#代表空，例：ABC##D##EF###）：\n");
    CreateBiTree(&T);

    printf("\n先序遍历结果：");
    PreOrderTraverse(T);
    printf("\n中序遍历结果：");
    InOrderTraverse(T);
    printf("\n后序遍历结果：");
    PostOrderTraverse(T);
    printf("\n");

    DestroyBiTree(T);
    return 0;
}
