#include<bits/stdc++.h>
using namespace std;
int main(){
    int t;
    cin>>t;
    while(t--){
        int n;
        cin>>n;
        vector<int>vec;
        for(int i=0;i<n;i++){
            int a;
            cin>>a;
            vec.emplace_back(a);
        }
        int operation=0;
        

        for(int i=0;i<vec.size()-1;i++){
            if((vec[i]%2==0 &&vec[i+1]%2 ==0) ||(vec[i]%2!=0 && vec[i+1]%2!=0)){
                int b=vec[i]*vec[i+1];
                
                vec.erase(vec.begin()+i,vec.begin()+i+2);
                vec.insert(vec.begin()+i,b);
                operation++;
                i--;
            }
            
        }
         cout<<operation<<endl;
       
    }
    return 0;
}