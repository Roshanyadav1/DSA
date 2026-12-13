// Problem : Check Prime
// Approach: Trial division up to sqrt(n) using the 6k +/- 1 optimisation.
//           Bonus: Sieve of Eratosthenes for many queries.
// Time    : O(sqrt n) per query  |  Sieve: O(N log log N)
// Space   : O(1)                 |  Sieve: O(N)
#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool isPrime(long long n) {
        if (n < 2) return false;               // 0 and 1 are not prime
        if (n < 4) return true;                // 2 and 3 are prime
        if (n % 2 == 0 || n % 3 == 0) return false;
        // Every prime > 3 is 6k-1 or 6k+1 -> test 5,7, 11,13, 17,19, ...
        for (long long i = 5; i * i <= n; i += 6) {   // i*i in long long: no overflow
            if (n % i == 0 || n % (i + 2) == 0) return false;
        }
        return true;
    }

    // All primes up to N (inclusive) — useful when there are many queries.
    vector<int> sieve(int N) {
        vector<bool> composite(N + 1, false);
        vector<int> primes;
        for (int i = 2; i <= N; i++) {
            if (composite[i]) continue;
            primes.push_back(i);
            // start at i*i: smaller multiples were already crossed out by smaller primes
            for (long long j = 1LL * i * i; j <= N; j += i) composite[j] = true;
        }
        return primes;
    }
};

int main() {
    Solution sol;
    cout << boolalpha;   // print true/false instead of 1/0
    cout << "isPrime(29) = " << sol.isPrime(29) << "  (expected true)\n";
    cout << "isPrime(36) = " << sol.isPrime(36) << "  (expected false)\n";
    cout << "isPrime(1)  = " << sol.isPrime(7) << "  (expected false)\n";
    cout << "isPrime(49) = " << sol.isPrime(49) << "  (expected false)\n";
    cout << "isPrime(1000000007) = " << sol.isPrime(1000000007) << "  (expected true)\n";

    cout << "sieve(30) = ";
    for (int p : sol.sieve(30)) cout << p << ' ';
    cout << " (expected 2 3 5 7 11 13 17 19 23 29)\n";
    return 0;
}
