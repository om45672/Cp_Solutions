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
#define mp make_pair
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
void solve(){
    int n,x; cin>>n>>x;
    vi a(n);
    fr(i,n) cin>>a[i];
    int ans = 1;
    set<int> st; st.insert(1);
    fr(i,n){
        if(x%a[i]!=0) continue;
        vi add;
        bool found = 0;
        for(auto& it: st){
            int prod = it*a[i];
            if(prod>x) continue;
            if(x%prod==0){
                add.pb(prod);
                found|=(x==prod);
            }
        }
        for(auto& it: add) st.insert(it);
        if(found){
            ans++;
            st.clear();
            st.insert(1);
            st.insert(a[i]);
        }
    }
    cout<<ans<<endl;
}


signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}