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
int n;
vector<pii> a;
pii chk(int h,int w){
    int area = 0;
    for(auto& [x,y]: a) area+=x*y;
    int H,W;
    if(h!=-1){
        H = h;
        if(area%H!=0) return {-1,-1};
        W = area/H;
    }
    else{
        W = w;
        if(area%W!=0) return {- 1,-1};
        H = area/W;
    }
    map<int,vi> mh,mw;
    fr(i,n){
        mh[a[i].ff].pb(i);
        mw[a[i].ss].pb(i);
    }
    vi used(n,0);
    int cur_h = H,cur_w = W;
    int cnt = 0;
    while(cnt<n){
        bool move = 0;
        if(mh.count(cur_h)){
            int w_delt = 0;
            for(auto& idx: mh[cur_h]){
                if(!used[idx]){
                    used[idx] = 1;
                    w_delt+=a[idx].ss;
                    cnt++;
                }
            }
            mh.erase(cur_h);
            if(w_delt){
                cur_w-=w_delt;
                move = 1;
            }
        }
        if(move) continue;
        if(mw.count(cur_w)){
            int h_delt = 0;
            for(auto& idx: mw[cur_w]){
                if(!used[idx]){
                    used[idx] = 1;
                    h_delt+=a[idx].ff;
                    cnt++;
                }
            }
            mw.erase(cur_w);
            if(h_delt){
                cur_h-=h_delt;
                move = 1;
            }
        }
        if(!move) return {-1,-1};
    }
    return {H,W};
}
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    int maxh=0,maxw=0;
    for(auto& [x,y]: a){
        cin>>x>>y;
        maxh = max(maxh,x);
        maxw = max(maxw,y);
    }
    pii f = chk(maxh,-1),s=chk(-1,maxw);
    if (f.ff != -1 && s.ff != -1 && f == s) s.ff = -1;
    cout<<(f.ff!=-1)+(s.ff!=-1)<<endl;
    if(f.ff!=-1) cout<<f.ff<<" "<<f.ss<<endl;
    if(s.ff!=-1) cout<<s.ff<<" "<<s.ss<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}