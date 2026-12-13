// #43 Count vowels and consonants
// Approach: single pass; skip non-letters, lowercase, then classify as vowel or consonant.
// Time: O(n)   Space: O(1)
#include <bits/stdc++.h>
using namespace std;

pair<int, int> countVowelsConsonants(const string& s) {
    int vowels = 0, consonants = 0;
    for (char ch : s) {
        unsigned char c = (unsigned char)ch;
        if (!isalpha(c)) continue;             // digits/spaces/punctuation are neither
        char low = (char)tolower(c);
        if (low == 'a' || low == 'e' || low == 'i' || low == 'o' || low == 'u') vowels++;
        else consonants++;
    }
    return {vowels, consonants};
}

int main() {
    vector<tuple<string, int, int>> tests = {
        {"Hello, World!", 3, 7}, {"C++ 17", 0, 1}, {"Hi, Ai", 3, 1}, {"", 0, 0}};
    for (auto& [s, ev, ec] : tests) {
        auto [v, c] = countVowelsConsonants(s);
        cout << "\"" << s << "\": expected (" << ev << ", " << ec << ") vs got (" << v << ", " << c
             << ")\n";
    }
    return 0;
}
