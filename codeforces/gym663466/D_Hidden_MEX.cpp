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
int ask(int l,int r){
    cout<<"? "<<l<<" "<<r<<endl;
    int x; cin>>x;
    return x;
}
// Main Function
void solve() {
    int n,k; cin>>n>>k;
    int ans = 0;
    if(!k){
        int curr=0;
        rep(i,1,n){
            if(ask(i,i)==1){
                 ans+=curr*(curr+1)/2;
                curr=0;
            }
            else curr++;
        }
        ans+=curr*(curr+1)/2;
        cout<<"! "<<ans<<endl;
        return ;
    }
    int j=1,curr=1;
    rep(i,1,n){
        if(j<i) j=i;
        if(curr<i) curr =i;
        int res = -1;
        while(j<=n){
            res = ask(i,j);
            if(res>=k) break;
            ++j;
        }
        if(j>n) break;
        if(res>k) continue;
        if(curr<j) curr = j;
        int res2 = -1;
        while(curr<=n){
            res2=ask(i,curr);
            if(res2>k) break;
            ++curr;
        }
        ans+=(curr-j);
    }
    cout<<"! "<<ans<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}