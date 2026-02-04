#ifndef TPOLINOM_H
#define TPOLINOM_H

#include "theadlist.h"
#include <iostream>

using namespace std;

struct TMonom
{
    double coeff;
    int ind;

    bool operator>(const TMonom& other) const { return ind > other.ind; }
    bool operator<(const TMonom& other) const { return ind < other.ind; }
    bool operator==(const TMonom& other) const { return ind == other.ind; }
    bool operator!=(const TMonom& other) const { return ind != other.ind; }
};

class TPolinom : public THeadList<TMonom>
{
public:
    TPolinom();
    TPolinom(const TPolinom& other);
    TPolinom(int monoms[][2], int n);

    TPolinom& operator=(const TPolinom& other);

    TPolinom operator+(const TPolinom& q);
    TPolinom operator-(const TPolinom& q);
    TPolinom operator*(const TPolinom& q);
    TPolinom operator*(double val);

    void AddMonom(TMonom m);

    friend ostream& operator<<(ostream& os, TPolinom& p);
    friend istream& operator>>(istream& is, TPolinom& p);
};

#endif