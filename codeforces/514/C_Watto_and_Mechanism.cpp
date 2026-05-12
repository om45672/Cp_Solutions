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
struct Trie{
    Trie *child[3];
    bool end;
    Trie(){
        fr(i, 3) child[i] = NULL;
        end = false;
    }
};
Trie *root = new Trie();

void insert(string& s){
    auto node = root;
    for(char ch: s){
        int x = ch - 'a';
        if(node->child[x]==NULL){
            node->child[x] = new Trie();
        }
        node = node->child[x];
    }
    node->end = true;
}

bool dfs(Trie*& node,string& s,int idx,bool used){
    if(idx==sz(s))
        return node->end and used;
    int cur = s[idx] - 'a';
    fr(c,3){
        if(node->child[c]==NULL)
            continue;
        if(c==cur){
            if(dfs(node->child[c],s,idx+1,used))
                    return 1;
        } 
        else{
            if(!used and dfs(node->child[c],s,idx+1,1))
                return 1;
        }
    }
    return 0;
}

bool query(string &s){
    auto node = root;
    return dfs(node, s, 0, 0);
}
// Main Function
void solve() {
    int n, m;
    cin >> n >> m;
    fr(i,n){
        string s;
        cin >> s;
        insert(s);
    }
    while(m--){
        string s;
        cin >> s;
        query(s) ? yes : no;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}