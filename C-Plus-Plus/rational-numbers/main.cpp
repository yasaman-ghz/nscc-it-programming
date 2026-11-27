#include "RationalNumber.h"
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <thread>
#include <chrono>

using namespace std;

int static getValidIntFromUser(const string& prompt) {
    string line;
    int value = 0;
    while (true) {
        cout << prompt;
        getline(cin, line);

        if (line.empty()) {
            cout << "Error: Input cannot be empty.\n";
            this_thread::sleep_for(chrono::seconds(2));
            continue;
        }
        stringstream ss(line);
        ss >> value;
        if (!ss.fail() && ss.eof()) {
            return value;
        }
        cout << "Error: Invalid integer.\n";
        this_thread::sleep_for(chrono::seconds(2));
    }
}

RationalNumber static getValidStringRational(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        try {
            return RationalNumber(line);
        } catch (const invalid_argument& e) {
            cout << "Error: " << e.what() << "\n";
            this_thread::sleep_for(chrono::seconds(2));
        }
    }
}

int main() {
    string keepGoing = "y";

    while (keepGoing == "y" || keepGoing == "Y") {
        RationalNumber rnDefault;
        cout << rnDefault << "\n";
        this_thread::sleep_for(chrono::seconds(2));

        int wholeNum = getValidIntFromUser("Enter whole integer: ");
        RationalNumber rnOneArg(wholeNum);
        cout << rnOneArg << "\n";
        this_thread::sleep_for(chrono::seconds(2));

        RationalNumber rnTwoArg;
        while (true) {
            int num = getValidIntFromUser("Enter numerator: ");
            int denom = getValidIntFromUser("Enter denominator: ");
            try {
                rnTwoArg = RationalNumber(num, denom);
                break;
            } catch (const invalid_argument& e) {
                cout << "Error: " << e.what() << "\n";
                this_thread::sleep_for(chrono::seconds(2));
            }
        }
        cout << rnTwoArg << "\n";
        this_thread::sleep_for(chrono::seconds(2));

        RationalNumber rnString = getValidStringRational("Enter fraction/whole number string: ");
        cout << rnString << "\n";
        this_thread::sleep_for(chrono::seconds(2));

        RationalNumber rationals[4] = { rnDefault, rnOneArg, rnTwoArg, rnString };

        cout << boolalpha;
        int pair = 1;
        string next = "y";
        for (const RationalNumber& first : rationals) {
            string fStr = to_string(first.getNumerator()) + "/" + to_string(first.getDenominator());
            if (next == "y" || next == "Y") {
                for (const RationalNumber& second : rationals) {
                    string sStr = to_string(second.getNumerator()) + "/" + to_string(second.getDenominator());

                    cout << "===============================================================================================\n";
                    cout << "                   Expression Pair: " << fStr << " and " << sStr << "\n";
                    cout << "===============================================================================================\n";

                    RationalNumber temp;
                    cout << "Expression: temp = " << fStr << "\n";
                    temp = first;
                    cout << temp << "\n";
                    this_thread::sleep_for(chrono::seconds(2));

                    cout << "Expression: " << fStr << " + " << sStr << "\n";
                    cout << (first + second) << "\n";
                    this_thread::sleep_for(chrono::seconds(2));

                    cout << "Expression: " << fStr << " - " << sStr << "\n";
                    cout << (first - second) << "\n";
                    this_thread::sleep_for(chrono::seconds(2));

                    cout << "Expression: " << fStr << " * " << sStr << "\n";
                    cout << (first * second) << "\n";
                    this_thread::sleep_for(chrono::seconds(2));

                    cout << "Expression: " << fStr << " / " << sStr << "\n";
                    try {
                        cout << (first / second) << "\n";
                    } catch (const invalid_argument& e) {
                        cout << "Error - " << e.what() << "\n\n";
                    }
                    this_thread::sleep_for(chrono::seconds(2));

                    cout << "Expression: " << fStr << " += " << sStr << "\n";
                    temp += second;
                    cout << temp << "\n";
                    this_thread::sleep_for(chrono::seconds(2));

                    bool isEqual = (first == second);
                    cout << "Expression: " << fStr << " == " << sStr << " -> The answer is " << isEqual << "\n";
                    this_thread::sleep_for(chrono::seconds(2));

                    bool isLess = (first < second);
                    cout << "Expression: " << fStr << " < " << sStr << " -> The answer is " << isLess << "\n";
                    this_thread::sleep_for(chrono::seconds(2));

                    bool isGreater = (first > second);
                    cout << "Expression: " << fStr << " > " << sStr << " -> The answer is " << isGreater << "\n\n";
                    this_thread::sleep_for(chrono::seconds(2));

                    if (pair < 16) {
                        cout << "You just saw pair #" << pair << ". Would you like to see the next pair (total pairs = 16)? (y/n): " << endl;
                        getline(cin, next);
                        if (next != "y" && next != "Y") {
                            break;
                        }
                    }
                    pair++;
                }
            } else {
                break;
            }
        }

        cout << "Run again? (y/n): ";
        getline(cin, keepGoing);
    }

    return 0;
}
