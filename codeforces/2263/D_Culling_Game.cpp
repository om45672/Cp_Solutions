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
const int B = 450;
struct Block{
    int sum = 0,last_sum=0,groups=0;
    vi absorb,g_first,g_sum;
    void build(int L,int R,const vi& a,const vector<bool>& active){
        g_first.clear();
        g_sum.clear();
        int curr_first=-1,curr_sum=0;
        rep(i,L,R){
            if(!active[i]) continue;
            auto x = a[i];
            if(curr_sum==0){
                curr_first = x;
                curr_sum = x;
            } else if(curr_sum>=x){
                curr_sum+=x;
            } else{
                g_first.pb(curr_first);
                g_sum.pb(curr_sum);
                curr_first = x;
                curr_sum = x;
            }
        }
        if(curr_sum) g_first.pb(curr_first),g_sum.pb(curr_sum);
        groups = sz(g_first);
        if(groups==0){
            sum = 0;
            absorb.clear();
            return ;
        }
        absorb.resize(groups);
        int pref =0;
        for(int i=0;i<groups;++i){
            int req = g_first[i]-pref;
            absorb[i] = (i==0)?req:max(absorb[i-1],req);
            pref+=g_sum[i];
        }
        sum = pref;
        last_sum = g_sum.back();
    }
};
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n+1); fr(i,n) cin>>a[i+1];
    vi p(n); fr(i,n) cin>>p[i];
    const int num = (n+B-1)/B;
    vector<Block> blocks(num);
    vector<bool> active(n+1,1);
    fr(b,num){
        int L = b*B+1,R=min(n,L+B-1);
        blocks[b].build(L,R,a,active);
    }
    fr(i,n){
        int sum =0;
        int ans = 0;
        fr(b,num){
            if(blocks[b].groups==0) continue;
            if(sum>=blocks[b].absorb.back()){
                sum+=blocks[b].sum;
            } else{
                int idx = upper_bound(all(blocks[b].absorb),sum)-begin(blocks[b].absorb);
                ans+=blocks[b].groups-idx;
                sum = blocks[b].last_sum;
            }
        }
        cout<<max(0LL,ans-1)<<" ";
        active[p[i]] = 0;
        int b = (p[i]-1)/B;
        int L = b*B+1,R=min(n,L+B-1);
        blocks[b].build(L,R,a,active);
    }
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}