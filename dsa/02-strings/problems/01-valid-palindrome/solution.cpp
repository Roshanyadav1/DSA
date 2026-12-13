// Problem : Valid Palindrome (LeetCode 125)
// Approach: Two pointers moving inward, skipping non-alphanumerics, comparing lowercase.
// Time    : O(n)
// Space   : O(1)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isPalindrome(string s) {
        int l = 0, r = (int)s.size() - 1;
        while (l < r) {
            // cast to unsigned char: <cctype> functions are undefined for negative chars
            while (l < r && !isalnum((unsigned char)s[l])) l++;   // skip junk on the left
            while (l < r && !isalnum((unsigned char)s[r])) r--;   // skip junk on the right
            if (tolower((unsigned char)s[l]) != tolower((unsigned char)s[r]))
                return false;                                     // mirror chars differ
            l++;
            r--;
        }
        return true;   // pointers met without a mismatch
    }
};

int main() {
    Solution sol;
    cout << boolalpha;
    vector<pair<string, bool>> tests = {
        {"A man, a plan, a canal: Panama", true},
        {"race a car", false},
        {" ", true},
        {"0P", false},
    };
    for (auto& [s, expected] : tests)
        cout << '"' << s << "\" -> " << sol.isPalindrome(s) << "  (expected " << expected << ")\n";
    return 0;
}
