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
const int MOD = 998244353;
const int mod = 998244353;
const int INF = 1e9;
const ll LINF = 2e18;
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
struct Fenwick{
    int n; 
    vi bit;
    Fenwick(int n): n(n),bit(n+1,0){}
    void update(int idx,int val){
        for(++idx;idx<=n;idx+=idx&-idx) bit[idx]+=val;
    }
    int query(int idx){
        int s = 0;
        for(++idx;idx>0;idx-=idx&-idx) s+=bit[idx];
        return s;
    }
};  

/*
    <=> If odd no. of values are present the always take the middle guy
    <=> else have to chk for two options lowermedian and uppermedian
    <=> which ever gives smaller overall will take that 
    <=> pretty strightforward...

    <=> MEDIAN NAHI MEAN LENA THA SINCE IT's X NOT X^2 :(
*/
int power(int b,int e){
    int res = 1;
    while(e){
        if(e&1) res = (res*b)%mod;
        b = (b*b)%mod;
        e>>=1;
    }   
    return res;
}

// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    fr(i,n)  cin>>a[i];
    auto temp = a;
    sort(all(temp)); 
    auto Get = [&](int x){
        return lower_bound(all(temp),x)-begin(temp);
    };
    cout<<0<<endl;
    set<int> st; 
    Fenwick ft(n),cnt(n);
    int curr_sum = 0;
    auto get = [&](int val){
        int res = 0;
        auto it = st.find(val);
        if(it!=st.begin()){
            int b = *prev(it);
            int idx = Get(b);
            int lower = cnt.query(idx-1);
            int sumlower = ft.query(idx-1);
            res=  max(res,(lower*b)-sumlower);
        }
        if(next(it)!=st.end()){
            int b = *next(it);
            int idx = Get(b);
            int higher = sz(st)-cnt.query(idx);
            int sumhigher = curr_sum-ft.query(idx);
            res = max(res,sumhigher-(higher*b));
        }
        return res;
    };
    fr(i,n){
        // cerr<<endl << i << endl;
        curr_sum+=a[i];
        // debug(curr_sum);
        st.insert(a[i]);
        ft.update(Get(a[i]),a[i]);
        cnt.update(Get(a[i]),1);
        if(i<3) continue;
        int mean = (curr_sum)/(i+1);
        auto it = st.lower_bound(mean);
        int res = LINF;
        vector<set<int>::iterator> opt;
        if(it!=st.end()) opt.pb(it);
        if(it!=st.begin()) opt.pb(prev(it));
        if(it!=st.end() and next(it)!=st.end()) opt.pb(next(it));
        for(auto& it: opt) res = min(res,get(*it));
        res = (res%mod)*(power(i-1,mod-2))%mod;
        cout<<res<<endl;
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}