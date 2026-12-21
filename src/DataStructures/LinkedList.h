#pragma once
#include <iostream>
#include <string>
using namespace std;
template <typename T>
struct Node
{
    T *Data;
    Node<T> *Next;
    Node<T> *Prev;

    Node(T *x);
};
template <typename T>
class List
{
private:
    Node<T> *header, *tail; // đầu cuối
    int size;

public:
    List();
    ~List();

    int insert(T *);
    int insert(T *, Node<T> *);
    int remove_item(Node<T> *);

    // Bổ sung hàm find dùng con trỏ hàm so sánh
    Node<T> *find(const string &, bool (*compare)(T *, const string &));
    Node<T> *find_ptr(T *);

    int get_size();
    Node<T> *get_header();
    Node<T> *operator[](int);

    Node<T> *Split(Node<T> *header);
    Node<T> *Merge(Node<T> *A, Node<T> *B, bool(cmp)(T *, T *));
    Node<T> *sort(Node<T> *&header, bool(cmp)(T *, T *));
    void sort(bool(cmp)(T *, T *));
};

template <typename T>
Node<T>::Node(T *x) : Data(x), Next(nullptr), Prev(nullptr) {}

template <typename T>
List<T>::List() : size(0)
{
    header = tail = new Node<T>(nullptr);
}

template <typename T>
List<T>::~List()
{
    Node<T> *p = header;
    while (p != nullptr)
    {
        Node<T> *tmp = p;
        p = p->Next;
        delete tmp;
    }
}

template <typename T>
int List<T>::insert(T *e)
{
    return this->insert(e, this->tail);
}
template <typename T>
int List<T>::insert(T *e, Node<T> *p)
{
    Node<T> *NewItem = new Node<T>(e);
    if (NewItem == nullptr)
        return 0;

    if (p == nullptr)
        p = this->header;
    NewItem->Next = p->Next;
    NewItem->Prev = p;
    if (p->Next != nullptr)
        p->Next->Prev = NewItem;
    else
        this->tail = NewItem; // p ở node cuối mới gán
    p->Next = NewItem;
    this->size++;
    return 1;
}

template <typename T>
int List<T>::remove_item(Node<T> *p)
{
    if (p == nullptr || p == header)
        return 0;
    if (p->Prev != nullptr)
        p->Prev->Next = p->Next;
    if (p->Next != nullptr)
        p->Next->Prev = p->Prev;
    else if (p == this->tail)
    {
        this->tail = p->Prev; // p là node cuối thì xóa
    }
    delete p;
    this->size--;
    return 1;
}

// Thực thi hàm find
template <typename T>
Node<T> *List<T>::find(const string &s, bool (*compare)(T *, const string &))
{
    Node<T> *p = header->Next;
    while (p != nullptr)
    {
        if (p->Data != nullptr && compare(p->Data, s))
        {
            return p; // Tìm thấy
        }
        p = p->Next;
    }
    return nullptr; // Không tìm thấy
}

template <typename T>
Node<T> *List<T>::find_ptr(T *x)
{
    for (Node<T> *p = header->Next; p != nullptr; p = p->Next)
        if (p->Data == x)
            return p;
    return nullptr;
}

template <typename T>
int List<T>::get_size()
{
    return this->size;
}

template <typename T>
Node<T> *List<T>::get_header()
{
    return this->header;
}

template <typename T>
Node<T> *List<T>::operator[](int index)
{
    Node<T> *p = this->header;
    p = p->Next;
    if (index > size)
        return nullptr;
    while (index-- != 0 && p != nullptr)
        p = p->Next;
    return p;
}

template <typename T>
Node<T> *List<T>::Split(Node<T> *header)
{
    if (header == NULL || header->Next == NULL)
    {
        return header;
    }
    // 1 Node chạy trước 1 Node chạy sau để chia đôi
    Node<T> *slow = header, *fast = header;

    while (fast->Next != NULL && fast->Next->Next != NULL)
    {
        fast = fast->Next->Next;
        slow = slow->Next;
    }
    // Chia đôi
    Node<T> *second = slow->Next;
    slow->Next = NULL;

    if (second != NULL)
    {
        second->Prev = NULL;
    }
    return second;
}
template <typename T>
Node<T> *List<T>::Merge(Node<T> *A, Node<T> *B, bool(cmp)(T *, T *))
{
    // A hết
    if (A == nullptr)
        return B;

    // B hết
    if (B == nullptr)
        return A;

    Node<T> *result;

    // Lấy node nhỏ hơn
    if (cmp(A->Data, B->Data))
    {
        result = A;

        result->Next = Merge(A->Next, B, cmp);

        if (result->Next != nullptr)
            result->Next->Prev = result;
    }
    else
    {
        result = B;

        result->Next = Merge(A, B->Next, cmp);

        if (result->Next != nullptr)
            result->Next->Prev = result;
    }

    // Node đầu tiên không có Prev
    result->Prev = nullptr;

    return result;
}

template <typename T>
Node<T> *List<T>::sort(Node<T> *&header, bool(cmp)(T *, T *))
{
    if (header == NULL || header->Next == NULL)
    {
        return header;
    }

    Node<T> *second = this->Split(header);
    // Sort nửa đầu
    sort(header, cmp);
    // Sort nửa sau
    sort(second, cmp);

    // Trộn lại
    return header = this->Merge(header, second, cmp);
}

template <typename T>
void List<T>::sort(bool(cmp)(T *, T *))
{
    this->header->Next = sort(this->header->Next, cmp);
    Node<T> *p = this->header;
    while (p->Next != nullptr)
    {
        p->Next->Prev = p; // nối lại Prev, kể cả nút đầu
        p = p->Next;
    }
    this->tail = p;
}