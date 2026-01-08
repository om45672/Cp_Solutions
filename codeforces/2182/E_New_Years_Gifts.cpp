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
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
using T = tuple<int,int,int>;
// Main Function
void solve() {
    int n,m,k; cin>>n>>m>>k;
    vi a(m);
    fr(i,m) cin>>a[i];
    sort(all(a));
    multiset<int> st;
    /*
        <=> for every friend i want to satisfy i can either give 
            z-y out of my rem coins or  lower_bound(all(a),x) worth
            of beauty 
        <=> so for every friend i have 3 options 
            i.) Dont make him happy
            ii.) if rem>=(z-y) give him money
            iii.) if some gift exits such that beauty(a[i])>=x give it 
        <=> the problem is just simplified to => i have rem coins i can 
            either make a friend happy by giving him some coins or one of 
            the m gifts greater than his expectation
        <=> should i first try to make happy the friend which have low 
            worth but need high amount of money 
    */
    vector<vi> b(m+1);
    fr(i,n){
        int x,y,z; cin>>x>>y>>z;
        k-=y;
        int idx = lower_bound(all(a),x)-begin(a);
        b[idx].pb(z-y);
    }
    int ans = 0;
    fr(i,m+1){
        for(auto& it: b[i]) st.insert(it);
        if(i<m and !st.empty()){
            auto o = prev(st.end());
            ans++;
            st.erase(o);
        }
    }
    for(auto& it: st){
        if(k>=it) k-=it,ans++;
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}