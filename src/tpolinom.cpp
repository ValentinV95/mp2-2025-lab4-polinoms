#include "tpolinom.h"
#include <cmath>

TPolinom::TPolinom() : THeadList<TMonom>()
{
    pHead->val.ind = -1;
    pHead->val.coeff = 0.0;
}

TPolinom::TPolinom(const TPolinom& other) : THeadList<TMonom>()
{
    pHead->val.ind = -1;
    pHead->val.coeff = 0.0;
    TNode<TMonom>* curr = other.pHead->pNext;
    while (curr != other.pHead)
    {
        InsLast(curr->val);
        curr = curr->pNext;
    }
}

TPolinom::TPolinom(int monoms[][2], int n) : THeadList<TMonom>()
{
    pHead->val.ind = -1;
    for (int i = 0; i < n; i++)
    {
        TMonom m;
        m.coeff = (double)monoms[i][0];
        m.ind = monoms[i][1];
        AddMonom(m);
    }
}

TPolinom& TPolinom::operator=(const TPolinom& other)
{
    if (this == &other) return *this;
    while (pHead->pNext != pHead) DelFirst();

    TNode<TMonom>* curr = other.pHead->pNext;
    while (curr != other.pHead)
    {
        InsLast(curr->val);
        curr = curr->pNext;
    }
    return *this;
}

void TPolinom::AddMonom(TMonom m)
{
    if (abs(m.coeff) < 1e-10) return;

    TNode<TMonom>* prev = pHead;
    TNode<TMonom>* curr = pHead->pNext;

    while (curr != pHead && curr->val.ind > m.ind)
    {
        prev = curr;
        curr = curr->pNext;
    }

    if (curr != pHead && curr->val.ind == m.ind)
    {
        curr->val.coeff += m.coeff;
        if (abs(curr->val.coeff) < 1e-10)
        {
            prev->pNext = curr->pNext;
            delete curr;
            len--;
        }
    }
    else
    {
        TNode<TMonom>* newNode = new TNode<TMonom>;
        newNode->val = m;
        newNode->pNext = curr;
        prev->pNext = newNode;
        len++;
    }
}

TPolinom TPolinom::operator*(double val)
{
    TPolinom res;
    if (abs(val) < 1e-10) return res;

    TNode<TMonom>* curr = pHead->pNext;
    while (curr != pHead)
    {
        TMonom m = curr->val;
        m.coeff *= val;
        res.InsLast(m);
        curr = curr->pNext;
    }
    return res;
}

TPolinom TPolinom::operator+(const TPolinom& q)
{
    TPolinom res;
    TNode<TMonom>* p1 = pHead->pNext;
    TNode<TMonom>* p2 = q.pHead->pNext;

    while (p1 != pHead && p2 != q.pHead)
    {
        if (p1->val.ind > p2->val.ind)
        {
            res.InsLast(p1->val);
            p1 = p1->pNext;
        }
        else if (p1->val.ind < p2->val.ind)
        {
            res.InsLast(p2->val);
            p2 = p2->pNext;
        }
        else
        {
            TMonom m = p1->val;
            m.coeff += p2->val.coeff;
            if (abs(m.coeff) > 1e-10)
                res.InsLast(m);
            p1 = p1->pNext;
            p2 = p2->pNext;
        }
    }
    while (p1 != pHead) { res.InsLast(p1->val); p1 = p1->pNext; }
    while (p2 != q.pHead) { res.InsLast(p2->val); p2 = p2->pNext; }
    return res;
}

TPolinom TPolinom::operator-(const TPolinom& q)
{
    TPolinom temp = q;
    return (*this) + (temp * -1.0);
}

TPolinom TPolinom::operator*(const TPolinom& q)
{
    TPolinom res;
    TNode<TMonom>* p1 = pHead->pNext;

    while (p1 != pHead)
    {
        TNode<TMonom>* p2 = q.pHead->pNext;
        while (p2 != q.pHead)
        {
            TMonom m;
            m.coeff = p1->val.coeff * p2->val.coeff;
            m.ind = p1->val.ind + p2->val.ind;

            int x = m.ind / 100;
            int y = (m.ind / 10) % 10;
            int z = m.ind % 10;

            if (x > 9 || y > 9 || z > 9)
                throw "Degree too large (>9)";

            res.AddMonom(m);
            p2 = p2->pNext;
        }
        p1 = p1->pNext;
    }
    return res;
}

ostream& operator<<(ostream& os, TPolinom& p)
{
    TNode<TMonom>* curr = p.GetHead()->pNext;
    if (curr == p.GetHead())
    {
        os << "0";
        return os;
    }

    while (curr != p.GetHead())
    {
        if (curr != p.GetHead()->pNext && curr->val.coeff > 0) os << "+";
        os << curr->val.coeff;

        int x = curr->val.ind / 100;
        int y = (curr->val.ind / 10) % 10;
        int z = curr->val.ind % 10;

        if (x > 0) os << "x^" << x;
        if (y > 0) os << "y^" << y;
        if (z > 0) os << "z^" << z;

        curr = curr->pNext;
    }
    return os;
}

istream& operator>>(istream& is, TPolinom& p)
{
    int count;
    is >> count;
    for (int i = 0; i < count; i++)
    {
        double c;
        int ind;
        is >> c >> ind;
        TMonom m = { c, ind };
        p.AddMonom(m);
    }
    return is;
}