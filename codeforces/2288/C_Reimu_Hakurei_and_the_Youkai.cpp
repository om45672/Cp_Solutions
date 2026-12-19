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
#define vf views::filter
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
    int n,x; cin>>n>>x;
    vi a(n); fr(i,n) cin>>a[i];
    if(n==1) print(0);
    sort(all(a));
    a.pop_back();
    int one_shot = 0,ans=0,sub=0;
    for(int i=0;i<n-1;++i){ // n nahi n-1 hai ( *__* )
        a[i]-=sub;
        if(a[i]<=x) one_shot++;
        else {
            while(one_shot){
                if(a[i]<=x) break;
                a[i]-=x;
                sub+=x;
                one_shot--;
            }
            if(a[i]>x){
                int times = (a[i]-1)/x;
                ans+=times;
                sub+=times*x;
                a[i]-=times*x;
            }
            one_shot+=(a[i]<=x);
        }
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}