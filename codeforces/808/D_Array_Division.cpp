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
int n;
vi a;
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    int total = 0;
    fr(i, n) cin >> a[i],total+=a[i];
    if(total&1)
        print("NO");
    multiset<int> left, right;
    fr(i,n) right.insert(a[i]);
    int curr = 0;
    fr(i,n){
        curr += a[i];
        left.insert(a[i]);
        right.erase(right.find(a[i]));
        int r = total - curr;
        if(curr==r)
            print("YES");
        if(curr<r){
            int req = r - curr;
            if(req%2==0){
                req /= 2;
                if(right.find(req)!=right.end())
                    print("YES");
            }
        } else{
            int req = curr - r;
            if(req%2==0){
                req/=2;
                if(left.find(req)!=left.end())
                    print("YES");
            }
        }
    }
    print("NO");
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}