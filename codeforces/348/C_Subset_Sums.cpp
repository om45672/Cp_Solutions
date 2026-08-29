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
vi a;
// Main Function
void solve() {
    int n,m,q; cin>>n>>m>>q;
    a.resize(n+1);
    rep(i,1,n) cin>>a[i];
    vector<vi> S(m);
    vi heavy(m,-1);
    vi idx;
    int B = 350;
    fr(i,m){
        int k; cin>>k;
        S[i].resize(k);
        fr(j,k) cin>>S[i][j];
        if(k>=B){
            heavy[i] = sz(idx);
            idx.pb(i);
        }
    }
    int nh = sz(idx);
    vector<vi> intersect(m,vi(nh,0)); // ...magic
    vi add(nh,0),ans(nh,0);
    vi in_set(n+1,-1);
    fr(i,nh){
        int h = idx[i];
        for(auto& it: S[h]){
            in_set[it] = i;
            ans[i]+=a[it];
        }
        fr(j,m){
            for(auto& it: S[j]){
                if(in_set[it]==i) intersect[j][i]++;
            }
        }
    }
    auto _add = [&](int k,int x){
        if(heavy[k]!=-1){
            add[heavy[k]]+=x;
        }
        else{
            for(auto& it: S[k]) a[it]+=x;
            fr(i,nh) ans[i]+=intersect[k][i]*x;
        }
    };
    auto get_sum = [&](int k){
        int sum =0 ;
        if(heavy[k]!=-1){
            sum = ans[heavy[k]];
        } else{
            for(auto& it: S[k]) sum+=a[it];
        }
        fr(i,nh) sum+=intersect[k][i]*add[i];
        return sum;
    };
    fr(_,q){
        char ch; cin>>ch;
        if(ch=='+'){
            int k,x; cin>>k>>x; --k;
            _add(k,x);
        } else{
            int k; cin>>k; --k;
            cout<<get_sum(k)<<'\n';
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}