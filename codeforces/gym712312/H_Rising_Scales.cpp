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
// qudrangle satisfy he nahi kr rha aur dnc. 
// Overcomplicated krne ki aadat bc.......
int n,k; 
vi a;
int dp[16][2001];
int cost[2005][2005];
void get(){
    rep(l,1,n){
        priority_queue<int> left;
        priority_queue<int,vi,greater<>> right;
        int suml=0,sumr=0;
        rep(r,l,n){
            if(left.empty() or a[r]<=left.top()){
                left.push(a[r]);
                suml+=a[r];
            } else{
                right.push(a[r]);
                sumr+=a[r];
            }
            while(sz(left)>sz(right)+1){
                auto temp = left.top(); left.pop();
                suml-=temp;
                right.push(temp);
                sumr+=temp;
            }
            while(sz(right)>sz(left)){
                auto temp = right.top(); right.pop();
                sumr-=temp;
                left.push(temp);
                suml+=temp;
            }
            int med = left.top();
            cost[l][r] = (med*sz(left)-suml)+(sumr-med*sz(right));
        }
    }
}
int f(int curr,int idx){
    if(curr==0 and idx==0) return 0;
    if(curr==0 or idx==0 or curr>idx) return LINF;
    int& ans = dp[curr][idx];
    if(ans!=-1) return ans;
    ans = LINF;
    rep(i,curr-1,idx-1){
        ans = min(ans,f(curr-1,i)+cost[i+1][idx]);
    }
    return ans;
}
// Main Function
void solve() {
    cin>>n>>k;
    a.resize(n+1);
    rep(i,1,n) cin>>a[i],a[i]-=i;
    memset(dp,-1,sizeof dp);
    get();
    cout<<f(k,n)<<'\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}