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
    string t; cin>>t;
    int n = sz(t);
    vector suffix(n+1,vector<int>(26,n));
    for(int i=n-1;i>=0;--i){
        suffix[i] = suffix[i+1];
        suffix[i][t[i]-'a'] = i;
    }
    set<char> st(all(t)); 
    int total_unik = sz(st);
    int curr_unik = 0;
    vi freq(26,0);
    for(int i=0;i<n;++i){
        freq[t[i]-'a']++;
        if(freq[t[i]-'a']==1) curr_unik++;
        if(curr_unik<total_unik) continue;
        bool flag = true;
        string seq = "";
        int idx = i+1;
        auto f = freq;
        while(idx<n){
            int cnt = 0,char_idx = -1,total=0;
            for(int j=0;j<26;++j){
                if(!f[j]) continue;
                total+=f[j];
                if(suffix[idx][j]==n){
                    cnt++; char_idx=j;
                }
            }
            if(cnt!=1){
                flag = false; break;
            }
            idx+=total-f[char_idx];
            f[char_idx] = 0;
            seq.push_back(char('a'+char_idx));
        }
        if(flag and idx==n){
            fr(j,26) if(f[j]) seq.pb(char('a'+j));
            string curr = t.substr(0,i+1);
            string temp = "";
            for(auto& it: seq){
                temp+=curr;
                string nxt = "";
                for(auto& ch: curr) if(it!=ch) nxt+=ch;
                curr = nxt;
            }
            if(temp==t){
                cout<<t.substr(0,i+1)<<" "<<seq<<'\n';
                return ;
            }
        }
    }
    print(-1);
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}