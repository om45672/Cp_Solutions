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
struct Node{
    Node *ch[2];
    int val;
    Node(){
        ch[1] = ch[0] = nullptr;
        val = 0;
    }
};
Node *root = new Node();

void insert(int x, int val){
    auto node = root;
    for (int i = 42; i >= 0; --i){
        int bit = (x >> i) & 1;
        if(!node->ch[bit])
            node->ch[bit] = new Node();
        
        node = node->ch[bit];
        node->val += val;
    }
}

int query(int x){
    auto node = root;
    int ans = 0;
    for (int i = 42; i >= 0; --i){
        int bit = (x >> i) & 1;
        if(node->ch[1-bit] and node->ch[1-bit]->val > 0){
            ans |= (1LL << i);
            node = node->ch[1 - bit];
        } else {
            node = node->ch[bit];
        }
    }
    return ans;
}

// Main Function
void solve() {
    int n;
    cin >> n;
    int maxi = 0;
    vi a(n+1, 0);
    fr(i, n) cin >> a[i], maxi ^= a[i];
    for (int i = n - 1; i >= 0; --i)
        a[i] ^= a[i + 1];
    fr(i, n+1) insert(a[i], 1);
    maxi = max(maxi, query(0));
    fr(i, n){
        insert(a[i], -1);
        maxi = max(maxi, query(a[0] ^ a[i+1]));
    }
    print(maxi);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}