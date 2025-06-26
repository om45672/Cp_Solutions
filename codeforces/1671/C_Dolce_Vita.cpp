#include <bits/stdc++.h>
using namespace std;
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

#define print(x) cout<<x<<endl; return;
#define fastio() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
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

// Fast I/O
void OmPatel() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
}

// Main Function
void solve() {
    int n, x; cin >> n >> x;
    vll a(n);
    for (auto& it : a) cin >> it;
    sort(all(a));
    ll ans = 0;
    ll sum =0;
    for(int i=0;i<n;++i){
        sum+=a[i];
        if(sum<=x) ans++ ;
        else break;
        ll extra_days = (1LL*(x-sum))/(i+1);
        ans+=extra_days;
    }
    cout<<ans<<endl;
}

signed main() {
    OmPatel();
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}
