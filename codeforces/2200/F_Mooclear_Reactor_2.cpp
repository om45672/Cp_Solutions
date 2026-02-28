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
struct ms{
    multiset<int> big,small;
    int sum_big = 0,k=0;
    ms(int k=0): k(k){}

    void balance(){
        while(sz(big)>k){
            auto it = begin(big);
            sum_big-=*it;
            small.insert(*it);
            big.erase(it);
        }
        while(sz(big)<k and !small.empty()){
            auto it = prev(small.end());
            sum_big+=*it;
            big.insert(*it);
            small.erase(it);
        }
    }
    void insert(int x){
        big.insert(x);
        sum_big+=x;
        balance();
    }
    void change_k(int new_k){
        k = new_k;
        balance();
    }
    int get_sum() const {
        return sum_big;
    }
    int min_big() const {
        if(big.empty()) return -1;
        return *big.begin();
    }
};

// Main Function
void solve() {
    int n,m; cin>>n>>m;
    vector<pii> a(n),b(m);
    for(auto& [x,y]: a) cin>>x>>y;
    for(auto& [x,y]: b) cin>>x>>y;
    sort(all(a),[&](const auto& x,const auto& y){
        return x.ss>y.ss;
    });
    ms ms;
    vi arr(n+1,0);
    int maxi =0;
    int j =0;
    per(y,n,0){
        ms.change_k(y+1);
        while(j<n and a[j].ss==y){
            ms.insert(a[j++].ff);
        }
        int sum = ms.get_sum();
        maxi = max(maxi,sum);
        int mini = 0;
        if(sz(ms.big)==y+1){
            mini = *ms.big.begin();
        }
        arr[y] = sum-mini;
    }
    rep(i,1,n){
        arr[i] = max(arr[i-1],arr[i]);
    }
    for(auto& [x,y]: b){
        cout<<max(maxi,x+arr[y])<<" ";
    }
    cout<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}