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
#define vf views::filter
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
struct Fenwick{
    int n;
    vi bit;
    Fenwick(){}
    Fenwick(int n){
        this->n = n;
        bit.assign(n+1,0);
    }

    void add(int i, int val){
        for(; i <= n; i += i & -i)
            bit[i] += val;
    }

    int get(int i){
        int s = 0;
        for(; i > 0; i -= i & -i)
            s += bit[i];
        return s;
    }

    int Kth(int k){
        int pos = 0, sum = 0;
        for(int i = __lg(n); i >= 0; --i){
            int pw = (1 << i);
            if(pos + pw <= n && sum + bit[pos + pw] < k){
                pos += pw;
                sum += bit[pos];
            }
        }
        return 1 + pos;
    }
};
struct APFenwick{
    int n;
    Fenwick A,B;
    vi coord;
    APFenwick(){}
    APFenwick(vi& c){
        coord = c;
        A = Fenwick(sz(coord));
        B = Fenwick(sz(coord));
    }
    int id(int x){
        return lower_bound(all(coord),x)-begin(coord)+1;
    }
    void addAP(int ll,int rr,int x,int d){
        int c = x-1LL*ll*d;
        int l = id(ll),r=id(rr+1);
        A.add(l,c);
        A.add(r,-c);
        B.add(l,d);
        B.add(r,-d);
    }
    int query(int x){
        int p = id(x);
        return A.get(p)+1LL*x*B.get(p);
    }
};
// Main Function
void solve() {
    int q; cin>>q;
    struct S{int x,d,type;};
    vector<S> queries(q);
    vector<pii> lamps(1);
    vi coord;
    fr(i,q){
        int t; cin>>t;
        queries[i].type = t;
        if(t==1){
            int x,b; cin>>x>>b;
            queries[i].x = x,queries[i].d = b;
            lamps.pb({x,b});
            coord.pb(x-b);
            coord.pb(x);
            coord.pb(x+1);
            coord.pb(x+b+1);
        } else if(t==2){
            int id; cin>>id;
            queries[i].x = id;
        } else{
            int y; cin>>y;
            queries[i].x = y;
            coord.pb(y);
        }
    }
    sort(all(coord));
    coord.erase(unique(all(coord)),end(coord));
    APFenwick ft(coord);
    fr(i,sz(queries)){
        auto& e = queries[i];
        if(e.type==1){
            int x = e.x,d = e.d;
            ft.addAP(x-d,x,0,1);
            ft.addAP(x+1,x+d,d-1,-1);
        } else if(e.type==2){
            int id = e.x;
            auto [x,b] = lamps[id];
            ft.addAP(x-b,x,0,-1);
            ft.addAP(x+1,x+b,-(b-1),1);
        } else{
            cout<<ft.query(e.x)<<'\n';
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}