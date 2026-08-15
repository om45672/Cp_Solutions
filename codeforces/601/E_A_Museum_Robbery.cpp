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
#define vf views::filter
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
const int QMAX = 30005;
const int IMAX = 40005;
const int P = (int)1e7+19;
int val[IMAX],wt[IMAX],L[IMAX],R[IMAX],is_qry[QMAX];
vi seg[4*QMAX];

void add(int node,int l,int r,int ql,int qr,int idx){
    if(l>qr or r<ql) return ;
    if(l>=ql and r<=qr){
        seg[node].pb(idx);
        return ;
    }
    int mid = (l+r)>>1;
    add(2*node,l,mid,ql,qr,idx);
    add(2*node+1,mid+1,r,ql,qr,idx);
}
int n,k,q;
void dfs(int node,int l,int r,vi dp){ // no ref of dp so auto rollbck , damm...
    for(auto& idx: seg[node]){
        int w = wt[idx];
        int v = val[idx];
        for(int j=k;j>=w;--j){
            if(dp[j-w]+v>dp[j]) dp[j] = dp[j-w]+v;
        }
    }
    if(l==r){
        if(is_qry[l]){
            int hval =0,p_pow=1,curr=0;
            rep(m,1,k){
                curr = max(curr,dp[m]);
                hval = (hval+(curr%MOD)*p_pow)%MOD;
                p_pow = (p_pow*P)%MOD;
            }
            cout<<hval<<endl;
        }
        return ;
    }
    int mid = (l+r)>>1;
    dfs(2*node,l,mid,dp);
    dfs(2*node+1,mid+1,r,dp);
}
// Main Function
void solve() {
    cin>>n>>k;
    rep(i,1,n) cin>>val[i]>>wt[i],L[i] = 1,R[i] = -1;
    cin>>q;
    int cnt = n;
    rep(t,1,q){
        int type; cin>>type;
        if(type==1){
            cnt++;
            cin>>val[cnt]>>wt[cnt];
            L[cnt] = t;
            R[cnt] = -1;
        } else if(type==2){
            int x; cin>>x;
            R[x] = t-1;
        } else if(type==3) is_qry[t] = 1;
    }
    rep(i,1,cnt){
        if(R[i]==-1) R[i] = q;
        if(L[i]<=R[i]) add(1,1,q,L[i],R[i],i);
    }
    vi dp(k+1,0);
    if(q) dfs(1,1,q,dp);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}