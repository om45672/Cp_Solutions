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

// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vi d(n);
    fr(i,n) cin>>d[i];
    vi a(m);
    fr(i,m) cin>>a[i];
    int low = 1,high = n;
    auto chk = [&](int mid)->bool{
        int pos[m+1] = {-1};
        fr(i,mid){
            if(d[i]!=0) pos[d[i]] = i;
        }
        rep(i,1,m){
            if(pos[i]==-1) return 0;
        }
        int curr=0,pass=0;
        fr(i,mid){
            if(d[i]!=0 and i==pos[d[i]]){
                if(curr<a[d[i]-1]) return 0;
                curr-=a[d[i]-1];
                pass++;
            }
            else curr++;
        }
        return (pass==m)?1:0;
    };
    while(low<=high){
        int mid = (low+high)>>1;
        if(chk(mid)) high = mid-1;
        else low = mid+1;
    }
    cout<<(low==n+1?-1:low)<<endl;
}

signed main(int argv, char* argc[]) {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}