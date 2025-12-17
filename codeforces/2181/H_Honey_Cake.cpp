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
#define mp make_pair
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
    int w,h,d;
    cin>>w>>h>>d;
    int n; cin>>n;
    for(int i=1;i*i*i<=n;++i){
        if(n%i!=0) continue;
        int rem = n/i;
        for(int j=1;j*j<=rem;++j){
            if(rem%j!=0) continue;
            int k = rem/j;
            int a[3] = {i, j, k};
            sort(a, a+3);
            do {
                if(w % a[0] == 0 && h % a[1] == 0 && d % a[2] == 0){
                    cout << a[0]-1 << " " << a[1]-1 << " " << a[2]-1 << "\n";
                    return;
                }
            } while(next_permutation(a, a+3));
        }
    }
    cout<<-1<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}