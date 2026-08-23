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

// Main Function
void solve() {
    int n,e; cin>>n>>e;
    vector<pair<string,string>> arr(e);
    int ques = 0;
    vi freq(n+1,0);
    fr(i,e){
        cin>>arr[i].ff;
        if(arr[i].ff[0]=='I'){
            cin>>arr[i].ss;
            if(arr[i].ss[0]!='?') freq[stoi(arr[i].ss)]++,ques++;
        }
    }
    vi missing;
    per(i,n,1){
        if(!freq[i]) missing.pb(i);
        if(freq[i]>1) print("invalid");
    }
    if((sz(missing)+ques)!=n) print("invalid");
    stack<int> st;
    fr(i,e){
        if(arr[i].ff[0]=='I'){
            if(arr[i].ss[0]=='?'){
                st.push(-1);
            } else{
                st.push(stoi(arr[i].ss));
            }
        } else{
            if(st.empty()) print("invalid");
            auto node = st.top(); st.pop();
            if(node==-1){
                if(missing.empty()) print("invalid");
                cout<<missing.back()<<'\n'; missing.pop_back();
            } else{
                cout<<node<<'\n';
            }
        }
    }
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}