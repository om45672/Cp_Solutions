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
bool is_vowel(char ch){
    string s = "aeiou";
    return s.find(ch)!=string::npos;
}
bool isPal(string& s){
    auto temp = s;
    reverse(all(temp));
    return s==temp;
}
// Main Function
void solve() {
    string s; cin >> s;
    int n = s.size();

    map<char,int> mpp;
    int v = 0;

    string vowels, consonants;

    for(auto& it: s) {
        mpp[it]++;
        v += is_vowel(it);

        if(is_vowel(it))
            vowels += it;
        else
            consonants += it;
    }

    int cnt = 0;
    for(auto& [v,f]: mpp)
        if(f&1) cnt++;

    if(n&1){
        if(cnt!=1) print("NO");
    } else{
        if(cnt) print("NO");
    }

    if(!isPal(vowels) || !isPal(consonants))
        print("NO");

    yes;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}