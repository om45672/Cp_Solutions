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
#define pr(k, c) cout << "A " << k << " " << c << endl;
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
int n;
int insert(int x){
    cout << "I " << x << endl;
    int val;
    cin >> val;
    return val;
}
int query(int x){
    cout << "Q " << x << endl;
    int val;
    cin >> val;
    return val;
}
// Main Function
void solve() {
    cin >> n;
    cout << 0 << endl;
    int size = insert(0);
    if(size==1){
        int ans = 0;
        int prev = 1;
        fr(i,n){
            int curr = insert(1LL << i);
            if(curr>prev){
                ans |= (1LL << i);
                prev = curr;
            }
        }
        pr(1, ans);
    } else{
        int ans = 0;
        per(i,n-1,0){
            int curr = ans | (1LL << i);
            int cnt = query(curr);
            if(cnt)
                ans |= (1LL << i);
        }
        int k = -1;
        if(ans&(ans-1)){
            int lb = ans & -ans;
            int curr_size = insert(lb);
            if(curr_size==2)
                k = 2;
            else
                k = 3;
        } else{
            int nb = (ans == 1) ? 1 + ans : 1;
            int curr = ans | nb;
            insert(curr);
            int cnt = query(curr);
            if(cnt)
                k = 2;
            else
                k = 3;
        }
        pr(k, ans);
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}