#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    // Your code here
    int t;
    cin>>t;
    while(t--){
        int n,p;
        cin>>n>>p;
         vector<int>vec(n);
    vector<int>cost(n);
      //  vector<vector<int>>tot(2,vector<int>(n));
            for(int i=0;i<n;i++){
        cin>>vec[i];
        //    tot[0][i]=vec[i];
        //  tot[1][i]=cost[i];
        
    }
    for(int i=0;i<n;++i)
    cin>>cost[i];
    vector<int>idx(n);
    iota(idx.begin(),idx.end(),0);
    sort(idx.begin(),idx.end(),[&](int &a,int &b){
        return cost[a]<cost[b];
    });
    long long totalcost=p;
    int x=n;
   n=n-1;
    int i=0;
    while(n!=0 && i<x){
        int b=cost[idx[i]];
        if(b<p){
            int a=vec[idx[i]];
            if(n>=a){
                n=n-a;
                totalcost=totalcost+a*b;
            }
            else{
                 totalcost=totalcost+n*b;
                 n=0;
                
            }
        }
        else{

            totalcost=totalcost+n*p;
            n=0;
           

        }
        i++;
    }
    if(n!=0){
        totalcost=totalcost+p*n;
    }

 
    cout<<totalcost<<endl;

    }
    
   
    return 0;
}