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

// Main Function
void solve() {
    int n; cin>>n;
    vi a(n+1),p1(n+1,0),p2(n+1,0);
    rep(i,1,n){
        cin>>a[i];
        p1[i] = p1[i-1]+(a[i]==1);
        p2[i] = p2[i-1]+(a[i]==2);
    }
    vector<pii> ans;
    auto chk = [&](int t)->int{
        int s1 = 0,s2=0;
        int curr = 0;
        int last = 0;
        while(curr<n){
            int t1 = p1[curr]+t;
            int t2 = p2[curr]+t;
            auto it1 = lower_bound(begin(p1)+curr+1,end(p1),t1)-begin(p1);
            auto it2 = lower_bound(begin(p2)+curr+1,end(p2),t2)-begin(p2);
            int nxt = min(it1,it2);
            if(nxt>n) return -1;
            if(it1<it2){
                s1++;
                last =1;
            }else{
                s2++;
                last = 2;
            }
            curr = nxt;
        }
        if(curr==n){
            if(last==1 and s1>s2) return s1;
            if(last==2 and s2>s1) return s2;
        }
        return -1;
    };
    rep(t,1,n){
        int s = chk(t);
        if(s!=-1) ans.pb({s,t});
    }
    sort(all(ans));
    cout<<sz(ans)<<endl;
    for(auto& [x,y]: ans) cout<<x<<" "<<y<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}