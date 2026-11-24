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
constexpr int mod = MOD;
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
struct mint{
    int x;
 
    mint (){ x = 0;}
    mint (int32_t xx){ x = xx % mod; if (x < 0) x += mod;}
    mint (long long xx){ x = xx % mod; if (x < 0) x += mod;}
 
    int val(){
        return x;
    }
    mint &operator++(){
        x++;
        if (x == mod) x = 0;
        return *this;
    }
    mint &operator--(){
        if (x == 0) x = mod;
        x--;
        return *this;
    }
    mint operator++(int32_t){
        mint result = *this;
        ++*this;
        return result;
    }
    
    mint operator--(int32_t){
        mint result = *this;
        --*this;
        return result;
    }
    mint& operator+=(const mint &b){
        x += b.x;
        if (x >= mod) x -= mod;
        return *this;
    }
    mint& operator-=(const mint &b){
        x -= b.x;
        if (x < 0) x += mod;
        return *this;
    }
    mint& operator*=(const mint &b){
        long long z = x;
        z *= b.x;
        z %= mod;
        x = (int)z;
        return *this;
    }
    mint operator+() const {
        return *this;
    }
    mint operator-() const {
        return mint() - *this;
    }
    mint operator/=(const mint &b){
        return *this = *this * b.inv();
    }
    mint power(long long n) const {
        mint ok = *this, r = 1;
        while (n){
            if (n & 1){
                r *= ok;
            }
            ok *= ok;
            n >>= 1;
        }
        return r;
    }
    mint inv() const {
        return power(mod - 2);
    }
    friend mint operator+(const mint& a, const mint& b){ return mint(a) += b;}
    friend mint operator-(const mint& a, const mint& b){ return mint(a) -= b;}
    friend mint operator*(const mint& a, const mint& b){ return mint(a) *= b;}
    friend mint operator/(const mint& a, const mint& b){ return mint(a) /= b;}
    friend bool operator==(const mint& a, const mint& b){ return a.x == b.x;}
    friend bool operator!=(const mint& a, const mint& b){ return a.x != b.x;}
    mint power(mint a, long long n){
        return a.power(n);
    }
    friend ostream &operator<<(ostream &os, const mint &m) {
        os << m.x;
        return os;
    }
    explicit operator bool() const {
        return x != 0;
    }
};
 
struct factorials{
    int n;
    vector <mint> ff, iff;
    
    factorials(int nn){
        n = nn;
        ff.resize(n + 1);
        iff.resize(n + 1);
        
        ff[0] = 1;
        for (int i = 1; i <= n; i++){
            ff[i] = ff[i - 1] * i;
        }
        
        iff[n] = ff[n].inv();
        for (int i = n - 1; i >= 0; i--){
            iff[i] = iff[i + 1] * (i + 1);
        }
    }
    
    mint C(int n, int r){
        if (n == r) return mint(1);
        if (n < 0 || r < 0 || r > n) return mint(0);
        return ff[n] * iff[r] * iff[n - r];
    }
    
    mint P(int n, int r){
        if (n < 0 || r < 0 || r > n) return mint(0);
        return ff[n] * iff[n - r];
    }
    
    mint solutions(int n, int r){
        return C(n + r - 1, n - 1);
    }
    
    mint catalan(int n){
        return ff[2 * n] * iff[n] * iff[n + 1];
    }
};
 
const int PRECOMP = 3e6 + 69;
factorials F(PRECOMP);
// Main Function
void solve() {
    int n,m,q;
    cin >> n >> m >> q;
    vi a(n);
    fr(i, n) cin >> a[i];
    map<int, vi> pref,suff;
    int front = 0, back = 0;
    int cnt = 0;
    for (int i = 0; i < n / 2; ++i) {
        front += a[i];
        back += a[n - 1 - i];
        if(front==back){
            if (2 * i + 2 == n)
                ++cnt;
            else
                cnt += 2;
        }
        pref[back - front].pb(i);
        suff[front - back].pb(i);
    }

    auto get = [&](vi& vec, int l) {
        int k = vec.end()-lower_bound(all(vec),l);
        if (k and n % 2 == 0 and vec.back() == n / 2 - 1) return 2 * k - 1;
        return 2 * k;
    };

    while (q--) {
        int pos,v;
        cin >> pos >> v;
        --pos;
        // brute force

       /* a[i] += v;
        int cnt = 0, front = 0, back = 0;
        for (int i = 0; i <n/2;++i){
            front += a[i];
            back += a[n - 1 - i];
            if (front == back){
                if (2 * i + 2 == n) cnt += 1;
                else cnt += 2;
            }
        }
        cout << F.C(cnt, m-1) << '\n';
        a[pos] -= v; */

        // the points where pref_sum = suff_sum C m-1

        // can use seg tree for that or just a simple freq map of differences 
        // cuz all values just shift by v
        int curr_cnt = cnt;
        if (pos < n / 2) {  // pref change range  = [pos,n/2)
            curr_cnt -= get(pref[0], pos);
            curr_cnt += get(pref[v], pos);
        } else {  // suff change range = (n/2,pos]
            curr_cnt -= get(suff[0], n - 1 - pos);
            curr_cnt += get(suff[v], n - 1 - pos);
        }
        cout << F.C(curr_cnt, m - 1) << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}