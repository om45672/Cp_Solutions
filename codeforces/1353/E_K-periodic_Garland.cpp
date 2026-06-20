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
int k;
int get(vi& a){
    if(a.size() <= 1)
        return 0;
    int n = a.size();
    /*
     i have to choose two index i and j in here

     now the cost for that (i,j) j>i is
     int need = (a[j]-a[i])/k - (j-i+1);
     int rest = n - (j-i+1) // remove the rest

     cost = need+rest = a[j]/k +n - 2*j - 2 + (2*i - a[i]/k)
     now for a known j
        every thing is constant except -a[i]/k term and +i 
    so for a j we have to choose the i with maximum value of 2*i - a[i]/k
    */
    int ans = n - 1;
    int maxi = -(a[0]/k);
    for (int j = 1; j < n;++j){
        int cost = a[j] / k;
        cost += n - (2 * j) - 1;
        cost += maxi;
        ans = min(ans, cost);
        maxi = min(maxi, 2 * j - (a[j] / k));
    }
    return ans;
}
// Main Function
void solve() {
    int n;
    cin >> n >> k;
    vector<vi> freq(k + 1);
    string s;
    cin >> s;
    int one = 0;
    fr(i,n){
        if(s[i]=='1'){
            freq[i % k].pb(i);
            one++;
        }
    }
    int mini = one;
    fr(i,k){
        int rm = one - sz(freq[i]);
        // i have to choose a range and turn on all b/w them and turn off the rest
        auto &vec = freq[i];

        mini = min(mini, rm+get(vec));
    }
    print(mini);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}