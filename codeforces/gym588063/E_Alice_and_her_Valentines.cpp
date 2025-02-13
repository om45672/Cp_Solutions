#include<bits/stdc++.h>
using namespace std;

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
        int n;
        cin>>n;
        vector<string> arr;
        for(int i=0;i<n;i++){
            string s;
            cin>>s;
            arr.push_back(s);
        }
        vector<double> handsome(n);
        for(int i=0;i<n;i++) cin>>handsome[i];
        vector<double> intel(n);
        for(int i=0;i<n;i++) cin>>intel[i];
        vector<double> rich(n);
        for(int i=0;i<n;i++) cin>>rich[i];
        string ans;
        double maxsum = -1.0;
        for(int i=0;i<n;i++){
            double sum = handsome[i] + intel[i] + rich[i];
            if(sum>maxsum){
                maxsum = sum;
                ans = arr[i];
            }
        }
        cout<<ans<<endl;
    
    return 0;
}