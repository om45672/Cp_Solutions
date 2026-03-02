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
const int MAXB = 20;
struct Trie{
    struct Node{
        Node *child[2];
        int cnt;
        Node(){
            child[1] = child[0] = nullptr;
            cnt = 0;
        }
    };
    Node *root;
    Trie(){
        root = new Node();
    }
    void insert(int x) {
        auto node = root;
        for (int i = MAXB - 1; i >= 0;--i){
            int bit = (x >> i) & 1;
            if(!node->child[bit])
                node->child[bit] = new Node();
            node = node->child[bit];
            node->cnt++;
        }
    }
    int mex(int x){
        auto node = root;
        int ans = 0;
        for (int i = MAXB - 1; i >= 0;--i){
            int bit = (x >> i) & 1;
            if(!node->child[bit] or node->child[bit]->cnt<(1<<i)){
                if(!node->child[bit])
                    return ans;
                node = node->child[bit];
            }
            else{
                ans |= (1 << i);
                node = node->child[bit^1];
                if(!node)
                    return ans;
                
            }
        }
        return ans;
    }
};
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    vi a(n);
    fr(i, n) cin >> a[i];
    sort(all(a));
    a.erase(unique(all(a)), end(a));
    n = sz(a);
    Trie t;
    fr(i, n) t.insert(a[i]);
    int curr = 0;
    fr(i,m){
        int x;
        cin >> x;
        curr ^= x;
        cout << t.mex(curr) << endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}