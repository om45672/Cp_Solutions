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

// Global
struct Node{
    int val, pr, sz;
    bool rev;
    Node *l, *r;
    Node(int v){
        val = v;
        pr = rand();
        sz = 1;
        rev = false;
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
void push(Node* t){
    if(t and t->rev){
        swap(t->l, t->r);
        if(t->l)
            t->l->rev ^= 1;
        if(t->r)
            t->r->rev ^= 1;
        t->rev = 0;
    }
}
void split(Node* t,Node*& l,Node*& r,int k){
    if(!t)
        return l = r = NULL, void();
    push(t);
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
    if(l->pr>r->pr){
        push(l);
        l->r= merge(l->r, r);
        upd(l);
        return l;
    }else{
        push(r);
        r->l = merge(l, r->l);
        upd(r);
        return r;
    }
}
int get(Node* t,int k){
    push(t);
    if(sz(t->l)+1==k)
        return t->val;
    if(k<=sz(t->l))
        return get(t->l, k);
    return get(t->r, k - sz(t->l) - 1);
}
// Main Function
void solve() {
    int n, q, m;
    cin >> n >> q >> m;
    Node *root = NULL;
    fr(i,n){
        int x;
        cin >> x;
        root = merge(root, new Node(x));
    }
    while(q--){
        int t, l, r;
        cin >> t >> l >> r;
        Node *A, *B, *C, *mid;
        split(root, A, B, l - 1);
        split(B, mid, C, r - l + 1);
        if(t==2){
            mid->rev ^= 1;
        }
        else{
            Node *x, *y;
            split(mid, x, y, r - l);
            mid = merge(y, x);
        }
        root = merge(A, merge(mid, C));
    }
    while(m--){
        int pos;
        cin >> pos;
        cout << get(root, pos) << " \n"[!m];
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}