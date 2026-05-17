#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;
#ifdef ONLINE_JUDGE
#define debug(...) 42
#else
#include "debug.h"
#endif
#define int long long
using ll = __int128_t;
using ld = long double;
using pii = pair<int, int>;
using vi = vector<int>;
const int MOD = 1e9 + 7;
const int mod = 998244353;
const int INF = 1e9;
const int LINF = 1e18;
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
string s;
vi d;

ll tonum(string& s){
    ll num = 0;
    for(auto& it: s)
        num = num * 10 + (it - '0');
    return num;
}

ll aabs(ll num){
    return num < 0 ? -num : num;
}

string lesser, higher;

bool lower(int pos,int sm,string& curr){
    int n = s.size();
    if(pos==n){
        lesser = curr;
        return 1;
    }
    int lim = s[pos] - '0';

    for (int i = sz(d) - 1; i >= 0;--i){
        int dig = d[i];

        if(pos==0 and n>1 and dig==0)
            continue;
        if(!sm and dig>lim)
            continue;

        curr.pb(char(dig + '0'));
        if(sm or dig<lim){

            int maxi = d.back();
            for (int j = pos + 1; j < n;++j)
                curr.pb(char(maxi + '0'));

            lesser = curr;
            return 1;
        }
        if(lower(pos + 1,0,curr))
            return 1;
        curr.pop_back();
    }
    return false;
}

bool upper(int pos, int gr, string &cur) {

    int n = s.size();

    if(pos == n) {
        higher = cur;
        return true;
    }
    int lim = s[pos] - '0';

    for(auto& dig: d) {
        if(pos == 0 && n > 1 && dig == 0)
            continue;
        if(!gr && dig < lim)
            continue;
        cur.pb(char('0' + dig));

        if(gr || dig > lim) {
            int mini = d[0];
            for(int j = pos + 1; j < n; ++j)
                cur.pb(char('0' + mini));

            higher = cur;
            return true;
        }
        if(upper(pos + 1, 0, cur))
            return true;
        cur.pop_back();
    }

    return false;
}

// Main Function
void solve() {
    int a, n;
    cin >> a >> n;

    d.resize(n);
    fr(i, n) cin >> d[i];
    s = to_string(a);
    bool flag = 0;
    for (auto &it: d) if(it==0)
            flag = 1;
    vector<string> arr;
    int len = sz(s);
    lesser.clear();
    higher.clear();
    string curr;
    lower(0, 0, curr);

    if(!lesser.empty())
        arr.pb(lesser);
    curr.clear();
    upper(0, 0, curr);

    if(!higher.empty())
        arr.pb(higher);
    if(flag)
        arr.pb("0");
    if(len > 1){
        int maxi = d.back();
        string t;
        int first = -1;
        for (int i = n - 1; i >= 0;--i){
            if(d[i] != 0){
                first = d[i];
                break;
            }
        }

        if(first != -1){
            t.pb(char(first + '0'));

            for (int i = 1; i < len - 1;++i)
                t.pb(char(maxi + '0'));
            arr.pb(t);
        }
    }

    {
        int mini = -1;
        for(auto& it: d){
            if(it != 0){
                mini = it;
                break;
            }
        }

        if(mini != -1){
            string t;
            t.pb(char(mini + '0'));
            int curr = d[0];
            for (int i = 1; i < len + 1;++i)
                t.pb(char(curr + '0'));

            arr.pb(t);
        }
    }

    ll base = a;
    ll ans = (ll)4e18;

    for(auto& it: arr){
        ll num = tonum(it);
        ans = min(ans, aabs(base - num));
    }

    cout << (int)ans << endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0)
        solve();

    return 0;
}