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
class SuffixAutomaton {
    struct State {
        int len;
        int link;
        int pos;                 // an end position in original string
        array<int, 12> next;     // Digits 0-9 plus a separator

        State() {
            len = 0;
            link = -1;
            pos = -1;
            next.fill(-1);
        }
    };

    vector<State> st;
    int last;

public:
    SuffixAutomaton(const string& s) {
        st.reserve(2 * s.size());
        st.emplace_back();

        last = 0;

        for (int i = 0; i < (int)s.size(); i++) {
            extend(s[i] - '0', i);
        }
    }

private:
    void extend(int c, int position) {
        int cur = st.size();
        st.emplace_back();

        st[cur].len = st[last].len + 1;
        st[cur].pos = position;

        int p = last;

        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }

        if (p == -1) {
            st[cur].link = 0;
        }
        else {
            int q = st[p].next[c];

            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            }
            else {
                int clone = st.size();
                st.emplace_back();

                st[clone].len = st[p].len + 1;
                st[clone].next = st[q].next;
                st[clone].link = st[q].link;

                // Clone inherits an actual end position from q
                st[clone].pos = st[q].pos;

                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }

                st[q].link = st[cur].link = clone;
            }
        }

        last = cur;
    }

public:
    // Returns {-1,-1} if query doesn't exist.
    // Otherwise returns one [l,r] occurrence in original string.
    pair<int,int> query(const string& s) const {
        int cur = 0;

        for (char c : s) {
            int nxt = st[cur].next[c - '0'];

            if (nxt == -1)
                return {-1, -1};

            cur = nxt;
        }

        int r = st[cur].pos;
        int l = r - (int)s.size() + 1;

        return {l, r};
    }
};
// Main Function
void solve() {
    int n,m; cin>>n>>m;
    string init;
    fr(i,n){
        string str; cin>>str;
        if(init.empty()) init = str;
        else{
            init.pb(char('0'+10));
            init+=str;
        }
    }
    string s; cin>>s;
    SuffixAutomaton sa(init);
    vi dp(m+1,-1),p(m+1,-1);
    vector<pii> take(m+1);
    dp[0] = 0;
    for(int i=0;i<m;++i){
        if(dp[i]==-1) continue;
        for(int len=2;len<=3 and i+len<=m;++len){
            auto curr = sa.query(s.substr(i,len));
            if(curr.ff!=-1){
                dp[i+len]=dp[i]+1;
                p[i+len] = i;
                take[i+len] = curr;
            }
        }
    }
    if(dp[m]==-1) print(-1);
    vector<array<int,3>> ans;
    int curr = m;
    while(curr>0){
        int prev = p[curr];
        auto [x,y] = take[curr];
        int id = (x/(m+1))+1;
        int l = (x%(m+1))+1;
        int r = (y%(m+1))+1;
        ans.pb({l,r,id});
        curr = prev;
    }
    reverse(all(ans));
    cout<<sz(ans)<<endl;
    for(auto& [l,r,id]: ans) cout<<l<<" "<<r<<" "<<id<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_ --> 0x0) solve();
    return 0;
}