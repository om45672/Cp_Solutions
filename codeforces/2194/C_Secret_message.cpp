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
    int n,k; cin>>n>>k;
    vector<int> mask(n,0);
    fr(i,k){
        string s; cin>>s;
        fr(j,n){
            mask[j]|=(1<<(s[j]-'a'));
        }
    }
    vi divs;
    for(int i=1;i*i<=n;++i){
        if(n%i==0){
            divs.pb(i);
            if(i*i!=n) divs.pb(n/i);
        }
    }
    sort(all(divs));
    for(auto& it: divs){
        bool ok = 1;
        string ans = "";
        fr(i,it){
            int curr = mask[i];
            for(int j=i+it;j<n;j+=it){
                curr&=mask[j];
                if(!curr){
                    ok =0;
                    break;
                }
            }
            if(!ok) break;
            int idx = __lg(curr&-curr);
            ans+=('a'+idx);
        }
        if(ok){
            string res = "";
            for(int i=0;i*it<n;++i){
                res+=ans;
            }
            print(res);
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}