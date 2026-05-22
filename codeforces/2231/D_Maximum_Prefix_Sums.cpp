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
const ll LINF = 2e18;
#define print(x) do{ cout << x << '\n'; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "Yes\n"
#define no cout << "No\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global

// Main Function
void solve() {
    int n;
    cin >> n;
    string s;
    cin >> s;
    vi a(n);
    fr(i, n) cin >> a[i];
    vi c(n);
    fr(i, n) cin >> c[i];
    vi b(n);
    if(s[0]=='1' and a[0]!=c[0])
        print("No");
    vi forc(n, 0);
    forc[0] = 1;
    for (int i = 1; i < n;++i){
        if(c[i]<c[i-1])
            print("No");
        if(c[i]>c[i-1])
            forc[i] = 1;
    }
    for(int i=n-1;i>=0;){
        int l = i;
        while(l>0 and s[l]=='1')
            l--;
        int sum = 0, mini = LINF, curr = -LINF;
        for(int j=i;j>=l;--j){
            mini = min(mini, c[j] + sum);
            if(forc[j]){
                if(curr!=-LINF and curr!=c[j]+sum)
                    print("No");
                curr = c[j] + sum;
            }
            if(j>l)
                sum+=a[j];
        }
        if(curr!=-LINF){
            if(curr>mini)
                print("No");
            b[i] = curr;
        } else
            b[i] = mini;
        sum = 0;
        for (int j = i; j >= l;--j){
            b[j] = b[i] - sum;
            if(j>l)
                sum += a[j];
        }
        
        i = l - 1;
    }
    yes;
    cout << b[0] << " ";
    for (int i = 1; i < n;++i)
        cout << b[i] - b[i - 1] << " ";
    cout << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}