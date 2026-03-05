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
#define print(x) do{ cout << x << endl; return; } while(0)
#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define eb emplace_back
#define ff first
#define ss second
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
// Global
struct Node{
    Node *l,*r;
    int val, pr, sz;
    Node(int v){
        val = v;
        pr = rng();
        sz = 1;
        l = r = NULL;
    }
};
int sz(Node* t){
    return t ? t->sz : 0;
}
void upd(Node* t){
    if(t)
        t->sz = 1 + sz(t->l) + sz(t->r);
}
void split(Node* t,Node*& l,Node*& r, int k){
    if(!t)
        return l=r=NULL,void();
    if(sz(t->l)>=k){
        split(t->l, l, t->l, k);
        r = t;
    }
    else{
        split(t->r, t->r, r, k - sz(t->l) - 1);
        l = t;
    }
    upd(t);
}
Node* merge(Node* l,Node* r){
    if(!l or !r)
        return l ? l : r;
    if(l->pr>r->pr)
        return l->r = merge(l->r, r),upd(l),l;
    else
        return r->l = merge(l, r->l),upd(r),r;
}
void dfs(Node* t){
    if(!t)
        return;
    dfs(t->l);
    cout << t->val << " ";
    dfs(t->r);
}
// Main Function
void solve() {
    int n;
    cin >> n;
    Node *root = NULL;
    rep(i,1,n){
        root=merge(root, new Node(i));
    }
    fr(i,n){
        int a, b;
        cin >> a >> b;
        int mini = min(b - a, n - b + 1);
        if(mini<=0)
            continue;
        Node *p, *q, *r, *s, *t, *tmp;
        split(root, p, tmp, a - 1);
        split(tmp, q, tmp, mini);
        split(tmp, r, tmp, b - a - mini);
        split(tmp, s, t, mini);
        root = merge(p, s);
        root = merge(root, r);
        root = merge(root, q);
        root = merge(root, t);
    }
    dfs(root);
    cout << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}