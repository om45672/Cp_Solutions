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
/*
    extact all possible profit using pq and greedy.
    then just brute force to check the max height;
*/
// Main Function
void solve() {
    int n,x; cin>>n>>x;
    vector<vi> a(n),b(n);
    vi idx(n,-1); // idx covered till now
    priority_queue<array<int,4>,vector<array<int,4>>,greater<>> pq; // min need,profit, i,j
    fr(i,n){
        int m; cin>>m;
        a[i].resize(m);
        b[i].resize(m);
        fr(j,m) cin>>a[i][j];
        fr(j,m) cin>>b[i][j];
        int maxi = 0,curr=0;
        fr(j,m){
            maxi = max(maxi,a[i][j]-curr);
            curr+=b[i][j]-a[i][j];
            if(curr>=0){
                pq.push({maxi,curr,i,j});
                break;
            }
        }
    }
    while(!pq.empty()){
        auto [min_need,prof,row,col] = pq.top(); pq.pop();
        if(x<min_need) break;
        x+=prof;
        idx[row] = col;
        int maxi =0,curr=0;
        for(int j = col+1;j<sz(a[row]);++j){
            maxi = max(maxi,a[row][j]-curr);
            curr+=b[row][j]-a[row][j];
            if(curr>=0){
                pq.push({maxi,curr,row,j});
                break; // dumb
            }
        }
    }
    int ans = -1,ans_idx=-1;
    fr(i,n){
        int curr = x;
        int res = -1;
        for(int j=idx[i]+1;j<sz(a[i]);++j){
            if(curr>=a[i][j]){
                curr-=a[i][j];
                curr+=b[i][j];
            } else{
               res = j; break;
            }
        }
        if(res ==-1) res = sz(a[i]);
        if(res>ans){
            ans = res;
            ans_idx = i+1;
        }
    }
    cout<<ans<<" "<<ans_idx<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}