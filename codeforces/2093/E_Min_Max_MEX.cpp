#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n,k;
    cin>>n>>k;
    vector<int> vec(n);
    for(int i = 0; i<n; i++) cin>>vec[i];

    if(k == 1){
        set<int> st(all(vec));
        int curr = 0;
        while(st.count(curr)){
            curr++;
        }
        cout<<curr<<endl;
        return;
    }

    // auto check = [&](int mid){
    //     map<int,int> mp;
    //     int part = 1, sum = 0;
    //     int req = mid*(mid-1);
    //     req /= 2;
    //     for(int i = 0; i<n; i++){
    //         if(vec[i] >= mid) continue;
    //         if(mp[vec[i]] +1 <= part){
    //             mp[vec[i]]++;
    //             sum += vec[i];
    //         }
    //         if(sum == req && mp[0] == part) part++,sum = 0;
    //         if(part >= k) return true;
    //     }
    //     return part>=k;
    // };

    auto check = [&](int mid){
        vector<bool> seen(mid, false);
        int part = 0, sum = 0;
        for(int& i : vec){
            if(i < mid && !seen[i]){
                seen[i] = true;
                sum++;
            }
            if(sum == mid){
                part++;
                sum = 0;
                fill(all(seen), false);
            }
        }
        return part >= k;
    };

    int lo = 0, hi = n;
    int ans = lo;
    while(lo <= hi){
        int mid = lo + (hi-lo)/2;
        if(check(mid)){
            ans = mid;
            lo = mid+1;
        } else{
            hi =  mid-1;
        }
        // cerr<< mid << " " <<check(mid) << endl;
    }
    cout<<ans<<endl;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
        // cerr << "///" << endl;
    }
    return 0;
}