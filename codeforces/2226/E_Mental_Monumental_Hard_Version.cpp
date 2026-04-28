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
const int mod = 998244353;
const int INF = 1e9;
const ll LINF = 1e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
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
const int N = 2e5 + 5;
const int M = 1e6 + 5;
struct SegTree{
    vi seg, lazy;
    SegTree(){
        seg.assign(4 * N, 0), lazy.assign(4 * N, 0);
    }
    void build(int node,int l,int r){
        seg[node] = lazy[node] = 0;
        if(l==r)
            return;
        int mid = (l + r) >> 1;
        build(2 * node, l, mid);
        build(2 * node+1, mid + 1, r); // template he laga lena chaiye tha lol...
    }
    void update(int node,int l,int r,int ql,int qr,int val){
        if(l>qr or r<ql)
            return;
        if(l>=ql and r<=qr){
            seg[node] += val;
            lazy[node] += val;
            return;
        }
        int mid = (l + r) >> 1;
        update(2 * node, l, mid, ql, qr, val);
        update(2 * node + 1, mid + 1, r, ql, qr,val);
        seg[node] = min(seg[2 * node], seg[2 * node + 1]) + lazy[node];
    }
} st;
bool vis[M];
// Main Function
void solve() {
    int n;
    cin >> n;
    vi used;
    vi a(n);
    fr(i, n) cin >> a[i];
    st.build(1, 0, n);
    int mex = 0;
    fr(i,n){
        if(!vis[a[i]]){
            vis[a[i]] = 1;
            used.pb(a[i]);
            if(a[i]<mex){
                st.update(1, 0, n, 0, a[i], 1);
            } else{
                int add = a[i] == 0 ? 0 : (a[i] - 1) / 2;
                add = min(add, n);
                st.update(1, 0, n, 0, add, 1);
            }
        } else{
            int add = a[i] == 0 ? 0 : (a[i] - 1) / 2;
            add = min(add, n);
            st.update(1, 0, n, 0, add, 1);
        }
        while(1){
            if(vis[mex]){
                int add = mex == 0 ? 0 : (mex - 1) / 2;
                add = min(add, n);
                st.update(1, 0, n, 0, add, -1);
            } else{
                st.update(1, 0, n, 0, mex, -1);
            }
            if(st.seg[1]>=0)
                mex++;
            else{
                if(vis[mex]){
                    int add = mex == 0 ? 0 : (mex - 1) / 2;
                    add = min(add, n);
                    st.update(1, 0, n, 0, add, 1);
                } else{
                    st.update(1, 0, n, 0, mex, 1);
                }
                break;
            }
        }
        cout << mex << " ";
    }
    cout << endl;
    for(auto& it: used)
        vis[it] = false;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}