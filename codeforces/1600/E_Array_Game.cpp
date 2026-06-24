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
int get(bool flag){
    if(flag)
        cout << "Alice\n";
    else
        cout << "Bob\n";
    exit(0);
}
// Main Function
void solve() {
    cin >> n;
    a.resize(n);
    deque<int> dq;
    fr(i, n) cin >> a[i],dq.push_back(a[i]);
    int forw = 1, back = 1;
    for (int i = 1; i < n;++i){
        if(a[i]>a[i-1]) forw++;
        else
            break;
    }
    for (int i = n - 2; i >= 0;--i){
        if(a[i]>a[i+1])
            back++;
        else
            break;
    }
    int val = -1;
    bool al = 1;
    while(!dq.empty()){
        if(val>=dq.front() and val>=dq.back())
            get(al ^ 1);
        else if(val>=dq.front() and val<dq.back()){
            val = dq.back();
            back--;
            dq.pop_back();
        } else if(val<dq.front() and val>=dq.back()){
            val = dq.front();
            dq.pop_front();
            forw--;
        } else{
            if(dq.front()>dq.back()){
                if(forw&1)
                    get(al);
                else{
                    val = dq.back();
                    dq.pop_back();
                    back--;
                }
            } else{
                if(back&1)
                    get(al);
                else{
                    val = dq.front();
                    dq.pop_front();
                    forw--;
                }
            }
        }
        al ^= 1;
    }
    get(al);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}