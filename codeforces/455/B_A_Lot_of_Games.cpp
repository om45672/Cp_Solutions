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
#define yes cout << "First\n"
#define no cout << "Second\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global



struct Node{
    Node *ch[26];
    int id;
    Node(){
        fr(i,26) ch[i] = NULL;
        id = 0;
    }
};
Node *root = new Node();
int global_id;
void insert(string& s){
    auto node = root;
    for(auto& it:s){
        if(node->ch[it-'a']==NULL){
            node->ch[it - 'a'] = new Node();
        }
        node = node->ch[it-'a'];
        node->id = global_id++;
    }
}
const int N = 1e5 + 5;
int win_state[N];
int lose_state[N];

int dfs_win(Node* node){
    bool flag = 0;
    int curr_idx = node->id;
    bool win = 0;
    fr(i,26){
        if(node->ch[i]!=NULL){
            flag = 1;
            if(dfs_win(node->ch[i])){
                win = 1;
            }
        }
    }
    if(!flag){
        win_state[curr_idx] = 0;
        return 1; 
    }
    if(win){
        win_state[curr_idx] = 1;
        return 0;
    } 
        win_state[curr_idx] = 0;
        return 1;

}
int dfs_lose(Node* node){ 
    bool flag = 0;
    int curr_idx = node->id;
    bool win = 0;
    fr(i,26){
        if(node->ch[i]!=NULL){
            flag = 1;
            if(dfs_lose(node->ch[i])){
                win = 1;
            }
        }
    }
     if(!flag){
        lose_state[curr_idx] = 1;
        return 0; 
    }
    if(win){
        lose_state[curr_idx] = 1;
        return 0;
    } 
        lose_state[curr_idx] = 0;
        return 1;

}
// Main Function
void solve() {
    int n, k;
    cin >> n >> k;
    vector<string> arr(n);
    fr(i, n) cin >> arr[i],insert(arr[i]);
    memset(win_state, -1, sizeof win_state);
    memset(lose_state, -1, sizeof lose_state);
    dfs_win(root);
    dfs_lose(root);
    if(win_state[0]==1){
        if(lose_state[0]==1)
            yes;
        else{
            if(k&1)
                yes;
            else
                no;
        }
    } else{
        no;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    global_id = 0;
    while (_-- > 0) solve();
    return 0;
}