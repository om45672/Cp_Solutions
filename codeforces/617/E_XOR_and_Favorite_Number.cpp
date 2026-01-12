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
int block;
using T = tuple<int,int,int>;
bool cmp(const T& a,const T& b){
    int A = get<0>(a)/block,B = get<0>(b)/block;
    if(A!=B) return A<B;
    if(A&1) return get<1>(a)>get<1>(b);
    return get<1>(a)<get<1>(b);
}
// Main Function
void solve() {
    int n,m,k; cin>>n>>m>>k;
    block = sqrt(n);
    vi a(n);
    fr(i,n) cin>>a[i];
    vi pref(n+1,0);
    rep(i,1,n) pref[i] = pref[i-1]^a[i-1];
    vector<T> queries(m);
    fr(i,m){
        auto& [l,r,id] = queries[i];
        cin>>l>>r;
        --l; id = i;
    }
    int ans = 0;
    const int MAXN = 1<<20;
    vector<int> freq(MAXN+1,0);
    sort(all(queries),cmp);
    auto add = [&](int i)->void{
        ans+=freq[pref[i]^k];
        freq[pref[i]]++;
    };
    auto rm = [&](int i)->void{
        freq[pref[i]]--;
        ans-=freq[pref[i]^k];
    };
    int l = 0,r=-1;
    vi res(m,0);
    for(auto& [L,R,idx]: queries){
        while(l<L) rm(l++);
        while(r>R) rm(r--);
        while(l>L) add(--l);
        while(r<R) add(++r);
        res[idx] = ans;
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