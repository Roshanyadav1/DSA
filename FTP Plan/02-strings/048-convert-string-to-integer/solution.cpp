// #48 Convert string to integer (atoi)
// Approach: linear scan in phases (spaces -> sign -> digits) with a pre-multiply overflow check.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

int myAtoi(const string& s) {
    int n = (int)s.size(), i = 0;
    while (i < n && s[i] == ' ') i++;                 // 1) leading spaces only
    int sign = 1;
    if (i < n && (s[i] == '+' || s[i] == '-')) {      // 2) at most one sign
        sign = (s[i] == '-') ? -1 : 1;
        i++;
    }
    int result = 0;
    while (i < n && isdigit((unsigned char)s[i])) {   // 3) digits until the first non-digit
        int d = s[i] - '0';
        // result*10 + d > INT_MAX  <=>  result > (INT_MAX - d) / 10  (checked BEFORE overflow)
        if (result > (INT_MAX - d) / 10) return sign == 1 ? INT_MAX : INT_MIN;
        result = result * 10 + d;
        i++;
    }
    return sign * result;
}

int main() {
    vector<pair<string, int>> tests = {
        {"   -42", -42},          {"4193 with words", 4193}, {"words and 987", 0},
        {"-91283472332", INT_MIN}, {"2147483648", INT_MAX},  {"+-12", 0},
        {"0032", 32},             {"", 0},                   {"-2147483648", INT_MIN}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\": expected " << expected << " vs got " << myAtoi(s) << "\n";
    return 0;
}
