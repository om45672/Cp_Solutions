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
    int mini,maxi,par,size;
    Node(int _mini=LINF,int _maxi=LINF,int _par=-1,int _size=1){
        mini = _mini,maxi = _maxi,par=_par,size = _size;
    }
};
struct DSU{
    int n;
    vector<Node> arr;
    DSU(int n){
        this->n = n+1;
        arr.assign(this->n,Node());
        for(int i=0;i<this->n;++i) arr[i] = Node(i,i,i,1);
    }
    int find(int x){
        return x==arr[x].par?x:arr[x].par=find(arr[x].par);
    }
    void merge(int x,int y){
        x = find(x),y=find(y);
        if(x==y) return ;
        if(arr[x].size<arr[y].size) swap(x,y);
        arr[y].par =  arr[x].par;
        arr[x].size+=arr[y].size;
        arr[x].mini = min(arr[x].mini,arr[y].mini);
        arr[x].maxi = max(arr[x].maxi,arr[y].maxi);
    };
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    DSU dsu(n);
    while(m--){
        string s; cin>>s;
        if(s[0]=='u'){
            int u,v; cin>>u>>v;
            dsu.merge(u,v);
        }
        else{
            int x; cin>>x;
            x = dsu.find(x);
            cout<<dsu.arr[x].mini<<' '<<dsu.arr[x].maxi<<' '<<dsu.arr[x].size<<endl;
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}