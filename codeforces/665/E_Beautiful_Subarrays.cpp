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
struct Node{
    Node* ch[2];
    int cnt;
    Node(){
        ch[0] = ch[1] = nullptr;
        cnt = 0;
    }
};
Node* root = new Node();
void insert(int x){
    Node* curr = root;
    for(int b=30;b>=0;--b){
        int bit = (x>>b)&1;
        if(!curr->ch[bit]) curr->ch[bit] = new Node();
        curr = curr->ch[bit];
        curr->cnt++;
    }
}
int query(int x,int k){
    Node* curr =  root;
    int res = 0;
    for(int b=30;b>=0;--b){
        if(!curr) break;
        int xb = (x>>b)&1;
        int kb = (k>>b)&1;
        if(kb==0){
            if(curr->ch[xb^1]) res+=curr->ch[xb^1]->cnt;
            curr = curr->ch[xb];
        }
        else{
            curr = curr->ch[xb^1];
        }
    }
    if(curr) res+=curr->cnt;
    return res;
}
// Main Function
void solve() {
    int n,k; cin>>n>>k;
    insert(0);
    int pref = 0;
    int ans = 0;
    fr(i,n){
        int x; cin>>x;
        pref^=x;
        ans+=query(pref,k);
        insert(pref);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}