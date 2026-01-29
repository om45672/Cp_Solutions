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
struct SegTree{
    int n,k;
    vi seg;
    string s;
    SegTree(int k,string& inp){
        this->k = k;
        this->n = (1<<k);
        reverse(all(inp));
        this->s = " "+inp;
        seg.assign(2*n,1);
        for(int i=n-1;i>=1;--i) pull(i);
    }
    void pull(int node){
        if(node>=(1<<(k-1))){
            if(s[node]=='?') seg[node] = 2;
            else seg[node] = 1;
        }
        else{
            if(s[node]=='0') seg[node] = seg[2*node+1];
            else if(s[node]=='1') seg[node] = seg[2*node];
            else seg[node] =seg[2*node]+seg[2*node+1];
        }
    }
    void update(int p,int c){
        int total = (1<<k)-1;
        int idx = total-p+1;
        s[idx] = c;
        while(idx>0){
            pull(idx);
            idx>>=1;
        }
    }
};
// Main Function
void solve() {
    int k; cin>>k;
    string s; cin>>s;
    SegTree st(k,s);
    int q; cin>>q;
    while(q--){
        int p;
        char c; cin>>p>>c;
        st.update(p,c);
        cout<<st.seg[1]<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}