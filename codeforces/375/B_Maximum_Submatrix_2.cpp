#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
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
int n, m;
vector<vi> a,end_point;
// Main Function
void solve() {
    cin >> n >> m;
    a.resize(n, vi(m));
    end_point.resize(n, vi(m));
    fr(i, n) fr(j, m){
        char c;
        cin >> c;
        a[i][j] = c == '0' ? 0 : 1;
    }
    fr(i,n){
        for(int j=m-1;j>=0;--j){
            if(a[i][j]==1){
                if(j+1<m and a[i][j+1]==1)
                    end_point[i][j] = end_point[i][j + 1];
                else
                    end_point[i][j] = j;
            }
        }
    }
    // for(auto& ii: end_point){
    //     for(auto& i: ii)
    //             cerr << i << " ";
    //     cerr << endl;
    // } 
    int maxi = 0;
    for (int col = 0; col < m;++col){
        vi arr;
        for (int row = 0; row < n;++row){
            if(a[row][col]==1)
                arr.pb(end_point[row][col] - col + 1);
        }
        // for(auto& it: arr)
        //     cerr << it << " "; 
        sort(rall(arr));
        int cnt = 1;
        for(auto& it: arr){
            maxi = max(maxi, it * cnt);
            cnt++;
        }
    }
    print(maxi);
}

signed main() {
    OmPatel();
    int _ = 1;
    // cin >> _;
    while (_-- > 0) solve();
    return 0;
}