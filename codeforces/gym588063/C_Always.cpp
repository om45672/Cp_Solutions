#include<bits/stdc++.h>
using namespace std;

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t;
    while(t--){
        int n,m,k;
        cin>>m>>n>>k;
        vector<vector<int>> arr(m, vector<int>(n));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                char ch;
                cin >> ch;
                arr[i][j] = ch - '0';
            }
        }
        int maxans = INT_MIN;
        for (int i = 0; i+k<=m; i++) {
            int ans = 0;
            for(int j=i;j<i+k;j++){
                int sum = 0;
                for(int k=0;k<n;k++){
                    sum+=arr[j][k];
                }
                ans+=sum;     
            }
            maxans = max(maxans,ans);
        }
        cout<<endl<<maxans<<endl<<endl;
    }
    return 0;
}