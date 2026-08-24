#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
// Global
vector<ll> arr;
vi bits,freq;
// Main Function
void solve() {
    int n,m,p; cin>>n>>m>>p;
    string ss;
    fr(i,n){
        cin>>ss; arr.pb(stoll(ss,nullptr,2));
    }
    const int lim = (n+1)/2;
    int car = 0; string best(m,'0');
    fr(_,40){
        int r = rng()%n;
        bits.clear();
        fr(i,61) if((arr[r]>>i)&1) bits.pb(i);
        freq.assign(1<<sz(bits),0);
        for(auto& it: arr){
            int mask =0;
            for(int i=0;i<sz(bits);++i) if((it>>bits[i])&1) mask|=(1LL<<i);
            freq[mask]++;
        }
        fr(b,sz(bits)) per(mask,(1LL<<sz(bits))-1,0)
        if((mask>>b)&1) freq[mask^(1LL<<b)]+=freq[mask];
        for(int i=1;i<(1<<sz(bits));++i){
            if(freq[i]>=lim and __builtin_popcountll(i)>car){
                car = __builtin_popcountll(i);
                string res(m,'0');
                fr(j,sz(bits)) if((i>>j)&1) res[bits[j]] = '1';
                best = res;
            }
        }
    }
    reverse(all(best));
    print(best);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}