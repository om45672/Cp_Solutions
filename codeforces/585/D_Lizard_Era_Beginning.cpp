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
/*
    3^13 < 2e7 , meet in the middle
    // but sorting can give tle...
    // also have to find max ans among the valid one .. dammm (def. tle)
*/
#define a3 array<int,3> 
void Path(int mask,int len){
    vector<string> ans;
    while(len--){
        int rem = mask%3;
        if(rem==0){
            ans.pb("LM");
        } else if(rem==1){
            ans.pb("LW");
        } else{
            ans.pb("MW");
        }
        mask/=3;
    }
    reverse(all(ans));
    for(auto& it: ans) cout<<it<<"\n";
}
int getAtt(int mask, int l, int r, vector<a3>& arr) {
    int att = 0;
    for(int i = r - 1; i >= l; --i) {
        int rem = mask % 3;
        if(rem == 0) {
            // LM
            att += arr[i][0];
        }
        else if(rem == 1) {
            // LW
            att += arr[i][0];
        }
        else {
        }

        mask /= 3;
    }

    return att;
}
// Main Function
void solve() {
    int n; cin>>n;
    vector<a3> arr(n);
    for(auto& [x,y,z]: arr) cin>>x>>y>>z;
    vector<a3> res;
    auto dfs = [&](this auto&& dfs,int idx,int r,a3& curr,int mask=0){
        if(idx==r) return res.pb({curr[0]-curr[1],curr[1]-curr[2],mask}),void();
        curr[0]+=arr[idx][0];
        curr[1]+=arr[idx][1];
        dfs(idx+1,r,curr,mask*3+0);
        curr[0]-=arr[idx][0];
        curr[1]-=arr[idx][1];

        curr[0]+=arr[idx][0];
        curr[2]+=arr[idx][2];
        dfs(idx+1,r,curr,mask*3+1);
        curr[0]-=arr[idx][0];
        curr[2]-=arr[idx][2];

        curr[1]+=arr[idx][1];
        curr[2]+=arr[idx][2];
        dfs(idx+1,r,curr,mask*3+2);
        curr[1]-=arr[idx][1];
        curr[2]-=arr[idx][2];
    };
    int mid = n/2;
    a3 curr = {0,0,0};
    dfs(0,n/2,curr);
    vector<a3> left;
    left.swap(res);
    sort(all(left));
    vector<a3> nleft;

    for(int i = 0; i < (int)left.size();) {
        int j = i;

        int bestMask = left[i][2];
        int bestAtt = getAtt(bestMask, 0, mid, arr);

        while(j < (int)left.size() &&
              left[j][0] == left[i][0] &&
              left[j][1] == left[i][1]) {

            int curAtt = getAtt(left[j][2], 0, mid, arr);

            if(curAtt > bestAtt) {
                bestAtt = curAtt;
                bestMask = left[j][2];
            }

            ++j;
        }

        nleft.pb({left[i][0], left[i][1], bestMask});
        i = j;
    }
    res.clear();
    left.swap(nleft);
    curr = {0,0,0};
    dfs(n/2,n,curr);
    vector<a3> right;
    right.swap(res);
    sort(all(right));
    vector<a3> nright;

    for(int i = 0; i < (int)right.size();) {
        int j = i;

        int bestMask = right[i][2];
        int bestAtt = getAtt(bestMask, mid, n, arr);

        while(j < (int)right.size() &&
              right[j][0] == right[i][0] &&
              right[j][1] == right[i][1]) {

            int curAtt = getAtt(right[j][2], mid, n, arr);

            if(curAtt > bestAtt) {
                bestAtt = curAtt;
                bestMask = right[j][2];
            }

            ++j;
        }

        nright.pb({right[i][0], right[i][1], bestMask});
        i = j;
    }

    right.swap(nright);
    int bestAtt = -LINF;
    int bestLMask = -1;
    int bestRMask = -1;

    for(auto& it : left) {
        a3 srch = {-it[0], -it[1], 0};

        auto itr = lower_bound(all(right), srch);

        if(itr == right.end())
            continue;

        if((*itr)[0] == -it[0] &&
           (*itr)[1] == -it[1]) {

            int leftAtt = getAtt(it[2], 0, mid, arr);
            int rightAtt = getAtt((*itr)[2], mid, n, arr);

            int totalAtt = leftAtt + rightAtt;

            if(totalAtt > bestAtt) {
                bestAtt = totalAtt;
                bestLMask = it[2];
                bestRMask = (*itr)[2];
            }
        }
    }

    if(bestLMask == -1) {
        print("Impossible");
    }
    Path(bestLMask,mid);
    Path(bestRMask,n-mid);
}

signed main() {
    OmPatel();
    int _ = 1;
    while (_ --> 0x0) solve();
    return 0;
}