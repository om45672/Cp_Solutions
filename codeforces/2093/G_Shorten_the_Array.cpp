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
    int mx;
    Node(){
        ch[0] = ch[1] = nullptr;
        mx = -1;
    }
};
struct Trie{
    Node *root;
    Trie(){
        root = new Node();
    }
    void insert(int x,int idx){
        auto node = root;
        node->mx = max(node->mx, idx);
        for (int b = 30; b >= 0;--b){
            int bit = (x >> b) & 1;
            if(!node->ch[bit])
                node->ch[bit] = new Node();
            node = node->ch[bit];
            node->mx = max(node->mx, idx);
        }
    }
    int dfs(Node* node,int b,int x,int k){
        if(!node)
            return -1;
        if(b<0)
            return node->mx;
        int xb = (x >> b) & 1;
        int kb = (k >> b) & 1;
        if(kb){
            return dfs(node->ch[1 - xb], b - 1, x, k);
        }
        int res = -1;
        if(node->ch[1-xb])
            res = max(res, node->ch[1 - xb]->mx);
        res = max(res, dfs(node->ch[xb], b - 1, x, k));
        return res;
    }
    int query(int x,int k){
        return dfs(root, 30, x, k);
    }
};
// Main Function
void solve() {
    int n, k;
    cin >> n>> k;
    vi a(n);
    fr(i, n) cin >> a[i];
    if(k==0)
        print(1);
    Trie trie;
    int ans = LINF;
    fr(j,n){
        int i = trie.query(a[j], k);
        if(i!=-1)
            ans = min(ans, j - i + 1);
        trie.insert(a[j], j);
    }
    cout << (ans == LINF ? -1 : ans) << '\n';
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}