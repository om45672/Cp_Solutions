#include<bits/stdc++.h>
using namespace std;

vector<int> asteroidCollision(vector<int>& asteroids) {
    if(*min_element(asteroids.begin(),asteroids.end())>0 || *max_element(asteroids.begin(),asteroids.end())<0) return asteroids;

    stack<int> st;
    vector<int> ans;
    for(int i=0;i<asteroids.size();i++){
        if(asteroids[i]>0) st.push(asteroids[i]);
        else{
            while(!st.empty() && st.top()<abs(asteroids[i])) st.pop();
            if(st.empty()) ans.push_back(asteroids[i]);
            if(!st.empty() && st.top()==abs(asteroids[i])) st.pop();
        }
    }
    stack<int> temp;
    while(!st.empty()){
        temp.push(st.top());
        st.pop();
    }
    while(!temp.empty()){
        ans.push_back(temp.top());
        temp.pop();
    }
    return ans;
}

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<int> hearts(n);
        for(int i=0;i<n;i++) cin>>hearts[i];
        if(hearts.size()==1){
            cout<<hearts[0]<<endl;
            continue;
        }
        vector<int> ans = asteroidCollision(hearts);
        if(ans.size()==0){
            cout<<0<<endl;
            continue;
        };
        for(auto it:ans){
            cout<<it<<" ";
        }
        cout<<endl;
    }
    return 0;
}