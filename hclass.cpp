#include"hclasshead.hpp"
#include<limits>
/*#include <iostream>
#include <typeinfo>  // 用于 typeid
#include <type_traits> // 用于 std::is_same

template <typename T>
void func(T a) {
    if (std::is_same<T, int>::value) {
        std::cout << "参数是 int 类型，值为：" << a << std::endl;
    } else if (std::is_same<T, double>::value) {
        std::cout << "参数是 double 类型，值为：" << a << std::endl;
    } else {
        std::cout << "参数是其他类型" << std::endl;
    }
}*/
const unsigned long long h::_hprecdivi=100;
const unsigned long long h::_hprecsqrt=200;
int h::_hprecision = -1;
h::h(const int& s)
{
    this->s = to_string(s);
    this->format();
}
h::h(const string& s)
{
    this->s = s;
    this->format();
}
h::h(const h& hh)
{
    this->vail = hh.vail;
    this->s = hh.s;
}
h::h(const char* ch)
{
    this->s = ch;
    this->format();
}
h::h()
{

//h::h(const double& a)
//{
//    this->s = to_string(a);
//    this->format();
//}
//const h& h::operator=(const double& a)
//{
//    this->s = to_string(a);
//    this->format();
//    return *this;
//}
}
const h& h::operator=(const h& a2)
{
    this->s = a2.s;
    this->vail = a2.vail;
    return *this;
}
const h& h::operator=(const string& s)
{
    this->s = s;
    this->format();
    return *this;
}
const h& h::operator=(const int& a)
{
    this->s = to_string(a);
    this->format();
    return *this;
}
const h& h::operator=(const char* ch)
{
    this->s = ch;
    this->format();
    return *this;
}
void h::format()
    {
        if (!this->vail)
        {
            this->s = "ERROR";
            return;
        }
        else
        {
            bool legalsubsignpos = false;
            if (!s.empty() && s[0] == '-')
            {
                legalsubsignpos = true;
                s.erase(0, 1);
            }
            int dotpos = s.rfind('.');
            for (int i = s.size() - 1; i > dotpos && i >= 0; i--)
            {
                if (!(s[i] >= '0' && s[i] <= '9'))
                {
                    s.erase(i, 1);
                }
            }
            for (int i = dotpos - 1; i >= 0; i--)
            {
                if (!(s[i] >= '0' && s[i] <= '9'))
                {
                    s.erase(i, 1);
                    dotpos--;
                }
            }
            int invailzeropos = 0;
            while (invailzeropos < s.size() - 1 && s[invailzeropos] == '0')
            {
                invailzeropos++;
            }
            s.erase(0, invailzeropos);
            dotpos -= invailzeropos;
            if (dotpos >= 0)
            {
                unsigned int count = 0;
                while (s.size() - 1 - count > dotpos && s[s.size() - 1 - count] == '0')
                {
                    count++;
                }
                if (count != 0)
                {
                    s.erase(s.size() - count, count);
                }
            }
            if (s.empty() || (dotpos == 0 && s.size() == 1))
            {
                s = "0";
            }
            else if (dotpos == 0)
            {
                s.insert(0, "0");
            }
            else if (dotpos == s.size() - 1)
            {
                s.erase(s.size() - 1, 1);
            }
            if (legalsubsignpos && s != "0")
            {
                s.insert(0, "-");
            }
        }
    }
const string h::getdec()const
    {
        int dotpos = s.rfind('.');
        if (dotpos > 0)
        {
            return s.substr(dotpos + 1, s.size() - dotpos - 1);
        }
        else
        {
            return "0";
        }
    }
const string h::getint()const
    {
        int dotpos = s.rfind('.');
        if (dotpos > 0)
        {
            return s.substr(0, dotpos);
        }
        else
        {
            if (this->s.empty())
            {
                return "0";
            }
            else
                return this->s;
        }
    }
void operator+=(h& x, const h& y)
{
    x = x + y;
}
void operator-=(h& x, const h& y)
{
    x = x - y;
}
void operator*=(h& x, const h& y)
{
    x = x * y;
}
void operator/=(h& x, const h& y)
{
    x = x / y;
}
bool operator>(const h& xx, const h& yy)
{
    if (!xx.vail || !yy.vail)
    {
        return false;
    }   
    h x = xx, y = yy;
    if (x.s[0] != '-' && y.s[0] == '-')
    {
        return true;
    }
    if (x.s[0] == '-' && y.s[0] != '-')
    {
        return false;
    }
    if (x.s[0] == '-' && y.s[0] == '-')
    {
        return (-x) < (-y);
    }
    if (x.s == y.s)
    {
        return false;
    }
    string a1 = x.getint();
    string a2 = y.getint();
    if (a1.size() > a2.size())
    {
        return true;
    }
    else if (a1.size() < a2.size())
    {
        return false;
    }
    else if (a1 == a2)
    {

    }
    else if (a1.size() == a2.size())
    {
        for (int i = 0; i < a1.size(); i++)
        {
            if ((a1[i] - '0') < (a2[i] - '0'))
            {
                return false;
            }
            else if ((a1[i] - '0') > (a2[i] - '0'))
            {
                return true;
            }
        }
    }
    string a3 = x.getdec();
    string a4 = y.getdec();
    for (int i = 0; i < a3.size() && i < a4.size(); i++)
    {
        if ((a3[i] - '0') < (a4[i] - '0'))
        {
            return false;
        }
        else if ((a3[i] - '0') > (a4[i] - '0'))
        {
            return true;
        }
    }
    return a1.size() > a2.size() ? true : false;
}
bool operator>=(const h& xx, const h& yy)
{
    h x = xx, y = yy;
    return (x.vail && y.vail && x.s == y.s) || x > y;
}
bool operator<(const h& x, const h& y)
{
    return  y > x;
}
bool operator<=(const h& xx, const h& yy)
{
    h x = xx, y = yy;
    return (x.vail && y.vail && x.s == y.s) || y > x;
}
bool operator==(const h& xx, const h& yy)
{
    h x = xx, y = yy;
    if (x.vail && y.vail && x.s == y.s)
    {
        return true;
    }
    else
        return false;
}
bool operator!=(const h& xx, const h& yy)
{
    h x = xx, y = yy;
    if (x.vail && y.vail && x.s != y.s)
    {
        return true;
    }
    else
        return false;
}
ostream& operator<<(ostream& out, const h& a)
{
    if (!a.vail)
    {
        out << "ERROR" << endl;
        return out;
    }
    else //if (h::_hprecision == -1)
    {
        out << (a.s.empty() ? "0" : a.s);
        return out;
    }
    //}    
    //else
    //{
    // //   out << a.getprec(h::_isint, h::_hprecision);
    //}
}
istream& operator>>(istream& in, h& a)
{
    in >> a.s;
    a.format();
    return in;
}
const h operator-(const h& aa)
{

    if (!aa.vail)
    {
        h aa{};
        aa.vail = false;
        return aa;
    } 
    h a = aa;
    if (a.s=="0")
    {
        return h(0);
    }
    h s = a;
    if (s.s[0] == '-')
    {
        s.s.erase(0, 1);
    }
    else
    {
        s.s.insert(0, "-");
    }
    return s;
}
const h operator+(const h& xx, const h& yy)
{
    h x = xx, y = yy;
    if (!x.vail || !y.vail)
    {
        h aa{};
        aa.vail = false;
        return aa;
    }
    if (x.s == "0" )
    {
        return y;
    }
    else if (y.s == "0" )
    {
        return x;
    }
    h a1 = x, a2 = y;
    if (a1.s[0] == '-' && a2.s[0] == '-')
    {

        a1.s.erase(0, 1);
        a2.s.erase(0, 1);
        return -(a1 + a2);
    }
    else if (a1.s[0] == '-')
    {
        a1.s.erase(0, 1);
        return a2 - a1;
    }
    else if (a2.s[0] == '-')
    {
        a2.s.erase(0, 1);
        return a1 - a2;
    }
    vector<int>dec{};
    bool firstint = false;
    if (x.getdec() != "0" || y.getdec() != "0")
    {
        string a3 = x.getdec(), a4 = y.getdec();
        if (a3.size() < a4.size())
        {
            string str = a3;
            a3 = a4;
            a4 = str;
        }
        for (int i = 0; i < a4.size(); i++)
        {
            dec.push_back((a3[i] - '0') + (a4[i] - '0'));
        }
        for (int i = a4.size(); i < a3.size(); i++)
        {
            dec.push_back((a3[i] - '0'));
        }
        for (int i = dec.size() - 1; i > 0; i--)
        {
            if (dec.at(i) >= 10)
            {
                dec.at(i - 1)++;
                dec.at(i) -= 10;
            }
        }
        if (dec[0] >= 10)
        {
            firstint = true;
            dec.at(0) -= 10;
        }
        for (int i = dec.size() - 1; i >= 0; i--)
        {
            if (dec.at(i) != 0)
            {
                break;
            }
            else
            {
                dec.pop_back();
            }
        }
    }
    h ans{};
    a1 = x.getint(), a2 = y.getint();
    int* a = new int[a1.s.size() + 1] {};
    int* b = new int[a2.s.size() + 1] {};
    int minlen = min(a1.s.size(), a2.s.size()) + 1;
    int maxlen = max(a1.s.size(), a2.s.size()) + 1;
    int* c = new int[maxlen] {};
    for (int i = 0; i < a1.s.size(); i++)
    {
        a[i] = a1.s[a1.s.size() - i - 1] - '0';
    }
    a[a1.s.size()] = 0;
    for (int i = 0; i < a2.s.size(); i++)
    {
        b[i] = a2.s[a2.s.size() - i - 1] - '0';
    }
    b[a2.s.size()] = 0;
    for (int i = 0; i < minlen; i++)
    {
        c[i] += a[i] + b[i];//maxlen>=minlen;
    }
    if (a1.s.size() > a2.s.size())
    {
        for (int i = minlen; i < maxlen - 1; i++)
        {
            c[i] = a[i];
        }
    }
    else if (a1.s.size() < a2.s.size())
    {
        for (int i = minlen; i < maxlen - 1; i++)
        {
            c[i] = b[i];
        }
    }
    delete[] a;
    delete[] b;
    if (firstint)
    {
        c[0]++;
    }
    for (int i = 0; i < maxlen - 1; i++)
    {
        if (c[i] >= 10)//c[maxlen-1]=0/1
        {
            c[i + 1]++;
            c[i] -= 10;
        }
    }
    if (c[maxlen - 1] != 0)
    {
        ans.s += to_string(c[maxlen - 1]);
    }
    for (int i = maxlen - 2; i >= 0; i--)
    {
        ans.s += to_string(c[i]);
    }
    delete[]c;
    if (!dec.empty())
    {
        ans.s += ".";
        for (int i = 0; i < dec.size(); i++)
        {
            ans.s += to_string(dec[i]);
        }
    }
    return ans;
}
const h operator-(const h& xx, const h& yy)
{
    if (!xx.vail || !yy.vail)
    {
        h aa{};
        aa.vail = false;
        return aa;
    }  
    h x = xx, y = yy;
    if (x.s == y.s)
    {
        return h(0);
    }
    if (y.s == "0" )
    {
        return x;
    }
     if (x.s == "0" )
    {
        return -y;
    }
    if (x.s[0] == '-' && y.s[0] == '-')
    {
        h a1 = x;
        h a2 = y;
        a1.s.erase(0, 1);
        a2.s.erase(0, 1);
        return a2 - a1;
    }
     if (x.s[0] == '-')
    {
        h a1 = x;
        a1.s.erase(0, 1);
        return -(a1 + y);
    }
     if (y.s[0] == '-')
    {
        h a2 = y;
        a2.s.erase(0, 1);
        return x + a2;
    }
    string a1 = x.getint();
    string a2 = y.getint();
    string a3 = x.getdec();
    string a4 = y.getdec();
    bool intzero = false;
    bool deczero = false;
    if (a1.size() < a2.size())
    {
        return -(y - x);
    }
    else   if (a1 == a2)
    {
        intzero = true;
    }
    else if (a1.size() == a2.size())
    {
        for (int i = 0; i < a1.size(); i++)
        {
            if ((a1[i] - '0') < (a2[i] - '0'))
            {
                return -(y - x);
            }
            else if ((a1[i] - '0') > (a2[i] - '0'))
            {
                intzero = false;
                break;
            }
        }
    }
    if (a3.size() > a4.size())
    {
        a4.resize(a3.size(), '0');
    }
    else if (a3.size() < a4.size())
    {
        a3.resize(a4.size(), '0');
    }
    if (intzero)
    {
        for (int i = 0; i < a3.size(); i++)
        {
            if (a3 == a4)
            {
                deczero = true;
                break;
            }
            else if ((a3[i] - '0') > (a4[i] - '0'))
            {
                deczero = false;
                break;
            }
            else if ((a3[i] - '0') < (a4[i] - '0'))
            {
                h hhh{};
                hhh.s = "-0.";
                int* c = new int[a3.size()] {};
                for (int i = 0; i < a3.size(); i++)
                {
                    c[i] = (a4[i] - '0') - (a3[i] - '0');
                }
                for (int i = a3.size() - 1; i > 0; i--)
                {
                    if (c[i] < 0)
                    {
                        c[i] += 10;
                        c[i - 1]--;
                    }
                }
                int count = 0;
                for (int i = a3.size() - 1; i > 0; i--)
                {
                    if (c[i] == 0)
                    {
                        count++;
                    }
                    else
                    {
                        break;
                    }
                }
                for (int i = 0; i < a3.size() - count; i++)
                {
                    hhh.s += to_string(c[i]);
                }
                delete[]c;
                return hhh;
            }
        }
    }
    else
    {
        for (int i = 0; i < a3.size(); i++)
        {
            if (a3 == a4)
            {
                deczero = true;
                break;
            }
            else if ((a3[i] - '0') != (a4[i] - '0'))
            {
                deczero = false;
                break;
            }
        }
    }
    if (a1.size() > a2.size())
    {
        a2.insert(0, a1.size() - a2.size(), '0');
    }
    else if (a1.size() < a2.size())
    {
        a1.insert(0, a2.size() - a1.size(), '0');
    }
    string a = a1 + a3, b = a2 + a4;
    int len = a.size();
    vector<int> c{};
    c.reserve(len);
    for (int i = 0; i < len; i++)
    {
        c.push_back((a[len - i - 1] - '0') - (b[len - i - 1] - '0'));
    }
    for (int i = 0; i < len - 1; i++)
    {
        if (c[i] < 0)
        {
            c[i + 1]--;
            c[i] += 10;
        }
    }
    int countint = 0;
    for (int i = len - 1; i > a3.size(); i--)
    {
        if (c[i] == 0)
        {
            countint++;
            c.pop_back();
        }
        else
            break;
    }
    int countdec = 0;
    for (int i = 0; i < a3.size() - 1; i++)
    {
        if (c[i] == 0)
        {
            countdec++;
        }
        else
            break;
    }
    c.erase(c.begin() + 0, c.begin() + countdec);
    h hhh{};
    if (!intzero && !deczero)
    {
        for (int i = c.size() - 1; i >= 0; i--)
        {
            hhh.s += to_string(c[i]);
        }
        hhh.s.insert(a1.size() - countint, ".");
    }
    else if (intzero)
    {
        hhh.s = "0.";
        for (int i = c.size() - 2; i >= 0; i--)
        {
            hhh.s += to_string(c[i]);
        }
    }
    else if (deczero)
    {
        for (int i = c.size() - 1; i > 0; i--)
        {
            hhh.s += to_string(c[i]);
        }
    }
    return hhh;
}
const h operator*(const h& xx, const h& yy)
{
    if (!xx.vail || !yy.vail)
    {
        h aa{};
        aa.vail = false;
        return aa;
    }  
    h x = xx, y = yy;
    if (x.s == "0" || y.s == "0" )
    {
        return h(0);
    }
    else  if (x.s == "1")
    {
        return y;
    }
    else  if (y.s == "1")
    {
        return x;
    }
    bool possign = true;
    h a3{};
    int dec = (x.getdec() == "0" ? 0 : x.getdec().size()) + (y.getdec() == "0" ? 0 : y.getdec().size());
    string  a1 = x.getint() + (x.getdec() == "0" ? "" : x.getdec());
    string  a2 = y.getint() + (y.getdec() == "0" ? "" : y.getdec());
    if (a1[0] == '-' && a2[0] == '-')
    {
        a1.erase(0, 1);
        a2.erase(0, 1);
    }
    else if (a1[0] == '-')
    {
        a1.erase(0, 1);
        possign = false;
    }
    else if (a2[0] == '-')
    {
        a2.erase(0, 1);
        possign = false;
    }
    int* zero = new int{};
    for (int i = 0; i < a1.size(); i++)
    {
        if (a1[i] == '0')
        {
            (*zero)++;
        }
        else
            break;
    }
    a1.erase(0, *zero);
    *zero = 0;
    for (int i = 0; i < a2.size(); i++)
    {
        if (a2[i] == '0')
        {
            (*zero)++;
        }
        else
            break;
    }
    a2.erase(0, *zero);
    delete zero;
    int* a = nullptr, * b = nullptr, * c = nullptr;
    if (a1.size() < a2.size())
    {
        a = new int[a2.size()];
        b = new int[a1.size()];
        for (int i = 0; i < a2.size(); i++)
        {
            a[i] = a2[a2.size() - i - 1] - '0';
        }
        for (int i = 0; i < a1.size(); i++)
        {
            b[i] = a1[a1.size() - i - 1] - '0';
        }
    }
    else
    {
        a = new int[a1.size()];
        b = new int[a2.size()];
        for (int i = 0; i < a1.size(); i++)
        {
            a[i] = a1[a1.size() - i - 1] - '0';
        }
        for (int i = 0; i < a2.size(); i++)
        {
            b[i] = a2[a2.size() - i - 1] - '0';
        }
    }
    int maxlen = max(a1.size(), a2.size());
    int minlen = min(a1.size(), a2.size());
    c = new int[maxlen + minlen] {};
    for (int i = 0; i < maxlen; i++)
    {
        if (a[i] != 0)
        {
            for (int j = 0; j < minlen; j++)
            {
                c[i + j] += a[i] * b[j];
            }
        }
    }
    delete[] a;
    delete[] b;
    for (int i = 0; i < minlen + maxlen - 1; i++)
    {
        if (c[i] >= 10)
        {
            c[i + 1] += c[i] / 10;
            c[i] %= 10;
        }
    }
    a3.s.reserve(maxlen + minlen + 2);
    for (int i = (c[maxlen + minlen - 1] != 0 ? maxlen + minlen - 1 : maxlen + minlen - 2); i >= 0; i--)
    {
        a3.s += to_string(c[i]);
    }
    delete[] c;
    if (dec != 0)
    {
        if (dec < a3.s.size())
        {
            a3.s.insert(a3.s.size() - dec, ".");
        }
        else if (dec >= a3.s.size())
        {
            a3.s.insert(0, dec - a3.s.size(), '0');
            a3.s.insert(0, "0.");
        }
        while (a3.s[a3.s.size() - 1] == '0')
        {
            a3.s.erase(a3.s.size() - 1, 1);
        }
        if (a3.s[a3.s.size() - 1] == '.')
        {
            a3.s.erase(a3.s.size() - 1, 1);
        }
    }
    if (!possign)
    {
        a3.s.insert(0, "-");
    }
    return a3;
}
const h operator/(const h& xx, const h& yy)
{
    h y = yy;
    if (y.s == "0" || !xx.vail || !y.vail)
    {
        h aa{};
        aa.vail = false;
        return aa;
    }
    h x = xx;
    if (x.s == "0" )
    {
        return h(0);
    }
    if (y.s == "1")
    {
        return x;
    }
    if (y.s == x.s)
    {
        return h(1);
    }
    bool possign = true;
    string  a1 = x.getint() + (x.getdec() == "0" ? "" : x.getdec());
    string  a2 = y.getint() + (y.getdec() == "0" ? "" : y.getdec());
    if (a1[0] == '-' && a2[0] == '-')
    {
        a1.erase(0, 1);
        a2.erase(0, 1);
    }
    else if (a1[0] == '-')
    {
        a1.erase(0, 1);
        possign = false;
    }
    else if (a2[0] == '-')
    {
        a2.erase(0, 1);
        possign = false;
    }
    int* _0zero = new int{};
    for (int i = 0; i < a1.size(); i++)
    {
        if (a1[i] == '0')
        {
            (*_0zero)++;
        }
        else
            break;
    }
    a1.erase(0, *_0zero);
    *_0zero = 0;
    for (int i = 0; i < a2.size(); i++)
    {
        if (a2[i] == '0')
        {
            (*_0zero)++;
        }
        else
            break;
    }
    a2.erase(0, *_0zero);
    *_0zero = 0;
    for (int i = a1.size() - 1, j = a2.size() - 1; i >= 0 && j >= 0; i--, j--)
    {
        if (a1[i] == '0' && a2[j] == '0')
        {
            (*_0zero)++;
        }
        else
            break;
    }
    if (*_0zero > 0)
    {
        a1.resize(a1.size() - *_0zero);
        a2.resize(a2.size() - *_0zero);
    }
    delete _0zero;
    if (x.getdec() != "0" || y.getdec() != "0")
    {
        int sub = abs(static_cast<int>((x.getdec() == "0" ? 0 : x.getdec().size()) - (y.getdec() == "0" ? 0 : y.getdec().size())));
        if ((x.getdec() == "0" ? 0 : x.getdec().size()) > (y.getdec() == "0" ? 0 : y.getdec().size()))
        {
            for (int i = 0; i < sub; i++)
            {
                a2 += "0";
            }
        }
        else if ((x.getdec() == "0" ? 0 : x.getdec().size()) < (y.getdec() == "0" ? 0 : y.getdec().size()))
        {
            for (int i = 0; i < sub; i++)
            {
                a1 += "0";
            }
        }
    }
    string* _1zero = nullptr;
    h rem = a1.size() > a2.size() ? a1.substr(0, a2.size()) : a1.size() < a2.size() ? (_1zero = new string{}, (*_1zero).append(a2.size() - a1.size(), '0'), a1 + *_1zero) : a1;
    delete _1zero;
    h a{};
    int quot = 0;
    for (int i = 0; a2.size() + i < a1.size(); i++)
    {
        quot = 0;
        while (rem.s.size() > 1 && rem.s[0] == '0')
        {
            rem.s.erase(0, 1);
        }
        while ((h(rem) >= h(a2)))
        {
            quot++;
            rem -= h(a2);
        }
        a.s += to_string(quot);
        if (h(rem.s + a1.substr(a2.size() + i)) == h(0))
        {
            break;
        }
        rem.s += a1[a2.size() + i];
    }
    if (a1.size() >= a2.size() && h(rem.s) != h(0))
    {
        quot = 0;
        while ((h(rem) >= h(a2)))
        {
            quot++;
            rem -= h(a2);
        }
        a.s += to_string(quot);
        while (rem.s.size() > 1 && rem.s[0] == '0')
        {
            rem.s.erase(0, 1);
        }
        rem.s.append("0");
    }
    if (rem == h(0) && a1.size() - a.s.size() - a2.size() + 1 > 0)
        a.s.append(a1.size() - a.s.size() - a2.size() + 1, '0');
    else if (h(rem.s) != h(0))
    {
        if (a1.size() >= a2.size())
        {
            a.s += ".";
        }
        else
        {
            a.s = "0.";
            a.s.append(a2.size() - a1.size() - 1, '0');
        }
        for (int count = 0; h(rem) != h(0) && count < h::_hprecdivi; count++)