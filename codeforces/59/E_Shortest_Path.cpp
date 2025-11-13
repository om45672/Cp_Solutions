#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

// Aliases
using ll = int;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

// Constants
const int MOD = 1e9 + 7;
const int INF = 1e9;      // use for 32-bit dist
const ll LINF = 1e18;

// Macros
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
#define fr(i,n) for(int i=0;i<(n);++i)
#define debug(x) cerr << #x << " = " << x << "\n"

// Fast I/O
void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

// Global
int n,m,k;
vector<vector<int>> adj;
// Main Function
void solve() {
    cin>>n>>m>>k;
    adj.assign(n+1,{});
    fr(i,m){
        int u,v;
        cin>>u>>v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    set<int> st;
    auto idx = [&](int a1,int b1,int c1)->int{
        return a1*3001LL*3001LL + b1*3001LL + c1;
    };
    fr(i,k){
        int a,b,c; cin>>a>>b>>c;
        st.insert(idx(a,b,c));
    }

    static int32_t dist[3004][3004];
    static pair<int32_t,int32_t> par[3004][3004];
    for(int i=0;i<=n;i++){
        for(int j=0;j<=n;j++){
            dist[i][j] = INF;
            par[i][j] = make_pair(-1,-1);
        }
    }

    queue<pair<int,int>> q;
    dist[0][1] = 0;
    par[0][1] = make_pair(-1,-1);
    q.push({0,1});

    while(!q.empty()){
        auto curst = q.front(); q.pop();
        int p = curst.first;
        int u = curst.second;
        int d = dist[p][u];
        for(auto &v: adj[u]){
            if(st.count(idx(p,u,v))) continue;
            if(dist[u][v] > d + 1){
                dist[u][v] = d + 1;
                par[u][v] = make_pair(p,u);
                q.push({u,v});
            }
        }
    }

    int best_prev = -1;
    int bestd = INF;
    for(int p=0;p<=n;p++){
        if(dist[p][n] < bestd){
            bestd = dist[p][n];
            best_prev = p;
        }
    }

    if(bestd == INF){
        cout << -1 << '\n';
        return;
    }
    vector<int> ans;
    int prev = best_prev;
    int node = n;
    while(!(prev == 0 && node == 1)){
        ans.pb(node);
        auto pr = par[prev][node];
        int pp = pr.first;
        int nn = pr.second;
        prev = pp;
        node = nn;
    }
    ans.pb(1);
    reverse(all(ans));

    cout << sz(ans) - 1 << '\n';
    for(size_t i=0;i<ans.size();++i){
        if(i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
}

signed main() {
    OmPatel();
    solve();
    return 0;
}
