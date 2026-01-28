#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
// #define int long long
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
struct Fenwick{
    int n; 
    vi bit;
    Fenwick(int n){
        this->n = n+1;
        bit.assign(this->n,0);
    }
    void add(int i,int v){
        for(;i<n;i+=i&-i) bit[i]+=v;
    }
    int sum(int i){
        int s = 0;
        for(;i>0;i-=i&-i) s+=bit[i];
        return s;
    }
};
// Main Function
void solve() {
    int n,q; cin>>n>>q;
    Fenwick ft(n);
    fr(i,n){
        int x;  cin>>x;
        ft.add(x,1);
    }
    while(q--){
        int k; cin>>k;
        if(k>0){
            ft.add(k,1);
            continue;
        }
        int low = 1,high = n;
        while(low<=high){
            int mid = (low+high)>>1;
            if(ft.sum(mid)>=-k) high = mid-1;
            else low = mid+1;
        }
        ft.add(low,-1);
    }   
    if(ft.sum(n)==0) print(0);
    int low = 1,high =n;
    while(low<=high){
        int mid = (low+high)>>1;
        if(ft.sum(mid)>0) high = mid-1;
        else low = mid+1;
    } 
    cout<<low<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}