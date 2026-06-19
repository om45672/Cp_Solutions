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
#define yes cout << "Yes\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
int a, b, k;
/*
    a set bits
    // brute 
        -> idx, s1, s1, borrow? cubic dp?

    // if i do x-y  what are the values at which 1 occurs at resultant
      case 1: x -> 1 , y->0  , borrow = false
      case 2: x-> 0 , y-> 0 , borrow = true
      
      if k is lesser than the number of zeros and one > 1 we are done
      x = all ones (k times 0)
      y = all-1 ones (k times 0) 1
    
    if(one==1) we can't produce any  resultant one so k has to be zero
        otherwise no answer
    
    now if k is greater than the number of zeros 
        by piegion hole we can prove that the answer dont exits (may be)
    
    failed in tc-8 so piegion hole assumption is definitely wrong

        the max we can make is zeros+ones-2 
            A -> all one (all zero)
            B -> 1 (all zero) all one
            res has a+b-2 set bits

        so range is [0,a+b-2]

        now can we make all the set bits in this range ??? -> yup...
*/
// Main Function
void solve() {
    cin >> a >> b >> k;
    auto make_same = [&]() {
        string s(b, '1');
        s += string(a, '0');
        return s;
    };
    if(a==0 or b==1){
        if(k==0){
            yes;
            string s = make_same();
            cout << s << '\n'
                 << s << '\n';
            
        } else
            print("No");
        return;
    }
    if(k==0){
        yes;
        string s = make_same();
        cout << s << '\n'
             << s << '\n';
        return;
    }
    if(k>(a+b-2))
        print("No");

    if(k<b){
        yes;
        string x = string(b - k, '1') + string(a - 1, '0') + string(k, '1') + '0';
        string y = string(b - k, '1') + string(a, '0') + string(k, '1');
        cout << x << '\n'
             << y << '\n';
        return;
    }
    string y = "1" + string(a, '0') + string(b - 1, '1');
    auto x = y;
    int n = a + b;
    int carry = 0;
    for (int i = n - 1;i>=0;--i){
        int add = (i >= n - k ? 1 : 0);
        int curr = (x[i] - '0') + add + carry;
        x[i] = char('0' + (curr & 1));
        carry = curr >> 1;
    }
    yes;
    cout << x << '\n'
         << y << '\n';

}

signed main() {
    OmPatel();
    int _ = 1;
    while (_-- > 0) solve();
    return 0;
}