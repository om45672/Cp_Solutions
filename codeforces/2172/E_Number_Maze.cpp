// ╔═════════════════════════════════════════════════════════════════╗
// ║           ⓐⓑⓗⓐⓨ'ⓢ  ⓒⓟ  ⓣⓔⓜⓟⓛⓐⓣⓔ – Built to Rule Contests          ║
// ║   Fast. Clean. Modular. Boss Energy.                            ║
// ╚═════════════════════════════════════════════════════════════════╝

#pragma GCC optimize('O3,unroll-loops,no-stack-protector,fast-math')
#include <bits/stdc++.h>
using namespace std;

// ╭──────────────────────────────╮
// │         MACROS ZONE         │
// ╰──────────────────────────────╯
#define int long long
#define all(v) (v).begin(), (v).end()
#define pb push_back
#define fr(i,n) for(int i = 0; i < n; ++i)
#define fr1(i,n) for(int i = 1; i <= n; ++i)
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define endl '\n'

// ╭──────────────────────────────╮
// │       DEBUG MACRO ZONE       │
// ╰──────────────────────────────╯
void _print(int x) { cerr << x; }
void _print(char x) { cerr << x; }
void _print(const string &x) { cerr << x; }
void _print(bool x) { cerr << x; }
template<typename A, typename B>
void _print(const pair<A,B>& p) {
    cerr << '{'; _print(p.first); cerr << ','; _print(p.second); cerr << '}';
}
template<typename T>
void _print(const T& container) {
    cerr << '{';
    bool first = true;
    for (auto &v : container) {
        if (!first) cerr << ", ";
        first = false;
        _print(v);
    }
    cerr << '}';
}
void _deb() { cerr << ']' << endl; }
template<typename T, typename... Args>
void _deb(T t, Args... args) {
    _print(t);
    if(sizeof...(args)) cerr << ", ";
    _deb(args...);
}
#define dbg(...) cerr << "[" << #__VA_ARGS__ << "] = [", _deb(__VA_ARGS__)

// ╭──────────────────────────────╮
// │         CONSTANTS            │
// ╰──────────────────────────────╯
const int INF = 1e18;
const int MOD = 1e9 + 7;
const int MAXN = 2e5 + 5;
const string BOSS = "Abhay";

// ╭──────────────────────────────╮
// │      MODULAR ARITHMETIC      │
// ╰──────────────────────────────╯
int add(int a, int b) { return (a + b) % MOD; }
int sub(int a, int b) { return (a - b + MOD) % MOD; }
int mul(int a, int b) { return (a * b) % MOD; }
int mod_pow(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = mul(res, a);
        a = mul(a, a);
        b >>= 1;
    }
    return res;
}
int mod_inv(int a) { return mod_pow(a, MOD - 2); }

// ╭──────────────────────────────╮
// │        FACTORIAL ZONE        │
// ╰──────────────────────────────╯
int fact[MAXN], invFact[MAXN];
void precompute() {
    fact[0] = invFact[0] = 1;
    fr1(i, MAXN - 1) {
        fact[i] = mul(fact[i - 1], i);
        invFact[i] = mod_inv(fact[i]);
    }
}
int nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return mul(fact[n], mul(invFact[r], invFact[n - r]));
}

// ╭──────────────────────────────╮
// │      DISJOINT SET UNION      │
// ╰──────────────────────────────╯
struct DSU {
    vector<int> parent, sz;
    void init(int n) {
        parent.resize(n + 1);
        sz.assign(n + 1, 1);
        iota(all(parent), 0);
    }
    int find(int x) { return x == parent[x] ? x : parent[x] = find(parent[x]); }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

// ╭──────────────────────────────╮
// │   SIMPLE SEGMENT TREE (SST)  │
// ╰──────────────────────────────╯
struct SegTreeSimple {
    int n; vector<int> tree;
    void init(int _n) { n = _n; tree.assign(4*n,0); }
    void build(vector<int>& a,int v,int tl,int tr){
        if(tl==tr) tree[v]=a[tl];
        else{
            int tm=(tl+tr)/2;
            build(a,v*2,tl,tm); build(a,v*2+1,tm+1,tr);
            tree[v]=tree[v*2]+tree[v*2+1];
        }
    }
    void update(int v,int tl,int tr,int pos,int val){
        if(tl==tr) tree[v]=val;
        else{
            int tm=(tl+tr)/2;
            if(pos<=tm) update(v*2,tl,tm,pos,val);
            else update(v*2+1,tm+1,tr,pos,val);
            tree[v]=tree[v*2]+tree[v*2+1];
        }
    }
    int query(int v,int tl,int tr,int l,int r){
        if(l>r) return 0;
        if(l<=tl && tr<=r) return tree[v];
        int tm=(tl+tr)/2;
        return query(v*2,tl,tm,l,min(r,tm))+query(v*2+1,tm+1,tr,max(l,tm+1),r);
    }
};

// ╭──────────────────────────────╮
// │     LAZY SEGMENT TREE (LST)  │
// ╰──────────────────────────────╯
struct SegTreeLazy {
    int n; vector<int> tree,lazy;
    void init(int _n){ n=_n; tree.assign(4*n,0); lazy.assign(4*n,0); }
    void push(int v,int tl,int tr){
        if(lazy[v]!=0){
            tree[v]+=lazy[v]*(tr-tl+1);
            if(tl!=tr){ lazy[v*2]+=lazy[v]; lazy[v*2+1]+=lazy[v]; }
            lazy[v]=0;
        }
    }
    void build(vector<int>& a,int v,int tl,int tr){
        if(tl==tr) tree[v]=a[tl];
        else{
            int tm=(tl+tr)/2;
            build(a,v*2,tl,tm); build(a,v*2+1,tm+1,tr);
            tree[v]=tree[v*2]+tree[v*2+1];
        }
    }
    void range_update(int v,int tl,int tr,int l,int r,int val){
        push(v,tl,tr); if(l>r) return;
        if(l<=tl && tr<=r){ lazy[v]+=val; push(v,tl,tr); }
        else{
            int tm=(tl+tr)/2;
            range_update(v*2,tl,tm,l,min(r,tm),val);
            range_update(v*2+1,tm+1,tr,max(l,tm+1),r,val);
            tree[v]=tree[v*2]+tree[v*2+1];
        }
    }
    int range_query(int v,int tl,int tr,int l,int r){
        push(v,tl,tr); if(l>r) return 0;
        if(l<=tl && tr<=r) return tree[v];
        int tm=(tl+tr)/2;
        return range_query(v*2,tl,tm,l,min(r,tm))+range_query(v*2+1,tm+1,tr,max(l,tm+1),r);
    }
};

// ╭──────────────────────────────╮
// │         SOLVER ZONE          │
// ╰──────────────────────────────╯
void AbhaySolve() {
    int n,j,k;
    cin>>n>>k>>j;
    int jth = 0,kth = 0;
    string s = to_string(n);
    sort(all(s));
    int cnt = 0;
    do{
        cnt++;
        if(cnt == j) jth = stoi(s);
        if(cnt == k) kth = stoi(s);
    }while(next_permutation(begin(s),end(s)));
    string a = to_string(jth);
    string b = to_string(kth);
    map<int,int> a_pos,b_pos;
    fr(i,a.size()) a_pos[a[i]-'0'] = i;
    fr(i,b.size()) b_pos[b[i]-'0'] = i;
    cnt = 0;
    cnt += (a_pos[1] == b_pos[1]);
    if(a.size()>1)
    cnt += (a_pos[2] == b_pos[2]);
    if(a.size()>2)
    cnt += (a_pos[3] == b_pos[3]);
    if(a.size()>3)
    cnt += (a_pos[4] == b_pos[4]);
    cout<<cnt<<"A"<<a.size()-cnt<<"B"<<endl;
}   

// ╭──────────────────────────────╮
// │             MAIN             │
// ╰──────────────────────────────╯
int32_t main() {
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    //precompute(); // Enable if using nCr or factorials
    int t = 1;
    cin >> t;
    while(t--) AbhaySolve();
    return 0;
}

// ════════════════ⓑⓞⓢⓢ  ⓔⓝⓓⓢ  ⓗⓔⓡⓔ════════════════