#pragma GCC optimize("O3,unroll-loops")
#include <iostream>
#include <string>
#include <algorithm>
// can't handle the overflow on prev rec relation
using namespace std;

// Normalizes the string to eliminate all "011" patterns
void normalize(string& s) {
    int pos = 0;
    int n = s.length();
    
    // Sweep left to right
    while (pos < n - 2) {
        if (s[pos] == '0' && s[pos+1] == '1' && s[pos+2] == '1') {
            // Apply the rule: q + 1 = q^2 (011 -> 100)
            s[pos] = '1';
            s[pos+1] = '0';
            s[pos+2] = '0';
            
            // Step back by 2 to catch any newly formed '011' cascading to the left
            pos = max(0, pos - 2); 
        } else {
            pos++;
        }
    }
}

void solve() {
    string s, t;
    cin >> s >> t;

    // Pad both strings so they are identically aligned
    int max_len = max(s.length(), t.length());
    
    // We add 50 extra leading zeros as a buffer for the bits shifting leftwards.
    // (Mathematically, the carry will never shift more than 2 spaces, so 50 is extremely safe).
    s = string(max_len - s.length() + 50, '0') + s;
    t = string(max_len - t.length() + 50, '0') + t;

    // Normalize both representations
    normalize(s);
    normalize(t);

    // Lexicographical string comparison
    if (s > t) {
        cout << ">\n";
    } else if (s < t) {
        cout << "<\n";
    } else {
        cout << "=\n";
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int _ = 1;
    // cin >> _;
    while (_-- > 0) {
        solve();
    }
    
    return 0;
}