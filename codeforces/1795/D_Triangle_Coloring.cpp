#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MOD = 998244353;

int power(int a, int b) {
    int res = 1;
    while (b) {
        if (b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

int modinv(int a) { return power(a, MOD - 2); }

vector<int> fact, invfact;

int nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] * invfact[r] % MOD * invfact[n-r] % MOD;
}

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n; cin >> n;
    vector<int> w(n); 
    for (int i = 0; i < n; i++) cin >> w[i];

    // factorial precompute
    fact.resize(n+1,1);
    invfact.resize(n+1,1);
    for (int i=1;i<=n;i++) fact[i] = fact[i-1]*i%MOD;
    invfact[n]=modinv(fact[n]);
    for (int i=n-1;i>=0;i--) invfact[i] = invfact[i+1]*(i+1)%MOD;
    int ans = 1;
    for(int i=0;i<n;i+=3){
        int mini = min({w[i],w[i+1],w[i+2]});
        int cnt= ((mini==w[i])+(mini==w[i+1])+(mini==w[i+2]));
        ans = (ans*cnt)%MOD;
    }
    ans = (ans*nCr(n/3,n/6))%MOD;
    cout<<ans<<endl;
}
