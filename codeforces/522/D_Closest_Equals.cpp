#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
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
const int mod = 998244353;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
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

// Main Function
void solve() {
    int n, q;
    cin >> n >> q;
    vi a(n);
    fr(i, n) cin >> a[i];
    auto temp = a;
    sort(all(temp));
    temp.erase(unique(all(temp)), end(temp));
    fr(i, n) a[i] = lower_bound(all(temp), a[i]) - begin(temp);
    int m = sz(temp);
    vi pre(n, -1), nxt(n, n);
    vi last(m, -1);
    fr(i,n){
        if(last[a[i]]!=-1)
            pre[i] = last[a[i]];
        last[a[i]] = i;
    }
    fill(all(last), -1);
    per(i,n-1,0){
        if(last[a[i]]!=-1)
            nxt[i] = last[a[i]];
        last[a[i]] = i;
    }
    int b = sqrt(n) + 1;
    int num = (n + b - 1) / b;
    vector<vi> ans(num, vi(num, LINF));
    fr(i,num){
        int L = i * b;
        int curr = LINF;
        rep(j,L,n-1){
            if(pre[j]>=L)
                curr = min(curr, j - pre[j]);
            int br = j / b;
            ans[i][br] = curr;
        }
    }
    while(q--){
        int l, r;
        cin >> l >> r;
        --l, --r;
        int bl = l / b, br = r / b;
        int res = LINF;
        if(bl==br){
            rep(i,l,r){
                if(pre[i]>=l)
                    res = min(res, i - pre[i]);
                if(nxt[i]<=r)
                    res = min(res, nxt[i] - i);
            }
        } else{
            if(bl+1<=br-1)
                res = ans[bl + 1][br - 1];
            for (int i = l; i < min(r+1,(bl + 1) * b);++i){
                if(nxt[i]<=r)
                    res = min(res, nxt[i] - i);
            }
            for (int i = br * b; i <= r;++i){
                if(pre[i]>=l)
                    res = min(res, i - pre[i]);
            }
        }
        cout <<( res == LINF ? -1 : res )<< '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}