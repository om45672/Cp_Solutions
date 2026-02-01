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
    int n; 
    vi seg;
    SegTree(int n){
        this->n = n+1;
        seg.assign(4*this->n,0);
    }
    void update(int node,int l,int r,int pos,int val){
        if(l==r){
            seg[node] = max(seg[node],val);
            return ;
        }
        int mid = (l+r)>>1;
        if(pos<=mid) update(2*node,l,mid,pos,val);
        else update(2*node+1,mid+1,r,pos,val);
        seg[node] = max(seg[2*node],seg[2*node+1]);
    }
    int query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return 0;
        if(l>=ql and r<=qr) return seg[node];
        int mid = (l+r)>>1;
        return max(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
};
int n; 
vector<array<int,3>> arr;
// Main Function
void solve() {
    cin>>n;
    arr.resize(n);
    vi temp;
    for(auto& it: arr) cin>>it[0]>>it[1]>>it[2],temp.pb(it[0]),temp.pb(it[1]);
    sort(all(arr),[&](const auto& x,const auto& y){
        if(x[1]==y[1]) return x[0]<y[0];
        return x[1]<y[1];
    });
    sort(all(temp));
    temp.erase(unique(all(temp)),end(temp));
    auto getID = [&](int x){
        return lower_bound(all(temp),x)-begin(temp);
    };
    int ans = 0;
    int M = sz(temp);
    SegTree st(M);
    fr(i,n){
        int a = getID(arr[i][0]);
        int b = getID(arr[i][1]);
        int h = arr[i][2];
        int best = st.query(1,0,M-1,a+1,b);
        int curr = h+best;
        st.update(1,0,M-1,b,curr);
        ans = max(ans,curr);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}