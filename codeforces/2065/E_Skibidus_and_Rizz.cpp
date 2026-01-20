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
int get_sum(string& res){
    int maxi = 0;
    int curr1=0,curr2 = 0;
    for(auto& it: res){
        if(it=='1') curr1++,curr2--;
        else curr1--,curr2++;
        curr1 = max(curr1,0LL);
        curr2 = max(curr2,0LL);
        maxi = max({maxi,curr1,curr2});
    }
    return maxi;
}

// Main Function
void solve() {
    int n,m,k; cin>>n>>m>>k;
    if(abs(n-m)>k or k>max(n,m)){
        print(-1);
    }
    string res = "";
    if(m>=n){
        fr(i,k) res+='1',m--;
        while(n or m ){
            if(n) res+='0',--n;
            if(m) res+='1',--m;
        }
    }
    else{
        fr(i,k) res+='0',n--;
        while(n or m){
            if(m) res+='1',--m;
            if(n) res+='0',--n;
        }
    }
    if(get_sum(res)!=k){
        print(-1);
    }
    cout<<res<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}