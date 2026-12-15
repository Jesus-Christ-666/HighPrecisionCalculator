#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <windows.h>
using namespace std;

///////////////*********************--------------********************----------------------******************//////////////////
// 注意double！注意double！注意double！注意double！注意double！注意double！注意double！注意double！注意double！
// 注意double！注意double！注意double！注意double！注意double！注意double！注意double！注意double！注意double！
// 注意double！注意double！注意double！注意double！注意double！注意double！注意double！注意double！注意double！
// 注意double！注意double！注意double！注意double！注意double！注意double！注意double！注意double！注意double！
///////////////*********************--------------********************----------------------******************//////////////////

struct h
{
    /*  template<typename T>
    h(const T& a)
    {
        ostringstream oss;
        oss << a;
        this->s = oss.str();
        this->format();
    }
    h(const double& a);
    template<typename T>
    const h& operator=(const T& a)
    {
        ostringstream oss;
        oss << a;
        this->s = oss.str();
        this->format();
        return *this;
    }
    const h& operator=(const double& a);*/

    h();
    h(const int& s);
    h(const string& s);
    h(const h& hh);
    h(const char* ch);

    const h& operator=(const h& a2);
    const h& operator=(const string& s);
    const h& operator=(const int& a);
    const h& operator=(const char* ch);

    static const unsigned long long _hprecdivi;
    static const unsigned long long _hprecsqrt;
    static int _hprecision;
    static int _isint;

    string s{};
    bool vail = true;

    void format();
    const double htod() const;
    const int htoi() const;
    const string getdec() const;
    const string getint() const;
    const h getprec(bool isint, int num) const;
};

const h operator+(const h& xx, const h& yy);
const h operator-(const h& xx, const h& yy);
const h operator*(const h& xx, const h& yy);
const h operator/(const h& xx, const h& yy);

void operator+=(h& xx, const h& y);
void operator-=(h& xx, const h& y);
void operator*=(h& xx, const h& y);
void operator/=(h& xx, const h& y);

bool operator>(const h& xx, const h& yy);
bool operator>=(const h& xx, const h& yy);
bool operator<(const h& x, const h& y);
bool operator<=(const h& xx, const h& yy);
bool operator==(const h& xx, const h& yy);
bool operator!=(const h& xx, const h& yy);

const h operator-(const h& aa);
istream& operator>>(istream& in, h& a);
ostream& operator<<(ostream& out, const h& a);

h& operator++(h& xx);
const h operator++(h& xx, int);
h& operator--(h& xx);
const h operator--(h& xx, int);

const h operator%(const h& xx, const h& yy);
const h abs(const h& a);
const h sqrt(const h& xx);
const h fac(const h& xx);
const h pow(const h& xx, const h& yy);

const h to_h(double a);
const h to_h(int a);
const int range(int a, int b);

// ---- 是否正数？是否整数？是否极数？
// 1：正数、整数、极大数
// 0：负数、小数、极小数
// -1：随机
const string randstring(int ispositive = -1, int isint = -1, int isbig = -1);
const h randh(int ispositive, int isint, int isbig);
const int randint(int ispositive, int isint, int isbig);
const double randdouble(int ispositive, int isint, int isbig);

// void setprec(bool isint = false, int num = 10);
// void endprec();
