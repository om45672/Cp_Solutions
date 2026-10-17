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
#define vf views::filter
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
constexpr HASH M = 100000000000000003;
mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<int> dist(256, M-1);
struct HASHING {
    vector<HASH> p, h;
    HASHING(const string& s, HASH base)
        : p(s.size() + 1), h(s.size() + 1) {
        p[0] = 1;
        h[0] = 0;

        for (int i = 0; i < (int)s.size(); ++i) {
            p[i + 1] = p[i] * base % M;
            h[i + 1] = (h[i] * base + s[i]) % M;
        }
    }
    HASH sub_hash(int l, int r) {
        return (h[r] - p[r - l] * h[l] % M + M) % M;
    }
};

// Main Function
void solve() {
    string s; cin>>s;
    auto t = s; reverse(all(t));
    HASH base = dist(gen);
    HASHING st(s,base),tt(t,base);
    int n = s.size();
    int left=0,right=n-1;
    while(left<right){
        if(s[left]==s[right]){
            left++,right--;
        } else break;
    }
    if(left>=right) print(s);
    auto is_pal = [&](int i,int j){
        return st.sub_hash(i,j) == tt.sub_hash(n-j,n-i);
    };
    int pref = 0,suff=0;
    rep(i,left,right){
        if(is_pal(left,i+1)) pref = i-left+1;
    }
    per(i,right,left){
        if(is_pal(i,right+1)) suff = right-i+1;
    }
    if(pref>suff) left+=pref-1,right++;
    else right-=suff-1,left--;
    rep(i,0,left) cout<<s[i];
    rep(i,right,n-1) cout<<s[i];
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}