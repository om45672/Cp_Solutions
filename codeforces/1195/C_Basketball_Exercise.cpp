#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;

#define int long long
using vi = vector<int>;

inline void readint(int &x) {
    x = 0; char ch = getchar(); bool neg = false;
    while (ch < '0' || ch > '9') { if (ch == '-') neg = true; ch = getchar(); }
    while (ch >= '0' && ch <= '9') { x = x * 10 + ch - '0'; ch = getchar(); }
    if (neg) x = -x;
}

inline void writeint(int x) {
    if (x < 0) putchar('-'), x = -x;
    char a[20]; int i = 0;
    do { a[i++] = x % 10 + '0'; x /= 10; } while (x);
    while (i--) putchar(a[i]);
    putchar('\n');
}

void solve() {
    int n;
    readint(n);
    vi h1(n), h2(n);
    for (int i = 0; i < n; ++i) readint(h1[i]);
    for (int i = 0; i < n; ++i) readint(h2[i]);

    int top_prev = 0, top = h1[0];
    int bot_prev = 0, bot = h2[0];

    for (int i = 1; i < n; ++i) {
        int new_top = max(bot, bot_prev) + h1[i];
        int new_bot = max(top, top_prev) + h2[i];
        top_prev = top;
        bot_prev = bot;
        top = new_top;
        bot = new_bot;
    }

    writeint(max(top, bot));
}

signed main() {
    solve();
    return 0;
}
