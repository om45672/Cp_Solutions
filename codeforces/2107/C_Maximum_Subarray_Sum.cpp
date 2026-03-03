#pragma GCC optimize("O3,unroll-loops,no-stack-protector,fast-math")
#include <bits/stdc++.h>
using namespace std;

#define int long long
using ll = long long;
using vi = vector<int>;

const ll LINF = 1e18;

#define OmPatel() ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
#define yes cout << "YES\n"
#define no cout << "NO\n"
#define fr(i,n) for(int i = 0; i < (n); ++i)


// Standard Kadane (allows negative max)
ll kadane_full(const vi &a){
    ll curr = a[0], best = a[0];
    for(int i = 1; i < sz(a); i++){
        curr = max(a[i], curr + a[i]);
        best = max(best, curr);
    }
    return best;
}

void solve(){
    int n;
    ll k;
    cin >> n >> k;

    string s;
    cin >> s;

    vi a(n);
    fr(i,n) cin >> a[i];

    // Compute max subarray using only fixed values
    // Treat zeros as very negative so they don't help
    vi temp = a;
    fr(i,n){
        if(s[i] == '0')
            temp[i] = -LINF;
    }

    ll fixed_max = kadane_full(temp);

    if(fixed_max > k){
        no;
        return;
    }

    int zero_count = count(all(s),'0');

    if(zero_count == 0){
        if(fixed_max == k){
            yes;
            fr(i,n) cout << a[i] << " \n"[i==n-1];
        } else {
            no;
        }
        return;
    }

    // If already equals k, just push zeros very negative
    if(fixed_max == k){
        fr(i,n){
            if(s[i]=='0')
                a[i] = -LINF;
        }
        yes;
        fr(i,n) cout << a[i] << " \n"[i==n-1];
        return;
    }

    // Set all zeros to -LINF initially
    fr(i,n){
        if(s[i]=='0')
            a[i] = -LINF;
    }

    // Choose one zero to activate
    for(int i = 0; i < n; i++){
        if(s[i] == '0'){
            // compute best suffix ending before i
            ll left = 0, sum = 0;
            for(int j = i-1; j >= 0; j--){
                if(a[j] == -LINF) break;
                sum += a[j];
                left = max(left, sum);
            }

            // compute best prefix starting after i
            ll right = 0;
            sum = 0;
            for(int j = i+1; j < n; j++){
                if(a[j] == -LINF) break;
                sum += a[j];
                right = max(right, sum);
            }

            a[i] = k - left - right;
            break;
        }
    }

    yes;
    fr(i,n) cout << a[i] << " \n"[i==n-1];
}

signed main(){
    OmPatel();
    int t;
    cin >> t;
    while(t--) solve();
    return 0;
}