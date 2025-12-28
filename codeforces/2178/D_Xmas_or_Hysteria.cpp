#pragma GCC optimize("O3,unroll-loseg,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << endl; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
struct E {
    int id;
    int a;
};

// Main function
void solve() {
    int n, m;
    cin >> n >> m;
    vector<E> e(n);
    for (int i = 0; i < n; ++i) {
        e[i].id = i + 1;
        cin >> e[i].a;
    }
    sort(all(e),[&](const auto& a,const auto& b){
        return a.a<b.a;
    });
    vector<pii> seg;
    if (m == 1) {
        for (int i = 0; i < n - 1; ++i) {
            seg.pb({e[i].id, e[i+1].id});
        }
    } 
    else if (m == 0) {
        int curr = e[n-1].a;
        int req = e[n-2].a;
        int mini = curr - req;
        int total = 0;
        vi attk;
        vi chain;
        for (int i = n - 3; i >= 0; --i) {
            if (total + e[i].a < curr) {
                total += e[i].a;
                attk.pb(i);
            } else {
                chain.pb(i);
            }
        }
        if (total < mini) {
            print(-1);
        }
        sort(all(chain));
        
        if (!chain.empty()) {
            fr(i,sz(chain)-1) {
                seg.pb({e[chain[i]].id, e[chain[i+1]].id});
            }
            seg.pb({e[chain.back()].id, e[n-2].id});
        }
        for (auto& idx : attk) {
            seg.pb({e[idx].id, e[n-1].id});
        }
        seg.pb({e[n-2].id, e[n-1].id});
        
    } 
    else {
        if (n < 2 * m) {
            print(-1);
        }
        int xtra = n - 2 * m;
        for (int i = 0; i < xtra; ++i) {
            seg.pb({e[i].id, e[i+1].id});
        }
        for (int i = 0; i < m; ++i) {
            int dmg_idx = xtra + i;
            int taken = n - m + i;
            seg.pb({e[taken].id, e[dmg_idx].id});
        }
    }

    cout<<sz(seg)<<endl;;
    for(auto& [x,y]: seg) cout<<x<<" "<<y<<endl;
}
signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}