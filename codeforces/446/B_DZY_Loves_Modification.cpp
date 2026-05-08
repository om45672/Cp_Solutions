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
int n, m, k, p;
vector<vi> a;
// Main Function
void solve() {
    cin >> n >> m >> k >> p;
    a.resize(n,vi(m));
    priority_queue<int> pq;
    fr(i, n) fr(j,m) cin >> a[i][j];
    vi row(k + 1), col(k + 1);
    fr(i,n){
        int sum = 0;
        fr(j,m){
            sum += a[i][j];
        }
        pq.push(sum);
    } 
    rep(i,1,k){
        auto big = pq.top();
        pq.pop();
        row[i] += row[i - 1] + big;
        big -= m * p;
        pq.push(big);
    }
    priority_queue<int> ppq;
    fr(i,m){
        int sum = 0;
        fr(j,n){
            sum += a[j][i];
        }
        ppq.push(sum);
    }
    rep(i,1,k){
        auto big = ppq.top();
        ppq.pop();
        col[i] += col[i - 1] + big;
        big-=n*p;
        ppq.push(big);
    }
    int maxi = -LINF;
    rep(i,0,k){
        int r = i, c = k - i;
        maxi = max(maxi, row[r] + col[c] - r * c * p);
    }
    print(maxi);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}