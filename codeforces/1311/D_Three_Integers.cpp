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
const int MAX = 30000;
vi divs[MAX + 1];
void pre(){
    for (int d = 1; d <= MAX;++d){
        for (int x = d; x <= MAX;x+=d){
            divs[x].pb(d);
        }
    }
}
pii get(int a,int b,int c){
    int bc = min(c % b, b - (c % b));
    int ab = INF;
    auto &v = divs[b];
    auto it = lower_bound(all(v), a);
    if(it!=v.end())
        ab = min(ab, abs(*it - a));
    if(it!=v.begin()){
        --it;
        ab = min(ab, abs(*it - a));
    }
    return {ab, bc};
}
// Main Function
void solve() {
    int a, b, c;
    cin >> a >> b >> c;
    int ans = LINF;
    vi res(3);
    fr(dx,10000){
        int curr = dx;
        for(auto& num: {b-dx,b+dx}){
            if(num<=0)
                continue;
            auto [ab, bc] = get(a, num, c);
            if((curr+ab+bc)<ans){
                ans = curr + ab+bc;
                res[1] = num;
                if((num%(a+ab))==0)
                    res[0] = a + ab;
                else
                    res[0] = a - ab;
                
                if((c+bc)%num==0)
                    res[2] = c + bc;
                else
                    res[2] = c - bc;
            }
        }
    }
    cout << ans << '\n';
    cout << res[0] << " " << res[1] << " " << res[2] << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    pre();
    while (_-- > 0) solve();
    return 0;
}