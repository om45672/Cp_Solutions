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
const int INF = 4e18;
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
struct Hungarian{
    int n;
    vector<vi> cost;
    vi u,v,p,way;
    Hungarian(int n): n(n),cost(n+1,vi(n+1)),u(n+1),
                    v(n+1),p(n+1),way(n+1){}
    void set_cost(int i,int j,int c){
        cost[i][j] = c;
    }
    vi solve(){
        rep(i,1,n){
            p[0] = i;
            int j0 = 0;
            vi minv(n+1,INF),used(n+1,0);
            do{
                used[j0] = 1;
                int i0 = p[j0],j1=0;
                int delta =INF;
                for(int j=1;j<=n;++j){
                    if(!used[j]){
                        int curr = cost[i0][j]-u[i0]-v[j];
                        if(curr<minv[j]){
                            minv[j] = curr;
                            way[j] = j0;
                        }
                        if(minv[j]<delta){
                            delta = minv[j];
                            j1 = j;
                        }
                    }
                }
                fr(j,n+1){
                    if(used[j]){
                        u[p[j]]+=delta;
                        v[j]-=delta;
                    }
                    else minv[j]-=delta;
                }
                j0 = j1;
            } while(p[j0]!=0);
            do{
                int j1 = way[j0];
                p[j0] = p[j1];
                j0 = j1;
            } while(j0);
        }
        vi assign(n+1);
        for(int j = 1;j<=n;++j){
            assign[j] = p[j];
        }
        return assign;
    }
};
// Main Function
void solve() {
    int n,k; cin>>n>>k;
    vector<pii>  minions(n);
    for(auto& [x,y]: minions) cin>>x>>y;
    Hungarian h(n);
    fr(i,n){
        auto [A,B] = minions[i];
        fr(j,n){
            int wt;
            if(j<k)
            wt = A+min(j,k-1)*B;
            else wt = (k-1)*B;
            h.set_cost(i+1,j+1,-wt);
        }
    }
    vi slot = h.solve();
    vi ops;
    for(int j=1;j<=k-1;++j) ops.pb(slot[j]);
    for(int j=k+1;j<=n;++j){
        int id = slot[j];
        ops.pb(id);
        ops.pb(-id);
    }
    ops.pb(slot[k]);
    cout<<sz(ops)<<endl;
    for(auto& it: ops) cout<<it<<" "; cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}