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

// Main Function
void solve() {
    int n,m,k; 
    cin>>n>>m>>k;
    vi a(n),b(m);
    fr(i,n) cin>>a[i];
    fr(i,m) cin>>b[i];
    string s; cin>>s;
    sort(all(a));
    sort(all(b)); 
    vector<vi> r(k+5),l(k+5);
    fr(i,n){
        int pos = a[i];
        auto it = lower_bound(all(b),pos);
        if(it!=b.end()){
            int dist = *it-pos;
            if(dist<=k) r[dist].pb(i);
        }
        if(it!=b.begin()){
            it--;
            int dist = pos-*it;
            if(dist<=k) l[dist].pb(i);
        }
    }
    vi ans(n,0);
    int alive = n;
    int curr = 0,mini=0,maxi=0;
    for(auto& it: s){
        if(it=='L') curr--;
        else curr++;
        if(curr>maxi){
            maxi = curr;
            if(maxi<=k){
                for(auto& idx: r[maxi]){
                    if(!ans[idx]){
                        ans[idx] = 1;
                        alive--;
                    }
                }
            }
        }
        else if(curr<mini){
            mini = curr;
            int dist = -mini;
            if(dist<=k){
                for(auto& idx: l[dist]){
                    if(!ans[idx]){
                        ans[idx] = 1;
                        alive--;
                    }
                }
            }
        }
        cout<<alive<<" ";
    }
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}