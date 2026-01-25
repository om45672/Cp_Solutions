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
    int n,q; cin>>n>>q;
    vi a(n),pref,sum;
    map<int,map<int,vi>> mpp;
    mpp[0][1].pb(-1);
    int curr = 0,s=0;
    fr(i,n){
        cin>>a[i];
        curr^=a[i];
        s+=a[i];
        sum.pb(s);
        pref.pb(curr);
        mpp[curr][i&1].pb(i);
    }
    auto get_xor = [&](int l,int r){
        if(l>r) return 0LL;
        int ans = pref[r];
        if(l>0) ans^=pref[l-1];
        return ans;
    };
    auto get_sum = [&](int l,int r){
        if(l>r) return 0LL;
        int ans = sum[r];
        if(l>0) ans-=sum[l-1];
        return ans;
    };
    auto get = [&](int i){
        if(i==-1) return 0LL;
        return pref[i];
    };
    while(q--){
        int l,r; cin>>l>>r;
        --l,--r;
        if(get_sum(l,r)==0){
            cout<<0<<endl;
            continue;
        }
        if((r-l+1)&1){
            if(get_xor(l,r)==0)  cout<<1<<endl;
            else  cout<<-1<<endl;
        }
        else{
            if(get_xor(l,r)!=0)  cout<<-1<<endl;
            else{
                if(a[l]==0 or a[r]==0){
                    cout<<1<<endl;
                    continue;
                }
                vi& vec = mpp[get(l-1)][l&1];
                auto it = upper_bound(all(vec),l-1);
                if(it!=vec.end() and *it<r) cout<<2<<endl;
                else cout<<-1<<endl;
            }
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