#include<bits/stdc++.h>
using namespace std;
#define int long long
#define mp make_pair
void solve(){
    int n; cin>>n;
    vector<int> a(n),b(n);
    vector<pair<int,int>> arr;
    for(int i=0;i<n;++i){
        cin>>a[i]>>b[i];
        arr.push_back(mp(a[i],b[i]));
    }
    int maxi =  n-1;
    sort(begin(a),end(a));
    sort(begin(b),end(b));
    auto gets = [&](int s){
        int low = 0,high = n-1;
        int ans = 0;
        while(low<=high){
            int mid = (low+high)>>1;
            if(b[mid]>=s){
                high = mid-1;
                ans = mid;
            }
            else low =mid+1;
        }
        return ans;
    };
    auto gete = [&](int e){
        int low = 0,high=n-1;
        int ans = 0;
        while(low<=high){
            int mid = (low+high)>>1;
            if(a[mid]<=e){
                low = mid+1;
                ans = n-mid-1;
            }
            else high =mid-1;
        }
        return ans;
    };
    for(auto& [s,e]: arr){
        maxi = min(maxi,gets(s)+gete(e));
    };
    cout<<maxi<<endl;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    cin>>t;
    while(t--) solve();
    return 0;
}