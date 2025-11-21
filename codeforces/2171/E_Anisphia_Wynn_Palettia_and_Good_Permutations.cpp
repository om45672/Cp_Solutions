#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<int, int> pii;
#define all(a) a.begin(), a.end()
#define sz(a) ((int)a.size())
#define pb push_back
#ifdef Doludu
template <typename T>
ostream& operator << (ostream &o, vector<T> vec) {
    o << "{"; int f = 0;
    for (T i : vec) o << (f++ ? " " : "") << i;
    return o << "}";
}
void bug__(int c, auto ...a) {
    cerr << "\e[1;" << c << "m";
    (..., (cerr << a << " "));
    cerr << "\e[0m" << endl;
}
#define bug_(c, x...) bug__(c, __LINE__, "[" + string(#x) + "]", x)
#define bug(x...) bug_(32, x)
#define bugv(x...) bug_(36, vector(x))
#define safe bug_(33, "safe")
#else
#define bug(x...) void(0)
#define bugv(x...) void(0)
#define safe void(0)
#endif
const int mod = 998244353, N = 1 << 21;

void solve() {
    int n;
    cin >> n;
    vector <int> a, b;
    for (int i = 2; i <= n; i += 2) {
        a.pb(i);
    }
    for (int i = 3; i <= n; i += 6) {
        a.pb(i);
    }
    for (int i = 1; i <= n; ++i) if (i % 6 == 1 || i % 6 == 5) {
        b.pb(i);
    }
    for (int i = 0, j = 0; i < sz(a) || j < sz(b); ) {
        if (i < sz(a)) {
            cout << a[i++] << " ";
        }
        if (i < sz(a)) {
            cout << a[i++] << " ";
        }
        if (j < sz(b)) {
            cout << b[j++] << " ";
        }
    }
    cout << "\n";
}

int main() {
    ios::sync_with_stdio(false), cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
}