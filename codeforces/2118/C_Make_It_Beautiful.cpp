#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vll = vector<ll>;

#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)

void solve() {
    ll n, k;
    cin >> n >> k;
    vll a(n);
    ll beauty = 0;
    for (auto &it : a) {
        cin >> it;
        beauty += __builtin_popcountll(it);
    }
    for (int i = 0; i <= 63; ++i) {
        for (auto &it : a) {
            if ((it & (1LL << i)) == 0) {
                ll add = (1LL << i);
                if (k >= add) {
                    k -= add;
                    it += add;
                    beauty++;
                } else {
                    cout << beauty << '\n';
                    return;
                }
            }
        }
    }
    cout << beauty << '\n';
}

int main() {
    fastio();
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
