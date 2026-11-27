#include "RationalNumber.h"
#include <string>
#include <cstdlib>
#include <iostream>
#include <sstream>


using namespace std;



int RationalNumber::getNumerator() const {
    return this->numerator;
}

void RationalNumber::setNumerator(const int num) {
    this->numerator = num;
}

int RationalNumber::getDenominator() const {
    return this->denominator;
}

void RationalNumber::setDenominator(const int denom) {
    if (isValid(denom)) {
        this->denominator = denom;
    }
}


bool RationalNumber::isValid(const int denom) {
    cout << "Validator called ..." << endl;
    if (denom == 0) {
        throw invalid_argument("Denominator cannot be zero!");
    }
    cout << "Validation Successful!" << endl;
    return true;
}

bool RationalNumber::parseStrictInt(const string& str, int& outVal) {
    if (str.empty()) {
        return false;
    }
    stringstream ss(str);
    ss >> outVal;
    return !ss.fail() && ss.eof();
}



RationalNumber& RationalNumber::normalize() {
    cout << "Normalizer called ..." << endl;

    if (this->numerator == 0) {
        this->denominator = 1;
        cout << "Normalization Successful!" << endl;
        return *this;
    }

    int a = abs(this->numerator);
    int b = abs(this->denominator);
    if (a > b && a % b == 0) {
        int i = 0;
        while (a > 0) {
            a = a - b;
            i++;
        }
        a = i;
        b = 1;
    } else if (b > a && b % a == 0) {
        int i = 0;
        while (b > 0) {
            b = b - a;
            i++;
        }
        a = 1;
        b = i;
    } else if (a == b) {
        a = 1;
        b = 1;
    } else {
        int smaller = (a < b) ? a : b;
        for (int i = smaller; i > 1; i--) {
            if (a % i == 0 && b % i == 0) {
                a = a / i;
                b = b / i;
                break;
            }
        }
    }

    if ((this->denominator > 0 && this->numerator < 0) || (this->denominator < 0 && this->numerator > 0)) {
        this->numerator = -a;
        this->denominator = b;
    } else {
        this->numerator = a;
        this->denominator = b;
    }

    cout << "Normalization Successful!" << endl;
    return *this;
}




RationalNumber::RationalNumber() {
    cout << "Default constructor called ..." << endl;
    this->numerator = 0;
    this->denominator = 1;
    cout << "Rational Number object was created." << endl;
}


RationalNumber::RationalNumber(int num, int denom) {
    cout << "Two-Argument constructor called ..." << endl;
    if (isValid(denom)) {
        this->numerator = num;
        this->denominator = denom;
        cout << "Rational Number object was created." << endl;
    }
}


RationalNumber::RationalNumber(int wholeNum) {
    cout << "One-Argument constructor called ..." << endl;
    this->numerator = wholeNum;
    this->denominator = 1;
    cout << "Rational Number object was created." << endl;
}


RationalNumber::RationalNumber(string rn) {
    cout << "String Constructor called ..." << endl;

    if (rn.empty() || rn.back() == '/') {
        throw invalid_argument("Invalid fraction format.");
    }

    stringstream ss(rn);
    string token;
    int num = 0;
    int denom = 1;
    int count = 0;

    while (getline(ss, token, '/')) {
        if (count == 0) {
            if (!parseStrictInt(token, num)) {
                throw invalid_argument("Numerator must be a valid whole integer.");
            }
        } else if (count == 1) {
            if (!parseStrictInt(token, denom)) {
                throw invalid_argument("Denominator must be a valid whole integer.");
            }
        } else {
            throw invalid_argument("Invalid fraction format: too many slashes.");
        }
        count++;
    }

    if (count == 0) {
        throw invalid_argument("Input cannot be empty.");
    }

    if (isValid(denom)) {
        this->numerator = num;
        this->denominator = denom;
        cout << "Rational Number object was created." << endl;
    }
}





RationalNumber RationalNumber::operator+(const RationalNumber& rn) const {
    cout << "Overloaded '+' operator called ..." << endl;
    int num = this->numerator * rn.denominator + this->denominator * rn.numerator;
    int denom = this->denominator * rn.denominator;
    RationalNumber result(num, denom);
    return result.normalize();
}

RationalNumber RationalNumber::operator-(const RationalNumber& rn) const {
    cout << "Overloaded '-' operator called ..." << endl;
    int num = this->numerator * rn.denominator - this->denominator * rn.numerator;
    int denom = this->denominator * rn.denominator;
    RationalNumber result(num, denom);
    return result.normalize();
}

RationalNumber RationalNumber::operator*(const RationalNumber& rn) const {
    cout << "Overloaded '*' operator called ..." << endl;
    int num = this->numerator * rn.numerator;
    int denom = this->denominator * rn.denominator;
    RationalNumber result(num, denom);
    return result.normalize();
}


RationalNumber RationalNumber::operator/(const RationalNumber& rn) const {
    cout << "Overloaded '/' operator called ..." << endl;
    if (rn.numerator == 0) {
        throw invalid_argument("Cannot divide by a rational number equal to zero!");
    }
    int num = this->numerator * rn.denominator;
    int denom = this->denominator * rn.numerator;
    RationalNumber result(num, denom);
    return result.normalize();
}


RationalNumber& RationalNumber::operator=(const RationalNumber& rn) {
    cout << "Overloaded '=' operator called ..." << endl;
    if (this != &rn) {
        this->numerator = rn.numerator;
        this->denominator = rn.denominator;
    }
    return *this;
}


RationalNumber& RationalNumber::operator+=(const RationalNumber& rn) {
    this->numerator = this->numerator * rn.denominator + this->denominator * rn.numerator;
    this->denominator = this->denominator * rn.denominator;
    cout << "Overloaded '+=' operator called ..." << endl;
    this->normalize();
    return *this;
}




bool RationalNumber::operator==(const RationalNumber& rn) const {
    cout<<"Overloaded '==' operator called ..." << endl;
    return (this->numerator * rn.denominator) == (rn.numerator * this->denominator);
}


bool RationalNumber::operator<(const RationalNumber& rn) const {
    RationalNumber left = *this;
    RationalNumber right = rn;
    left.normalize();
    right.normalize();
    cout<<"Overloaded '<' operator called ..." << endl;
    return (left.numerator * right.denominator) < (left.denominator * right.numerator);
}


bool RationalNumber::operator>(const RationalNumber& rn) const {
    RationalNumber left = *this;
    RationalNumber right = rn;
    left.normalize();
    right.normalize();
    cout<<"Overloaded '>' operator called ..." << endl;
    return (left.numerator * right.denominator) > (left.denominator * right.numerator);
}



ostream& operator<<(ostream& os, const RationalNumber& rn) {
    os << "This is the overloaded '<<' showing Rational Number " << rn.numerator << "/" << rn.denominator << endl;
    return os;
}
