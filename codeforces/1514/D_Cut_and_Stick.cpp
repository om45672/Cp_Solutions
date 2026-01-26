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
inline long long hilbertOrder(int x, int y, int pw = 21, int rot = 0) {
    if (pw == 0) return 0;

    int h = 1 << (pw - 1);
    int seg;

    if (x < h) {
        seg = (y < h ? 0 : 3);
    } else {
        seg = (y < h ? 1 : 2);
    }

    seg = (seg + rot) & 3;

    static const int rotateDelta[4] = {3, 0, 0, 1};
    int nrot = (rot + rotateDelta[seg]) & 3;

    int nx = x & (x ^ h);
    int ny = y & (y ^ h);

    long long sub = hilbertOrder(nx, ny, pw - 1, nrot);
    long long add = (long long)seg << (2 * pw - 2);

    if (seg == 1 || seg == 2)
        return add + sub;
    else
        return add + ((1LL << (2 * pw - 2)) - sub - 1);
}
struct S{
    int l,r,id,ord;
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vi a(n);
    fr(i,n) cin>>a[i];
    vector<S> q(m);
    fr(i,m){
        int l,r; cin>>l>>r;
        --l,--r;
        q[i] = {l,r,i,hilbertOrder(l,r)};
    }
    sort(all(q),[&](const auto& x,const auto& y){
        return x.ord<y.ord;
    }); 
    int mx=0;
    int freq[n+1] = {0},cnt[n+1]={0};
    auto add = [&](int idx){
        int x = a[idx];
        int f = freq[a[idx]];
        if(f>0) cnt[f]--;
        freq[x]++;
        cnt[freq[x]]++;
        mx = max(mx,freq[x]);
    };
    auto rm = [&](int idx){
        int x = a[idx];
        int f = freq[a[idx]];
        if(f>0) cnt[f]--;
        freq[x]--;
        if(freq[x]>0) cnt[freq[x]]++;
        while(mx>0 and cnt[mx]==0) mx--;
    };
    int L = 0,R=-1;
    vi res(m,0);
    fr(i,m){
        int l = q[i].l,r=q[i].r;
        while(L>l) add(--L);
        while(R<r) add(++R);
        while(L<l) rm(L++);
        while(R>r) rm(R--);
        res[q[i].id] = max(1LL,2*mx-(r-l+1));
    }   
    for(auto& it: res) cout<<it<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}