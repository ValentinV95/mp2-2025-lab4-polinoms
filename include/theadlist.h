#ifndef THEADLIST_H
#define THEADLIST_H

#include <iostream>

using namespace std;

template <class T>
struct TNode
{
    T val;
    TNode<T>* pNext;
};

template <class T>
class THeadList
{
protected:
    TNode<T>* pHead;
    int len;

public:
    THeadList()
    {
        pHead = new TNode<T>;
        pHead->pNext = pHead;
        len = 0;
    }

    virtual ~THeadList()
    {
        TNode<T>* temp = pHead->pNext;
        while (temp != pHead)
        {
            TNode<T>* next = temp->pNext;
            delete temp;
            temp = next;
        }
        delete pHead;
    }

    void InsLast(const T& val)
    {
        TNode<T>* curr = pHead;
        while (curr->pNext != pHead)
            curr = curr->pNext;

        TNode<T>* newNode = new TNode<T>;
        newNode->val = val;
        newNode->pNext = pHead;
        curr->pNext = newNode;
        len++;
    }

    void InsOrdered(const T& val)
    {
        TNode<T>* prev = pHead;
        TNode<T>* curr = pHead->pNext;

        while (curr != pHead && (curr->val > val))
        {
            prev = curr;
            curr = curr->pNext;
        }

        TNode<T>* newNode = new TNode<T>;
        newNode->val = val;
        newNode->pNext = curr;
        prev->pNext = newNode;
        len++;
    }

    void DelFirst()
    {
        if (pHead->pNext == pHead) return;
        TNode<T>* temp = pHead->pNext;
        pHead->pNext = temp->pNext;
        delete temp;
        len--;
    }

    int GetLength() { return len; }

    TNode<T>* GetHead() { return pHead; }
};

#endif