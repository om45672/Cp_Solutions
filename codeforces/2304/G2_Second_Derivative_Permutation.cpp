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
    int n; cin>>n;
    vi a(n+1); fr(i,n) cin>>a[i+1];
    vi b(n); fr(i,n-2) cin>>b[i+1];
    if(n==3){
        vi arr = {1,2,3};
        do{
            if((arr[0]-2*arr[1]+arr[2])==b[1]){
                cout<<arr[0]<<" "<<arr[1]<<" "<<arr[2]<<endl;
                return ;
            }
        } while(next_permutation(all(arr)));
        print(-1);
    }
    
    int sum = 1LL*n*(n+1)/2;
    vi c(n+1,0);
    int sum_c = 0;
    rep(i,3,n){
        c[i] = b[i-2]+2*c[i-1]-c[i-2];
        if(abs(c[i]) > n*(n-1)) print(-1);
        sum_c+=c[i];
    }
    int total_a = n*(n-3)/2;
    for(int a2=1;a2<=n;++a2){
        // vector<pii> arr(n+1); // k , coeff of a1
        // arr[1] = {0,1};
        // arr[2] = {a2,0};
        // // automate this below part and we are done ... 
        // for(int i=3;i<=n;++i){
        //     // ai-2*a(i-1)+a(i-2) = b[i-2]
        //     // ki = b[i-2]+2*k(i-1)-k(i-2)
        //     // coeff of a1 = 2*coeff of a1 in i-1 - coeff of a1 in i-2

        //     int ki = b[i-2]+2*arr[i-1].ff-arr[i-2].ff;
        //     int a1_coeff = 2*arr[i-1].ss-arr[i-2].ss;
        //     arr[i] = {ki,a1_coeff};
        // }
        // int total_a = 0,rem=-1LL*sum;
        // rep(i,1,n){
        //     rem+=arr[i].ff;
        //     total_a-=arr[i].ss;
        // }
        int rem = sum_c+a2*(n*(n-1)/2)-sum;
        if(rem%total_a != 0) continue;
        int a1 = rem/total_a;
        if(a1<=0 or a1>n) continue;
        vector<int> vis(n+1,0); // isko kaise km karu lekin???
        bool poss = true;
        rep(i,1,n){
            int curr = c[i]+(i-1)*a2+(2-i)*a1;
            if(curr<1 or curr>n or vis[curr]) {
                poss = false;
                break;
            }
            vis[curr] = 1;
        }
        if(poss){
            rep(i,1,n) cout<<c[i]+(i-1)*a2+(2-i)*a1<<" \n"[i==n];
            return ;
        }
        // return ; // NOOOOOOOB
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