#ifndef RATIONALNUMBERS_RATIONALNUMBER_H
#define RATIONALNUMBERS_RATIONALNUMBER_H
#include <string>
using namespace std;

class RationalNumber {

private:
    int numerator = 0;
    int denominator = 1;

    RationalNumber& normalize();
    bool static isValid(int);
    bool static parseStrictInt(const string& , int& );

public:
    int getNumerator() const;
    void setNumerator(int);
    int getDenominator() const;
    void setDenominator(int);

    RationalNumber();
    RationalNumber(int, int);
    RationalNumber(int);
    RationalNumber(string);


    RationalNumber operator+(const RationalNumber&) const;
    RationalNumber operator-(const RationalNumber&) const;
    RationalNumber operator*(const RationalNumber&) const;
    RationalNumber operator/(const RationalNumber&) const;
    RationalNumber& operator=(const RationalNumber&);
    RationalNumber& operator+=(const RationalNumber&);

    bool operator==(const RationalNumber&) const;
    bool operator<(const RationalNumber&) const;
    bool operator>(const RationalNumber&) const;

    friend ostream& operator<<(ostream&, const RationalNumber&);
};


#endif //RATIONALNUMBERS_RATIONALNUMBER_H
