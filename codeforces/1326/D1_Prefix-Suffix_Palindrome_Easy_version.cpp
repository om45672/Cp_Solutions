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
bool is_pal(string& s){
    auto temp = s;
    reverse(all(temp));
    return s == temp;
}
// Main Function
void solve() {
    string s;
    cin >> s;
    if(is_pal(s)){
        print(s);
    }
    int n = sz(s);
    int i = 0, j = n - 1;
    while(i<j){
        if(s[i]==s[j])
        i++, j--;
        else
        break;
    }
    string ans = "";
    for (int k = 0; k < i;++k)
        ans += s[k];
    string front = "";
    for (int k = i; k <= j;++k){
        front += s[k];
    }
    string back = front;
    while(sz(front)){
        if(!is_pal(front))
            front.pop_back();
        else
            break;
    }
    reverse(all(back));
    while(sz(back)){
        if(!is_pal(back))
            back.pop_back();
        else break;
    }
    
    if(sz(front)>sz(back))
        ans += front;
    else
        ans += back;
    for (int k = j + 1; k < n;++k){
        ans += s[k];
    }
    print(ans);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}