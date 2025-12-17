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
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
#define alice cout<<"Alice\n"
#define bob cout<<"Bob\n"
// Main Function
void solve() {
    int n,m;  cin>>n>>m;
    vi a(n),b(m);
    priority_queue<int> msa,msb;
    for(auto& it: a){
        cin>>it;
        msa.push(it);
    }
    for(auto& it: b){
        cin>>it;
        msb.push(it);
    }
    bool al = true;
    while(!msa.empty() and !msb.empty()){
        if(al){
            int maxi = msa.top();
            int maxib = msb.top(); msb.pop();
            int diff = max(0LL,maxib-maxi);
            if(diff) msb.push(diff);
        }
        else{
            int maxi = msb.top();
            int maxia = msa.top(); msa.pop();
            int diff = max(0LL,maxia-maxi);
            if(diff) msa.push(diff);
        }
        al^=1;
    }
    if(msb.empty()) alice;
    else bob;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}