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
struct Fenwick{
    int n;
    vi bit;
    Fenwick(int n){
        this->n = n;
        bit.assign(n,0);
    }
    void add(int i,int v){
        for(;i<=n;i+=i&-i) bit[i]+=v;
    }
    int sum(int i){
        int s = 0;
        for(;i>0;i-=i&-i) s+=bit[i];
        return s;
    }
};
int inv(vi& a){
    int ans = 0;
    int N = 200005;
    Fenwick ft(N);
    fr(i,sz(a)){
        ans+=(i-ft.sum(a[i]));
        ft.add(a[i],1);
    }
    return ans;
}
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n);
    vi od,evn;
    fr(i,n){
        cin>>a[i];
        if(i&1) evn.pb(a[i]);
        else od.pb(a[i]);
    }
    int in1 = inv(od),in2=inv(evn);
    sort(rall(od));
    sort(rall(evn));
    auto get = [](vi odd,vi even){
        vi ans;
        while(sz(odd) or sz(even)){
            if(sz(odd)){
                ans.pb(odd.back());
                odd.pop_back();
            }
            if(sz(even)){
              ans.pb(even.back());
                even.pop_back();
            }
        }
        return ans;
    };
    if((in1+in2)%2==0){
        vi ans = get(od,evn);
        for(auto& it: ans) cout<<it<<" "; cout<<endl;
        return ;
    }
    else{   
        swap(od[0],od[1]);
        vi a1 = get(od,evn);
        swap(od[0],od[1]);
        swap(evn[0],evn[1]);
        vi a2 = get(od,evn);
        if(a1>a2) a1.swap(a2);
        for(auto& it: a1) cout<<it<<" "; 
        cout<<endl;
    }
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}