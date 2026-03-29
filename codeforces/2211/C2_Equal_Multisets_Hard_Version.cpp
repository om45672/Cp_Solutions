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

// Main Function
void solve() {
    int n, k;
    cin >> n >> k;
    vi a(n), b(n);
    fr(i, n) cin >> a[i];
    fr(i, n) cin >> b[i];

    map<int, int> mpp;
    vi given;

    fr(i,k){
        bool poss = 1;
        for (int j = i; j < n;j+=k){
            if(a[j]!=a[i]){
                poss = 0;
                break;
            }
        }
        if(!poss){
            for (int j = i; j < n;j+=k){
                if(b[j]!=-1 and b[j]!=a[j])
                    print("NO");
            }
        }
        else{
            int currb = -1;
            poss = 1;
            for (int j = i; j < n;j+=k){
                if(b[j]!=-1){
                    if(currb==-1)
                        currb = b[j];
                    else if(currb!=b[j]){
                        poss = 0;
                        break;
                    }
                }
            }
            if(!poss)
                print("NO");
            mpp[a[i]]++;
            if(currb!=-1)
                given.pb(currb);
        }
    }
    for(auto& it: given){
        if(mpp[it]>0)
            mpp[it]--;
        else
            print("NO");
    }
    yes;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}


