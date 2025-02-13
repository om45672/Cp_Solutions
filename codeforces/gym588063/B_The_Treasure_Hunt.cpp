#include<bits/stdc++.h>
using namespace std;

int shortestSubarray(vector<int>& arr, int k) {
    int n = arr.size();
    deque<pair<int, int>> dq;
    int minLen = INT_MAX;
    long long sum = 0;

    for (int i = 0; i < n; i++) {
        sum += arr[i];
        if (sum >= k) 
            minLen = min(minLen, i + 1);
        while (!dq.empty() && sum - dq.front().first >= k) {
            minLen = min(minLen, i - dq.front().second);
            dq.pop_front();
        }

        while (!dq.empty() && sum <= dq.back().first) {
            dq.pop_back();
        }

        dq.push_back({sum, i});
    }

    return (minLen == INT_MAX) ? -1 : minLen;
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t;
    while(t--){
        int n,k;
        cin>>n>>k;
        vector<int> nums(n);
        for(int i=0;i<n;i++) cin>>nums[i];
        cout<<shortestSubarray(nums,k)<<endl;
    }
    return 0;
}