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
using T = tuple<int,int,int>; // l,r,id
bool cmp(const T& a,const T& b){
    int A = get<0>(a)/block;
    int B = get<0>(b)/block;
    if(A!=B) return A<B;
    if(A&1) return get<1>(a)>get<1>(b);
    return  get<1>(a)<get<1>(b);
};
// Main Function
void solve() {
    int n; cin>>n;
    block = sqrt(2*n);
    vi arr(2*n+1);
    vector<int> ans(n,0);
    vector<T> q;
    vector<pii> a(2*n+1,{-1,-1});
    rep(i,1,2*n){
        cin>>arr[i];
        int x = arr[i];
        if(a[x].ff==-1) a[x].ff = i;
        a[x].ss = i;
    }
    for(int i=1;i<=n;++i){
        q.pb({a[i].ff,a[i].ss,i});
    }
    sort(all(q),cmp);
    vector<int> freq(n+1,0);
    int curr = 0;
    auto add = [&](int idx){
        int &f = freq[arr[idx]];
        if(!f) curr++;
        else if(f==1) curr--;
        f++;
    };
    auto remove = [&](int idx){
        int &f = freq[arr[idx]];
        if(f==1) curr--;
        else if(f==2) curr++;
        f--;
    };
    int l = 1,r=0;
    fr(i,sz(q)){
        auto [L,R,id] =  q[i];
        while(l>L) add(--l);
        while(r<R) add(++r);
        while(l<L) remove(l++);
        while(r>R) remove(r--);
        ans[id-1] = curr;
    }
    for(auto& it: ans) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}