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
int ask(int l,int r){
    cout<<"? "<<l<<" "<<r<<endl;
    int x; cin>>x;
    return x;
}
// Main function
void solve() {
    int n; cin>>n;
    int l = 1, r = n;
    int curr = ask(l,r);
    while (l < r) {
        int target = curr / 2;
        int low = l, high = r - 1;
        int idx = -1;
        
        while (low <= high) {
            int mid = (low+high)>>1;
            int s = ask(l,mid);
            if (s == target) {
                idx = mid;
                break; 
            } else if (s < target) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        int left = idx - l + 1;
        int right = r - idx;
        if (left <= right) {
            r = idx;
        } else {
            l = idx + 1;
        }
        curr = target;
    }
    cout << "! " << curr << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}