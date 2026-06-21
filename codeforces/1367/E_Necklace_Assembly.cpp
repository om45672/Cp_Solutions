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
int n,k;
string s;
int freq[26];
class DisjointSet {
    vector<int> rank, parent, size;
public:
    DisjointSet(int n) {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        size.resize(n + 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
            size[i] = 1;
        }
    }

    int find(int node) {
        if (node == parent[node])
            return node;
        return parent[node] = find(parent[node]);
    }

    void unionByRank(int u, int v) {
        int ulp_u = find(u);
        int ulp_v = find(v);
        if (ulp_u == ulp_v) return;
        if (rank[ulp_u] < rank[ulp_v]) {
            parent[ulp_u] = ulp_v;
        }
        else if (rank[ulp_v] < rank[ulp_u]) {
            parent[ulp_v] = ulp_u;
        }
        else {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
    }

    void merge(int u, int v) {
        int ulp_u = find(u);
        int ulp_v = find(v);
        if (ulp_u == ulp_v) return;
        if (size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};
// Main Function
void solve() {
    int n, k;
    cin >> n >> k;
    string s;
    cin >> s;
    vi freq(26, 0);
    for(auto& it: s)
    freq[it - 'a']++;
    int ans = 1;
    for (int i = n; i >= 1;--i) if(k%i==0){
        ans = i;
        break;
    }
    priority_queue<int> temp;
    fr(i, 26) if (freq[i]) temp.push(freq[i]);
    for (int len = n; len > ans;--len){
        DisjointSet dsu(len + 3);
        for (int i = 0; i < len;++i){
            int prev = (((i-k)%len)+len)%len;
            int nxt = (i + k) % len;
            dsu.merge(i, prev);
            dsu.merge(i, nxt);
        }
        vi curr_freq(len + 1, 0);
        fr(i, len) curr_freq[dsu.find(i)]++;
        vi arr;
        fr(i, len) if (curr_freq[i]) arr.pb(curr_freq[i]);
        sort(rall(arr));
        auto pq = temp;
        bool found = 1;
        for(auto& it: arr){
            if(pq.empty() or pq.top()<it){
                found = 0;
                break;
            }
            auto top = pq.top();
            pq.pop();
            top -= it;
            if(top>0)
                pq.push(top);
        }
        if(found)
            print(len);
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}