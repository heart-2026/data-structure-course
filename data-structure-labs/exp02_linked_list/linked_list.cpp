#include <iostream>

using namespace std;

typedef int DataType;

struct Node {
    DataType data;
    Node *next;
};

// 1. 初始化带头结点的单链表
Node* InitList() {
    Node *head = new Node;
    head->next = NULL;
    return head;
}

// 2. 头插法插入一个结点
void HeadInsert(Node *head, DataType val) {
    Node *p = new Node;
    p->data = val;
    p->next = head->next;
    head->next = p;
}

// 3. 尾插法插入一个结点
void TailInsert(Node *head, DataType val) {
    Node *p = new Node;
    p->data = val;
    p->next = NULL;

    Node *r = head;
    while (r->next != NULL) {
        r = r->next;
    }
    r->next = p;
}

// 4. 判断链表是否为空
bool IsEmpty(Node *head) {
    return head->next == NULL;
}

// 5. 求链表长度
int GetLength(Node *head) {
    int len = 0;
    Node *p = head->next;
    while (p != NULL) {
        len++;
        p = p->next;
    }
    return len;
}

// 6. 输出链表内容
void PrintList(Node *head) {
    if (IsEmpty(head)) {
        cout << "链表为空" << endl;
        return;
    }
    Node *p = head->next;
    while (p != NULL) {
        cout << p->data << " ";
        p = p->next;
    }
    cout << endl;
}

// 销毁链表并释放全部结点
void DestroyList(Node *head) {
    Node *p = head;
    while (p != NULL) {
        Node *temp = p;
        p = p->next;
        delete temp;
    }
}

int main() {
    Node *L1 = InitList();
    HeadInsert(L1, 10);
    HeadInsert(L1, 20);
    HeadInsert(L1, 30);
    cout << "头插链表：";
    PrintList(L1);
    cout << "长度：" << GetLength(L1) << endl;
    cout << "是否为空：" << (IsEmpty(L1) ? "是" : "否") << endl;

    Node *L2 = InitList();
    TailInsert(L2, 10);
    TailInsert(L2, 20);
    TailInsert(L2, 30);
    cout << "尾插链表：";
    PrintList(L2);
    cout << "长度：" << GetLength(L2) << endl;
    cout << "是否为空：" << (IsEmpty(L2) ? "是" : "否") << endl;

    DestroyList(L1);
    DestroyList(L2);
    return 0;
}
