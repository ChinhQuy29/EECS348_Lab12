#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <cmath>
#include <cfloat>

using namespace std;

const double INVALID = -999999.99;

bool canStartNumber(const string& s, int i) {
    if (isdigit(s[i])) return true;

    if (s[i] == '.') {
        return i + 1 < s.length() && isdigit(s[i + 1]);
    }

    if (s[i] == '+' || s[i] == '-') {
        return i + 1 < s.length() &&
               (isdigit(s[i + 1]) || s[i + 1] == '.');
    }

    return false;
}

double extractNumeric(const string& str) {
    int n = str.length();

    for (int i = 0; i < n; i++) {
        if (!canStartNumber(str, i)) {
            continue;
        }

        int pos = i;
        int sign = 1;

        if (str[pos] == '+' || str[pos] == '-') {
            if (str[pos] == '-') sign = -1;
            pos++;
        }

        double value = 0.0;
        int digitCount = 0;

        while (pos < n && isdigit(str[pos])) {
            value = value * 10 + (str[pos] - '0');
            digitCount++;
            pos++;

            if (digitCount > 18) return INVALID;
        }

        if (pos < n && str[pos] == '.') {
            pos++;

            double place = 0.1;

            while (pos < n && isdigit(str[pos])) {
                value += (str[pos] - '0') * place;
                place /= 10;
                digitCount++;
                pos++;

                if (digitCount > 18) return INVALID;
            }
        }

        if (digitCount == 0) {
            return INVALID;
        }

        int exponent = 0;
        int expSign = 1;

        if (pos < n && (str[pos] == 'e' || str[pos] == 'E')) {
            pos++;

            if (pos < n && (str[pos] == '+' || str[pos] == '-')) {
                if (str[pos] == '-') expSign = -1;
                pos++;
            }

            int expDigits = 0;

            while (pos < n && isdigit(str[pos])) {
                exponent = exponent * 10 + (str[pos] - '0');
                expDigits++;
                pos++;

                if (exponent > 308) return INVALID;
            }

            if (expDigits == 0) {
                return INVALID;
            }

            exponent *= expSign;
        }

        if (pos < n) {
            if (str[pos] == '.' || str[pos] == 'e' || str[pos] == 'E') {
                return INVALID;
            }

            for (int j = pos; j < n; j++) {
                if (isdigit(str[j]) || str[j] == '.') {
                    return INVALID;
                }
            }
        }

        double result = sign * value * pow(10, exponent);

        if (isinf(result) || fabs(result) > DBL_MAX) {
            return INVALID;
        }

        return result;
    }

    return INVALID;
}

int main() {
    string input;

    while (true) {
        cout << "Enter a string (or 'END' to quit): ";
        getline(cin, input);

        if (input == "END") {
            cout << "Program terminated." << endl;
            break;
        }

        double result = extractNumeric(input);

        if (result == INVALID) {
            cout << "Invalid input: no valid floating-point number found" << endl;
        } else {
            cout << fixed << setprecision(4);
            cout << "Extracted number: " << result << endl;
        }

        cout << endl;
    }

    return 0;
}