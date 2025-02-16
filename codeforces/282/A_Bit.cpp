#include <bits/stdc++.h>
using namespace std;

signed main() {
	ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int ans = 0;
    int n;
    cin>>n;
    vector<string> ans1;
    for(int i=0;i<n;i++){
        string s;
        cin>>s;
        ans1.push_back(s);
    }
    for(auto it: ans1){
        if(it[0]=='+') ++ans;
        else if(it[0]=='-') --ans;
        else if(it[0]=='X' && it[1]=='+') ans++;
        else ans--;
    }
    cout<<ans<<endl;
    return 0;
}
