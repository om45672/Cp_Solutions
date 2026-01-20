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
    int cnt[26];
    int lazy;
    Node(){
        memset(cnt,0,sizeof cnt);
        lazy = -1;
    }
};
int n,q; 
string s;
vector<Node> seg;

Node merge(const Node &L, const Node &R){
    Node res;
    fr(i,26) res.cnt[i] = L.cnt[i]+R.cnt[i];
    return res;
}
void apply(int node,int l,int r,int c){
    memset(seg[node].cnt,0,sizeof seg[node].cnt);
    seg[node].cnt[c] = (r-l+1);
    seg[node].lazy = c;
}
void push(int node,int l,int r){
    if(seg[node].lazy==-1 or l==r) return;
    int mid = (l+r)>>1;
    apply(2*node,l,mid,seg[node].lazy);
    apply(2*node+1,mid+1,r,seg[node].lazy);
    seg[node].lazy = -1;
}
void build(int node,int l,int r){
    if(l==r){
        seg[node].cnt[s[l-1]-'a'] = 1;
        return ;
    }
    int mid = (l+r)>>1;
    build(2*node,l,mid);
    build(2*node+1,mid+1,r);
    seg[node] = merge(seg[2*node],seg[2*node+1]);
}
Node query(int node,int l,int r,int ql,int qr){
    if(l>qr or r<ql) return Node();
    if(l>=ql and r<=qr) return seg[node];
    push(node,l,r);
    int mid = (l+r)>>1;
    return merge(query(2*node,l,mid,ql,qr),query(2*node+1,mid+1,r,ql,qr));
}
void update(int node,int l,int r,int ql,int qr,int c){
    if(l>qr or r<ql) return ;
    if(l>=ql and r<=qr){
        apply(node,l,r,c);
        return ;
    }
    push(node,l,r);
    int mid = (l+r)>>1;
    update(2*node,l,mid,ql,qr,c);
    update(2*node+1,mid+1,r,ql,qr,c);
    seg[node] = merge(seg[2*node],seg[2*node+1]);
}
void collect(int node,int l,int r,string& res){
    if(l==r){
        fr(i,26)
            if(seg[node].cnt[i]){
                res[l-1] = char('a'+i);
                break;
            }
        return ;
    }
    push(node,l,r);
    int mid = (l+r)>>1;
    collect(2*node,l,mid,res);
    collect(2*node+1,mid+1,r,res);
}
// Main Function
void solve() {
    cin>>n>>q;
    cin>>s;
    seg.resize(4*n+5);
    build(1,1,n);
    while(q--){
        int l,r,k;
        cin>>l>>r>>k;
        Node cur = query(1,1,n,l,r);
        int pos = l;
        if(k==1){
            fr(i,26){
                if(cur.cnt[i]){
                    update(1,1,n,pos,pos+cur.cnt[i]-1,i);
                    pos+=cur.cnt[i];
                }
            }
        }
        else{
            per(i,25,0){
                if(cur.cnt[i]){
                    update(1,1,n,pos,pos+cur.cnt[i]-1,i);
                    pos+=cur.cnt[i];
                }
            }
        }
    }
    string res = s;
    collect(1,1,n,res);
    print(res);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}