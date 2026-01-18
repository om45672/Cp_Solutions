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
int n;
vector<vi> a;
// Main Function
void solve() {
    cin>>n;
    a.assign(n,{});
    vector<map<int,int>> freq(n);
    fr(i,n){
        int l; cin>>l;
        fr(j,l){
            int x; cin>>x;
            a[i].pb(x);
            freq[i][x]++; 
        }
    }

    vi mex(n,0), add(n,0);
    map<int,int> total;
    int base = 0;
    fr(i,n){
        int m = 0;
        while(freq[i].count(m)) m++;
        mex[i] = m;
        base += m;
        int nm = m+1;
        while(freq[i].count(nm)) nm++;
        add[i] = nm - m; 
        total[mex[i]] += add[i];
    }

    int ans = 0;
    fr(i,n){
        for(auto &[val,cnt] : freq[i]){
            auto temp = cnt;
            int occ = (n - 1)*base , gain = 0;
            auto it = total.find(val);
            if(it != total.end()) gain = it->second;
            if(mex[i] == val) gain -= add[i];
            occ += gain;
            ans += temp * occ;
            if(cnt == 1 && val < mex[i]){
                int chg = val - mex[i];
                ans+=(n-1)*chg;
            }
        }
    }

    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}