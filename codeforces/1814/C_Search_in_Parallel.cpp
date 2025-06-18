#include <bits/stdc++.h>
using namespace std;

// Aliases
using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;

// Constants
const int MOD = 1e9 + 7;
const int INF = 1e9;
const ll LINF = 1e18;

// Macros
#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define pb push_back
#define sz(x) (int)(x).size()

void solve() {
    int n,s1,s2; cin>>n>>s1>>s2;
    vector<pll> r(n);
    for(int i=0;i<n;++i){
        ll a; cin>>a;
        r[i] = {a,i+1};
    }
    sort(rall(r));
    vi a,b;
    for(int i=0;i<n;++i){
        auto [ri,idx] = r[i];
        ll ca= ri*1LL*((a.size()+1)*s1);
        ll cb = ri*1LL*((b.size()+1)*s2);
        if(ca<cb) a.pb(idx);
        else if(ca>cb) b.pb(idx);
        else{
            if((a.size()+1)*s1<(b.size()+1)*s2) a.pb(idx);
            else b.pb(idx);
        }
    }
    cout<<a.size()<<" ";
    for(auto& it: a) cout<<it<<" ";
    cout<<endl;
    cout<<b.size()<<" ";
    for(auto& it: b) cout<<it<<" ";
    cout<<endl;
}

int main() {
    fastio();
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
