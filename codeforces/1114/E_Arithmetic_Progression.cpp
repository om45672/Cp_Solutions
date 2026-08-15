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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
// Global
int ask(char ch, int x){
    cout<<ch<<" "<<x<<endl;
    int ans; cin>>ans; return ans;
}
// Main Function
void solve() {
    int n; cin>>n;
    int low = 0,high = (int)1e9;
    int ans = -1;
    int rem = 60;
    while(low<=high){
        int mid = (low+high)>>1;
        if(ask('>',mid)){
            low = mid+1;
        } else{
            ans = mid;
            high = mid-1;
        };
        rem--;
    }
    vi arr(n); iota(all(arr),0);
    shuffle(all(arr),rng);
    arr.resize(rem);
    vi vals;
    for(auto& it: arr){
        vals.pb(ask('?',it+1));
    }
    sort(all(vals));
    int gc =0;
    for(int i=1;i<sz(vals);++i) gc = gcd(gc,vals[i]-vals[i-1]);
    int l = ans-((n-1)*gc);
    cout<<"! "<<l<<" "<<gc<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}