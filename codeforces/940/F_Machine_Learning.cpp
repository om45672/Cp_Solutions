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
inline uint64_t Morton3D(int x, int y, int id) {
    uint64_t ans = 0;
    per(i,17,0){
        ans = (ans<<3) |
            (((x>>i)&1)<<2) |
            (((y>>i)&1)<<1) |
            ((id>>i)&1);
    }
    return ans;
}
struct Q{
    int l,r,t,id,ord;
    void calc(){
        ord = Morton3D(l,r,t);
    }
    bool operator<(const Q& other) const {
        return ord<other.ord;
    }
};
struct U{
    int p,old_val,new_val;
};
const int N = 100'005;
int freq[2*N],cnt[2*N];
// Main Function
void solve() {
    int n,q; cin>>n>>q;
    vi a(n+1),orig(n+1);
    rep(i,1,n) cin>>a[i],orig[i] = a[i];
    auto tt = vi(begin(a)+1,end(a));
    vector<Q> queries;
    vector<U> updates;
    int time_cnt = 0,q_cnt=0;
    fr(i,q){
        int t,l,r; cin>>t>>l>>r;
        if(t==1) queries.pb({l,r,time_cnt,q_cnt++,0});
        else {
            updates.pb({l,orig[l],r});
            orig[l] = r;
            tt.pb(r);
            time_cnt++;
        }
    }
    sort(all(tt)); 
    tt.erase(unique(all(tt)),end(tt));
    rep(i,1,n) a[i] = lower_bound(all(tt),a[i])-begin(tt)+1;
    for(auto& u: updates){
        u.old_val = lower_bound(all(tt),u.old_val)-begin(tt)+1;
        u.new_val = lower_bound(all(tt),u.new_val)-begin(tt)+1;
    }
    for(auto& qq: queries) qq.calc();
    sort(all(queries));
    int L =1,R=0,T=0;
    auto add = [&](int idx){
        int val = a[idx];
        cnt[freq[val]]--;
        freq[val]++;
        cnt[freq[val]]++;
    };
    auto rm = [&](int idx){
        int val = a[idx];
        cnt[freq[val]]--;
        cnt[--freq[val]]++;
    };
    auto apply = [&](int t_idx,int dir){
        int p = updates[t_idx-1].p;
        int tar = (dir==1)?updates[t_idx-1].new_val:updates[t_idx-1].old_val;
        if(L<=p and p<=R){
            rm(p);
            a[p] = tar;
            add(p);
        } else a[p] = tar;
    };
    vi ans(q_cnt);
    for(const auto& q: queries){
        while(T<q.t) apply(++T,1);
        while(T>q.t) apply(T--,-1);
        while(L>q.l) add(--L);
        while(R<q.r) add(++R);
        while(L<q.l) rm(L++);
        while(R>q.r) rm(R--);
        int mex = 1;
        while(cnt[mex]) ++mex;
        ans[q.id] = mex;
    }
    fr(i,q_cnt) cout<<ans[i]<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}