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
inline int digsum(int x){
    int ans = 0;
    while(x){
        ans += (x % 10);
        x /= 10;
    }
    return ans;
}
// Main Function
void solve() {
    string s;
    cin >> s;
    if(sz(s)==1)
        print(s);
    int tot = 0;
    vi freq(10, 0);
    for(auto& it: s){
        freq[it - '0']++;
        tot += (it - '0');
    }
    int sum = tot;
    while(sum>=0){
        auto tfreq = freq;
        string rest = "";
        auto chk = [&](int dig) -> bool {
            while(dig){
                int d = dig % 10;
                if(tfreq[d]<=0)
                return false;
                tfreq[d]--;
                dig /= 10;
            }
            return true;
        };
        auto tmp = sum;
        bool ok = 1;
        int restsum = 0;
        
        while(1){
            if(!chk(tmp)){
                ok = 0;
                break;
            }
            rest += to_string(tmp);
            restsum += digsum(tmp);
            if(tmp<=9)
                break;
            tmp = digsum(tmp);
        }
        if(!ok or sum+restsum!=tot){
            sum--;
            continue;
        }
        string ans = "";
        rep(i,1,9){
            if(tfreq[i]>0){
                tfreq[i]--;
                ans += (i + '0');
                break;
            }
        }
        rep(i,0,9){
            while(tfreq[i]>0){
                tfreq[i]--;
                ans += (i + '0');
            }
        }
        print(ans + rest);
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}