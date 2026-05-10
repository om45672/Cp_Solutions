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
const int MAXN = (1 << 20) + 5;
int a[MAXN], temp[MAXN];
int inv[21], revinv[21],flip[21];

void get(int l,int r,int layer){
    if(l==r)
        return;
    int mid = (l + r) >> 1;
    get(l, mid, layer - 1);
    get(mid + 1, r, layer - 1);
    int i = l, j = mid + 1;
    while(i<=mid and j<=r){
        if(a[i]<=a[j])
            i++;
        else
            inv[layer] += (mid - i + 1),j++;
    }
    i = l,j = mid + 1;
    while(i<=mid and j<=r){
        if(a[j]<=a[i])
            j++;
        else
            revinv[layer]+=(r - j + 1), i++;
    }
    i = l, j = mid + 1;
    int k = l;
    while(i<=mid and j<=r){
        if(a[i]<=a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }
    while(i <= mid) temp[k++] = a[i++];
    while(j<=r)
        temp[k++] = a[j++];
    for (i = l; i <= r;++i)
        a[i] = temp[i];
}

// Main Function
void solve() {
    int n;
    cin >> n;
    int N = 1 << n;
    fr(i, N) cin >> a[i];
    get(0, N - 1, n);
    int m;
    cin >> m;
    while(m--){
        int q;
        cin >> q;
        fr(i, q+1) flip[i] ^= 1;
        int ans = 0;
        fr(i,n+1){
            if(flip[i])
                ans += revinv[i];
            else
                ans += inv[i];
        }
        cout << ans << endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}