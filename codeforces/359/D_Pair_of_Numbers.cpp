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
int n;
vi a;
struct Sparse{
    int n;
    vector<vi> st;
    Sparse(const vi& a){
        n = sz(a);
        st.assign(__lg(n) + 1, vi(n));
        fr(i, n) st[0][i] = a[i];
        for (int k = 1; k <= __lg(n);++k){
            for (int i = 0; i + (1 << k) <= n;++i){
                st[k][i] = gcd(st[k - 1][i], st[k - 1][i + (1 << k - 1)]);
            }
        }
    }
    int query(int l,int r){
        int k = __lg(r - l + 1);
        return gcd(st[k][l], st[k][r - (1 << k) + 1]);
    }
};
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    fr(i, n) cin >> a[i];
    vi ans;
    int maxi = 0;
    Sparse sp(a);
    auto get = [&](int low,int high,int type,int req)->int{
        int l = low,r=high;
        int ans = -1;
        while(low<=high){
            int mid = (low + high) >> 1;
            int gc;
            if(type==0)
                gc = sp.query(mid, r);
            else if(type==1)
                gc = sp.query(l, mid);
            if(gc==req){
                ans = mid;
                if(type==0)
                    high = mid - 1;
                else
                    low = mid + 1;
            } else{
                if(type==0)
                    low = mid + 1;
                else
                    high = mid - 1;
            }
        }
        return ans;
    };
    fr(i,n){
        int back = get(0, i, 0LL,a[i]);
        int front = get(i, n - 1, 1LL,a[i]);
        int len = front - back;
        if(len>maxi){
            ans.clear();
            maxi = len;
            ans.pb(back);
        } else if(len==maxi)
            ans.pb(back);
    }
    sort(all(ans));
    ans.erase(unique(all(ans)), end(ans));
    cout << sz(ans) << " " << maxi << endl;
    for(auto& it: ans)
        cout << it+1 << " ";
    cout << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}