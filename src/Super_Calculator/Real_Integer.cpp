#include <SAML/Super_Calculator/Real_Integer.h>


static int cmpAbs(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return a.size() < b.size() ? -1 : 1;
    if (a == b) return 0;
    return a < b ? -1 : 1;
}

static std::string strip(const std::string& s) {
    int i = 0;
    while (i + 1 < (int)s.size() && s[i] == '0') i++;
    return s.substr(i);
}

static std::string addAbs(const std::string& a, const std::string& b) {
    std::string res;
    int i = a.size() - 1, j = b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int x = carry;
        if (i >= 0) x += a[i--] - '0';
        if (j >= 0) x += b[j--] - '0';
        res.push_back(x % 10 + '0');
        carry = x / 10;
    }
    reverse(res.begin(), res.end());
    return strip(res);
}

static std::string subAbs(const std::string& a, const std::string& b) {
    // a >= b
    std::string res;
    int i = a.size() - 1, j = b.size() - 1, borrow = 0;
    while (i >= 0) {
        int x = (a[i] - '0') - borrow;
        if (j >= 0) x -= (b[j--] - '0');
        if (x < 0) x += 10, borrow = 1;
        else borrow = 0;
        res.push_back(x + '0');
        i--;
    }
    reverse(res.begin(), res.end());
    return strip(res);
}

namespace sa{

Real_Integer::Real_Integer() : positive(true),val("0") {}

Real_Integer::Real_Integer(std::string value) : positive(true) {
    int n=value.size();
    int last_symbol=-1;
    bool nan=false;
    for(int i=0;i<n;i++){
        if(value[i]=='+'){
            last_symbol=i;
        }
        else if(value[i]=='-'){
            last_symbol=i;
            positive=!positive;
        }
        else if(value[i]>='0'&&value[i]<='9'){
            break;
        }
        else{
            nan=true;
            break;
        }
    }
    if(nan||last_symbol==n-1){
        positive=true;
        val="0";
    }
    else{
        val="0";
        bool zero=true;
        for(int i=last_symbol+1;i<n;i++){
            if(!zero){
                if(value[i]>='0'&&value[i]<='9'){
                    val.push_back(value[i]);
                }
                else break;
            }
            else{
                if(value[i]>'0'&&value[i]<='9'){
                    val.clear();
                    zero=false;
                    val.push_back(value[i]);
                }
                else if(value[i]=='0') continue;
                else break;
            }
        }
    }
}

Real_Integer::Real_Integer(bool pos,std::string value) : positive(pos) {
    int n=value.size();
    int last_symbol=-1;
    bool nan=false;
    for(int i=0;i<n;i++){
        if(value[i]=='+'){
            last_symbol=i;
        }
        else if(value[i]=='-'){
            last_symbol=i;
            positive=!positive;
        }
        else if(value[i]>='0'&&value[i]<='9'){
            break;
        }
        else{
            nan=true;
            break;
        }
    }
    if(nan||last_symbol==n-1){
        positive=true;
        val="0";
    }
    else{
        val="0";
        bool zero=true;
        for(int i=last_symbol+1;i<n;i++){
            if(!zero){
                if(value[i]>='0'&&value[i]<='9'){
                    val.push_back(value[i]);
                }
                else break;
            }
            else{
                if(value[i]>'0'&&value[i]<='9'){
                    val.clear();
                    zero=false;
                    val.push_back(value[i]);
                }
                else if(value[i]=='0') continue;
                else break;
            }
        }
    }
}

Real_Integer::Real_Integer(const sa::Real_Integer &real_integer) : positive(real_integer.positive),val(real_integer.val) {}

Real_Integer& Real_Integer::operator = (const sa::Real_Integer &real_integer){
    if(this!=&real_integer){
        positive=real_integer.positive;
        val=real_integer.val;
    }
    return *this;
}

bool Real_Integer::operator == (const sa::Real_Integer &other) const {
    return positive==other.positive && val==other.val;
}

bool Real_Integer::operator != (const sa::Real_Integer &other) const {
    return !(*this==other);
}

Real_Integer Real_Integer::operator + (const sa::Real_Integer &other) const {
    Real_Integer res;

    if (positive == other.positive) {
        res.val = addAbs(val, other.val);
        res.positive = positive;
    } else {
        int cmp = cmpAbs(val, other.val);
        if (cmp == 0) {
            res.val = "0";
            res.positive = true;
        } else if (cmp > 0) {
            res.val = subAbs(val, other.val);
            res.positive = positive;
        } else {
            res.val = subAbs(other.val, val);
            res.positive = other.positive;
        }
    }
    return res;
}

Real_Integer Real_Integer::operator - (const sa::Real_Integer &other) const {
    Real_Integer negOther = other;
    negOther.positive = !other.positive;
    return *this + negOther;
}

Real_Integer Real_Integer::operator * (const sa::Real_Integer &other) const {
    Real_Integer res;
    res.positive = !(positive ^ other.positive);

    int n = val.size(), m = other.val.size();
    std::vector<int> tmp(n + m, 0);

    for (int i = n - 1; i >= 0; i--) {
        for (int j = m - 1; j >= 0; j--) {
            int p = (val[i] - '0') * (other.val[j] - '0');
            int sum = tmp[i + j + 1] + p;
            tmp[i + j + 1] = sum % 10;
            tmp[i + j] += sum / 10;
        }
    }

    res.val.clear();
    for (int x : tmp) res.val.push_back(x + '0');
    res.val = strip(res.val);

    if (res.val == "0") res.positive = true;
    return res;
}

Real_Integer Real_Integer::operator / (const sa::Real_Integer &other) const {
    Real_Integer res;
    if (other.val == "0") {
        throw std::runtime_error("division by zero");
    }

    res.positive = !(positive ^ other.positive);

    std::string cur;
    res.val.clear();

    for (char c : val) {
        cur.push_back(c);
        cur = strip(cur);

        int cnt = 0;
        while (cmpAbs(cur, other.val) >= 0) {
            cur = subAbs(cur, other.val);
            cnt++;
        }
        res.val.push_back(cnt + '0');
    }

    res.val = strip(res.val);
    if (res.val == "") res.val = "0";
    if (res.val == "0") res.positive = true;
    return res;
}

}