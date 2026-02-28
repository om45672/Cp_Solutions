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
#define alice cout << "Alice\n"
#define bob cout << "Bob\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
const int MAXN = 1e6+5;
int spf[MAXN];
set<int> get(int x){
    set<int> st;
    while(x>1){
        st.insert(spf[x]);
        x/=spf[x];
    }
    return st;
}
// Main Function
void solve() {
   int n; cin>>n;
   vi a(n);
   fr(i,n) cin>>a[i];
    if(is_sorted(all(a))) print("Bob");
    fr(i,n){
        set<int> st = get(a[i]);
        if(sz(st)>1) print("Alice");
        a[i] = *st.begin();
    }
    if(is_sorted(all(a))) print("Bob");
    print("Alice");
}

signed main() {
    OmPatel();
    rep(i,1,MAXN-1) spf[i] = i;
    for(int i=2;i*i<MAXN;++i){
        if(spf[i]==i){
            for(int j=i*i;j<MAXN;j+=i){
                if(spf[j]==j) spf[j]=i;
            }
        }
    }
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}