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
    vector<int> bit;

    Fenwick(int n){
        this->n = n;
        bit.assign(n + 1, 0);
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
void print128(__int128 x){
    if(x<0){
        cout<<'-';
        x = -x;
    }
    if(x>9) print128(x/10);
    cout<<(char)('0'+(x%10));
}
// Main Function
void solve() {
    int n; cin>>n;
    vi a(n); fr(i,n) cin>>a[i];
    vi temp;
    for(auto& it: a){
        for(int i=-2;i<=2;++i) temp.pb(it+i);
    }
    sort(all(temp));
    temp.erase(unique(all(temp)),end(temp));
    auto ID = [&](int num)->int{
        return lower_bound(all(temp),num)-begin(temp)+1;
    };
    __int128 ans = 0; // cmon...
    const int N = sz(temp)+5;
    Fenwick ft(N),fcnt(N);
    for(auto& it: a){
        int sum = ft.get(ID(it-2));
        int cnt =  fcnt.get(ID(it-2));
        sum+=ft.get(N)-ft.get(ID(it+1));
        cnt+=fcnt.get(N)-fcnt.get(ID(it+1));
        __int128 add = (__int128)cnt*it-sum;
        ans+=add;
        ft.add(ID(it),it);
        fcnt.add(ID(it),1);
    }
    print128(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}