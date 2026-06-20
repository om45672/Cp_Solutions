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
int n;
vi a;
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    fr(i, n){
        cin >> a[i];
    }
    auto get_inc = [&](int l,int r)->int{
        if(l<0 or l>=n or r<0 or r>=n or l>r)
            return 0LL;
        int ans = 0;
        int maxi = LINF;
        for (int i = r; i >= l;--i){
            maxi = min(maxi, a[i]);
            ans += maxi;
        }
        return ans;
    };
    auto get_dec = [&](int l,int r)->int{
        if(l<0 or l>=n or r<0 or r>=n or l>r)
            return 0LL;
        int ans = a[l];
        int mini = a[l];
        for(int i=l+1;i<=r;++i){
            mini = min(mini, a[i]);
            ans += mini;
        }
        return ans;
    };
    int res = 0,maxiid=-1;

    fr(i,n){
        // inc till i
        // dec from i+1 to n-1
        int curr = get_inc(0, i) + get_dec(i + 1, n - 1);
        if(curr>res){
            res = curr;
            maxiid = i;
        }
    }
    vi arr;
    int maxi = LINF;
    for(int i=maxiid;i>=0;--i){
        maxi = min(maxi, a[i]);
        arr.pb(maxi);
    }
    reverse(all(arr));
    for(auto& it: arr)
        cout << it << " "; 
    int mini = LINF;
    for (int i = maxiid + 1; i < n;++i){
        mini = min(mini, a[i]);
        cout << mini << " ";
    }
    cout << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}