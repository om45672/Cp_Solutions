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
struct Node{
    int val,idx;
};
Node merge(Node a,Node b){
    if(a.val>b.val) return a;
    return b;
}
struct SegTree{
    int n; 
    vector<Node> seg,lazy;
    SegTree(int n): n(n){
        seg.assign(4*n,{0,0});
        lazy.assign(4*n,{0,0});
    }
    void push(int node){
        if(lazy[node].val){
            for(auto& c: {2*node,2*node+1}){
                seg[c] = merge(seg[c],lazy[node]);
                lazy[c] = merge(lazy[c],lazy[node]);
            }
        }
        lazy[node] = {0,0};
    }
    void update(int node,int l,int r,int ql,int qr,Node val){
        if(l>qr or r<ql) return ;
        if(l>=ql and r<=qr){
            seg[node] = merge(seg[node],val);
            lazy[node] = merge(lazy[node],val);
            return; 
        }
        push(node);
        int mid = (l+r)>>1;
        update(2*node,l,mid,ql,qr,val);
        update(2*node+1,mid+1,r,ql,qr,val);
        seg[node] = merge(seg[2*node],seg[2*node+1]);
    }
    Node query(int node,int l,int r,int ql,int qr){
        if(l>qr or r<ql) return {0,0};
        if(l>=ql and r<=qr) return seg[node];
        push(node);
        int mid = (l+r)>>1;
        return merge(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
    }
    void update(int l,int r, Node val){
        update(1,1,n,l,r,val);
    }
    Node query(int l,int r){
        return query(1,1,n,l,r);
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vector<vector<pii>> rows(n+1);
    vi coords;
    fr(i,m){
        int j,l,r; cin>>j>>l>>r;
        rows[j].pb({l,r});
        coords.pb(l);
        coords.pb(r+1);
    }
    rep(i,1,n){
        auto& v = rows[i];
        if(v.empty()) continue;
        sort(all(v));
        vector<pii> merged;
        for(auto& [l,r]: v){
            if(merged.empty() or merged.back().ss<l-1){
                merged.pb({l,r});
            }
            else merged.back().ss = max(merged.back().ss,r);
        }
        v.swap(merged);
    }
    sort(all(coords));
    coords.erase(unique(all(coords)),end(coords));
    auto get = [&](int x){
        return lower_bound(all(coords),x)-begin(coords);
    };
    int K = coords.size();
    SegTree st(K);
    vi dp(n+1,0),par(n+1,0);
    int maxi = 0,row = 0;
    rep(i,1,n){
        Node best = {0,0};
        for(auto& [l,r]: rows[i]){
            int cl = get(l);
            int cr = get(r+1)-1;
            best = merge(best,st.query(cl,cr));
        }
        dp[i] = best.val+1;
        par[i] = best.idx;
        if(dp[i]>maxi){
            maxi = dp[i];
            row = i;
        }
        for(auto& [l,r]: rows[i]){
            int cl = get(l);
            int cr = get(r+1)-1;
            st.update(cl,cr,{dp[i],i});
        }
    }
    vi keep(n+1,0);
    int curr = row;
    while(curr){
        keep[curr] = 1;
        curr = par[curr];
    }
    cout<<n-maxi<<endl;
    rep(i,1,n) if(!keep[i]) cout<<i<<" ";
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}