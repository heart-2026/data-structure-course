#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif
#include <stdio.h>

#define MAXSIZE 100

typedef struct {
    int data[MAXSIZE];
    int length;
} SqList;

// 1. 初始化
void InitList(SqList *L) {
    L->length = 0;
}

// 2. 创建顺序表
void CreateList(SqList *L, int n) {
    if (n < 0 || n > MAXSIZE) {
        printf("元素个数超出范围（0~%d）！\n", MAXSIZE);
        return;
    }
    printf("请输入%d个数据：", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &L->data[i]);
    }
    L->length = n;
}

// 3. 判空
int IsEmpty(SqList *L) {
    return L->length == 0;
}

// 4. 求长度
int GetLength(SqList *L) {
    return L->length;
}

// 5. 输出
void PrintList(SqList *L) {
    if (IsEmpty(L)) {
        printf("顺序表为空！\n");
        return;
    }
    for (int i = 0; i < L->length; i++) {
        printf("%d ", L->data[i]);
    }
    printf("\n");
}

// 6. 按位置取元素，pos 从 1 开始
int GetElem(SqList *L, int pos, int *e) {
    if (pos < 1 || pos > L->length) {
        return 0;
    }
    *e = L->data[pos - 1];
    return 1;
}

// 7.1 顺序查找，返回位置（从 1 开始），找不到返回 0
int SeqSearch(SqList *L, int val) {
    for (int i = 0; i < L->length; i++) {
        if (L->data[i] == val) {
            return i + 1;
        }
    }
    return 0;
}

// 7.2 二分查找（前提：表内元素有序，返回位置从 1 开始，找不到返回 0）
int BinSearch(SqList *L, int val) {
    int low = 0, high = L->length - 1, mid;
    while (low <= high) {
        mid = (low + high) / 2;
        if (L->data[mid] == val) {
            return mid + 1;
        } else if (L->data[mid] < val) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return 0;
}

// 8. 插入，pos 从 1 开始
int ListInsert(SqList *L, int pos, int x) {
    if (pos < 1 || pos > L->length + 1 || L->length >= MAXSIZE) {
        return 0;
    }
    for (int i = L->length; i >= pos; i--) {
        L->data[i] = L->data[i - 1];
    }
    L->data[pos - 1] = x;
    L->length++;
    return 1;
}

// 9. 按位置删除
int ListDeletePos(SqList *L, int pos) {
    if (pos < 1 || pos > L->length) {
        return 0;
    }
    for (int i = pos; i < L->length; i++) {
        L->data[i - 1] = L->data[i];
    }
    L->length--;
    return 1;
}

// 10. 删除所有等于 val 的元素
void ListDeleteAllVal(SqList *L, int val) {
    int k = 0;
    for (int i = 0; i < L->length; i++) {
        if (L->data[i] != val) {
            L->data[k++] = L->data[i];
        }
    }
    L->length = k;
}

int main() {
    SqList L;
    int op, n, pos, x, e, ret, val;
    InitList(&L);

    while (1) {
        printf("\n====菜单====\n");
        printf("1创建 2判空 3长度 4输出 5按位取数\n");
        printf("6顺序查找 7二分查找 8插入 9按位删 10删全部指定值 0退出\n");
        printf("请选择：");
        if (scanf("%d", &op) != 1) {
            break;
        }
        if (op == 0) {
            break;
        }

        switch (op) {
            case 1:
                printf("输入元素个数：");
                scanf("%d", &n);
                CreateList(&L, n);
                break;
            case 2:
                if (IsEmpty(&L)) {
                    printf("是空表\n");
                } else {
                    printf("非空\n");
                }
                break;
            case 3:
                printf("长度=%d\n", GetLength(&L));
                break;
            case 4:
                PrintList(&L);
                break;
            case 5:
                printf("输入位置：");
                scanf("%d", &pos);
                if (GetElem(&L, pos, &e)) {
                    printf("该位置值：%d\n", e);
                } else {
                    printf("位置非法\n");
                }
                break;
            case 6:
                printf("查找值：");
                scanf("%d", &val);
                ret = SeqSearch(&L, val);
                if (ret) {
                    printf("顺序查找位置：%d\n", ret);
                } else {
                    printf("未找到\n");
                }
                break;
            case 7:
                printf("查找值：");
                scanf("%d", &val);
                ret = BinSearch(&L, val);
                if (ret) {
                    printf("二分查找位置：%d\n", ret);
                } else {
                    printf("未找到(二分需要表有序)\n");
                }
                break;
            case 8:
                printf("插入位置、数值：");
                scanf("%d%d", &pos, &x);
                if (ListInsert(&L, pos, x)) {
                    printf("插入成功\n");
                } else {
                    printf("插入失败\n");
                }
                break;
            case 9:
                printf("删除位置：");
                scanf("%d", &pos);
                if (ListDeletePos(&L, pos)) {
                    printf("删除成功\n");
                } else {
                    printf("删除失败\n");
                }
                break;
            case 10:
                printf("要删除的值：");
                scanf("%d", &val);
                ListDeleteAllVal(&L, val);
                printf("已删除全部该值\n");
                break;
            default:
                printf("无效选项，请重新输入\n");
                break;
        }
    }
    return 0;
}
