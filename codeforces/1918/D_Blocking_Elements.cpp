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
#define mp make_pair
#define ff first
#define ss second
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)
#define rep(i,a,b) for(int i = (a); i <= (b); ++i)
#define per(i,a,b) for(int i = (a); i >= (b); --i)

// Global
int n,sum;
vi a;
// Main Function
void solve() {
    cin>>n;
    a.resize(n);
    sum =0;
    fr(i,n){
        cin>>a[i];
        sum+=a[i];
    }
    int low =*max_element(all(a)),high = sum;
    vi pre(n);
    partial_sum(all(a),begin(pre));
    auto chk = [&](int mid)->bool{
        deque<int> dq;
        dq.push_back(-1);
        vi dp(n+1);
        rep(i,0,n){
            int curr= (i==n?0:a[i]);
            while(!dq.empty()){
                int j = dq.front();
                int seg_sum = (i==0?0:pre[i-1])-(j==-1?0:pre[j]);
                if(seg_sum>mid) dq.pop_front();
                else break;
            }
            if(dq.empty()) return 0;
            int prev = (dq.front()==-1?0:dp[dq.front()]);
            dp[i] = prev+curr;
            while(!dq.empty() and (dq.back()==-1?0:dp[dq.back()]>=dp[i])) dq.pop_back();
            dq.push_back(i);
        }
        return dp[n]<=mid;
    };
    while(low<=high){
        int mid =(low+high)>>1;
        if(chk(mid)) high = mid-1;
        else low = mid+1;
    }
    cout<<low<<endl;
}

signed main() {
    OmPatel();
    int _ = 1;
    cin >> _;
    while (_-- > 0) solve();
    return 0;
}