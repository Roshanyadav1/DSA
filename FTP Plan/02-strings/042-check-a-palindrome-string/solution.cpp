// #42 Check a palindrome string
// Approach: two pointers moving inward, skipping non-alphanumerics, comparing lowercase.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

bool isPalindrome(const string& s) {
    int l = 0, r = (int)s.size() - 1;
    while (l < r) {
        // unsigned char cast: <cctype> functions are undefined for negative chars
        while (l < r && !isalnum((unsigned char)s[l])) l++;
        while (l < r && !isalnum((unsigned char)s[r])) r--;
        if (tolower((unsigned char)s[l]) != tolower((unsigned char)s[r])) return false;
        l++;
        r--;
    }
    return true;
}

int main() {
    cout << boolalpha;
    vector<pair<string, bool>> tests = {
        {"A man, a plan, a canal: Panama", true}, {"race a car", false}, {" ", true}, {"0P", false}};
    for (auto& [s, expected] : tests)
        cout << "\"" << s << "\": expected " << expected << " vs got " << isPalindrome(s) << "\n";
    return 0;
}
