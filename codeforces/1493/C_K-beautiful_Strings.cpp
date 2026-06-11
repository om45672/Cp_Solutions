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
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
int n,k;
string s;
// Main Function
void solve() {
    cin >> n >> k;
    cin >> s;
    if(n%k){
        print(-1);
    }
    int splits = n / k;
    vi freq(26, 0);
    string ans="";
    int special_idx=-1;
    fr(i,n){
        if(freq[s[i]-'a']){
            freq[s[i] - 'a']--;
            ans += s[i];
            continue;
        }
      if(splits==0){
            bool flag = 0;
            for (char ch = s[i] + 1; ch <= 'z';++ch){
                if(freq[ch-'a']){
                    flag = 1;
                    ans += ch;
                    freq[ch - 'a']--;
                    break;
                }
            }
            if(flag)
                break;
            int j = i - 1;
            while(j>=0){
                if(s[j]!='z'){
                    special_idx = j;
                    break;
                }
                --j;
            }
            break;
        } else{
            splits--;
            freq[s[i] - 'a'] = k - 1;
            ans += s[i];
        }
    }
    if(special_idx!=-1){
        while (special_idx >= 0) { 
            for (char spch = s[special_idx] + 1; spch <= 'z'; ++spch) {
                string res="";
                vi sfreq(26, 0);
                int spl = n / k;
                
                fr(i,special_idx){
                    if(sfreq[s[i]-'a']){
                        sfreq[s[i] - 'a']--;
                        res += s[i];
                    } else{
                        --spl;
                        sfreq[s[i] - 'a'] = k - 1;
                        res += s[i];
                    }
                }
                
                if(sfreq[spch-'a']){
                    sfreq[spch-'a']--;
                    res += spch;
                } else{
                    --spl;
                    sfreq[spch - 'a'] = k - 1;
                    res += spch;
                }
                
                if (spl >= 0) { 
                    sfreq[0] += k * spl;
                    for (char ch = 'a'; ch <= 'z';++ch){
                        while(sfreq[ch-'a'] > 0){ 
                            sfreq[ch - 'a']--;
                            res += ch;
                        }
                    }
                    print(res);
                }
            }
            special_idx--; 
        }
    }
    
    freq[0] += k * splits;
    for (char ch = 'a'; ch <= 'z';++ch){
        while(freq[ch-'a'] > 0){ 
            freq[ch - 'a']--;
            ans += ch;
        }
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