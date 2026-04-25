#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
// #define int long long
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
const int NN = 1000'001;
typedef __int128 HASH;
HASH p[NN],h[NN];
constexpr HASH M = 100000000000000003;
mt19937 gen(__builtin_ia32_rdtsc());
uniform_int_distribution<int> dist(256, M-1);
string s;
void pre(string &s){
    p[0]=1; p[1] = dist(gen);
    for(int i=0;i<(int)s.size();++i){
        p[i+1] = p[i]*p[1]%M;
        h[i+1] = (h[i]*p[1]+s[i])%M;
    }
}

HASH sub_hash(int l, int r){
    return (h[r]-p[r-l]*h[l]%M+M)%M;
}

int getlcp(int i,int j,int len){
    int low = 1, high = len;
    while(low<=high){
        int mid = (low + high) >> 1;
        if(sub_hash(i,i+mid)==sub_hash(j,j+mid)) low = mid+1;
        else high = mid-1;
    }
    return high;
}

bool chk(int l1,int r1,int l2,int r2){
    int len1 = r1 - l1 + 1;
    int len2 = r2 - l2 + 1;
    int mn = min(len1, len2);
    int comm = getlcp(l1, l2, mn);
    if(comm>=mn) return len2>len1;
    return s[l2 +  comm] > s[l1 + comm];
}

// Main Function
void solve() {
    int n, L, k;
    cin >> n >> L >> k;
    cin >> s;
    if((n / L) < k)
        print("NO");
    int a = -1, b = -1;
    pre(s);
    for (int l = 0; l <= n - L; ++l){
        int req = max(0, k - 1 - l / L);
        int c1 = k - 1 - req; 
        
        if (c1 == 0 && l > 0) continue;
        
        int r = n - 1 - req * L;
        if(r - l + 1 >= L){
            if(a == -1 or chk(a, b, l, r)) {
                a = l; 
                b = r;
            }
        }
    }
    
    yes;
    rep(i, a, b) cout << s[i];
    cout << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}