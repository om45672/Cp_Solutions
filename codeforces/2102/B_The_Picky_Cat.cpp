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
    int n; 
    cin>>n;
    vi a(n);
    fr(i,n) cin>>a[i];
    int low = -abs(a[0]);
    int high = abs(a[0]);
    int down = 0,up=0;
    for(int i=1;i<n;++i){
        if(a[i]<low) down++;
        else if(a[i]>high) up++;
    }
    auto temp1 = a;
    temp1[0] = low;
    sort(all(temp1));
    for(int i=0;i<n;++i){
        if(temp1[i]==low){
            if(i<=(n/2)){
                if((i+up)>=(n/2)){
                    yes;
                    return ;
                }
            }
            if(i>=(n/2)){
                if((i-down)<=(n/2)){
                    yes;
                    return ;
                }
            }
        }
    }
    auto temp2 = a;
    temp2[0] = high;
    sort(all(temp2));
    for(int i=0;i<n;++i){
        if(temp2[i]==high){
            if(i<=(n/2)){
                if((i+up)>=(n/2)){
                    yes;
                    return ;
                }
            }
            if(i>=(n/2)){
                if((i-down)<=(n/2)){
                    yes;
                    return ;
                }
            }
        }
    }
    no;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}