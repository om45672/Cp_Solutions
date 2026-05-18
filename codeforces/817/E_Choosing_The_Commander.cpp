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
    int cnt;
    Node(){
        ch[0] = ch[1] = nullptr;
        cnt = 0;
    }
};
Node *root = new Node();
void insert(int x,int val){
    auto node = root;
    for (int i = 26; i >= 0;--i){
        int bit = (x >> i) & 1;
        if(node->ch[bit]==nullptr){
            node->ch[bit] = new Node();
        }
        node = node->ch[bit];
        node->cnt+=val;
    }
}
int get(Node* root){
    if(root==nullptr)
        return 0;
    return root->cnt;
}
int dfs(Node* node,int b,int x,int k){
    if(!node or b<0) return 0;
    int bx = (x >> b) & 1;
    int bk = (k >> b) & 1;
    if(bk==0){
        return dfs(node->ch[bx], b - 1, x, k);
    }
    return get(node->ch[bx]) + dfs(node->ch[1 - bx], b - 1, x, k);
}
int query(int p,int l){
    return dfs(root, 26, p, l);
}
// Main Function
void solve() {
    int t;
    cin >> t;
    int p;
    cin >> p;
    if(t==1){
        insert(p,1);
    } else if(t==2){
        insert(p, - 1);
    } else{
        int l;
        cin >> l;
        cout << query(p, l) << '\n';
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}