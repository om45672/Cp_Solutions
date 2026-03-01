// ╔═════════════════════════════════════════════════════════════════╗
// ║          ⓐⓑⓗⓐⓨ'ⓢ  ⓒⓟ  ⓣⓔⓜⓟⓛⓐⓣⓔ –                   ║
// ║           Fast. Clean. Modular. Boss Energy.                    ║
// ╚═════════════════════════════════════════════════════════════════╝

#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;

#ifndef ONLINE_JUDGE
    #include "../debug/debug.cpp"
#else
    #define dbg(...) 42
#endif

// ╭──────────────────────────────╮
// │         MACROS ZONE          │
// ╰──────────────────────────────╯
#define int long long
#define all(v) (v).begin(), (v).end()
#define pb push_back
#define fr(i,n) for(int i = 0; i < n; ++i)
#define fr1(i,n) for(int i = 1; i <= n; ++i)
#define yes cout << "YES\n"
#define no cout << "NO\n"
// #define endl '\n'

const int INF = 1e18;
const int MOD = 1e9 + 7;
const int MAXN = 2e5 + 5;

// ╭──────────────────────────────╮
// │      MODULAR ARITHMETIC      │
// ╰──────────────────────────────╯
int add(int a, int b) { return (a + b) % MOD; }
int sub(int a, int b) { return (a - b + MOD) % MOD; }
int mul(int a, int b) { return (a * b) % MOD; }
int mod_pow(int a, int b) { int res = 1; while (b) { if (b & 1) res = mul(res, a); a = mul(a, a); b >>= 1; } return res; }


int query(int n){
    cout<<n<<endl;
    int res;
    cin>>res;
    if(res == 1) return true;
    return false;
}

void AbhaySolve() {
    int n;
    cin>>n;
    for(int i = 2; i<=n; i++){
        if(query(i)) return;
    }
    for(int i = n; i>=2; i--){
        if(query(i)) return;
    }
    for(int i = 2; i<=n; i++){
        if(i>n-2) break;
        if(query(i)) return;
    }
}

int32_t main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t = 1;
    cin >> t;
    while(t--) AbhaySolve();
    return 0;
}