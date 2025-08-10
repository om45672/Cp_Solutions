#include<bits/stdc++.h>
using namespace std;

signed main(){
    int n; cin>>n;
    double p; cin>>p;
    double prob_happy = 1.0;
    while(n>0){
        if(n&1){
            prob_happy = prob_happy*(1-p) + (1-prob_happy)*p;
        }
        p = p*(1-p)+(1-p)*p;
        n>>=1;
    }
    cout<<fixed<<setprecision(10)<<prob_happy<<endl;
    return 0;
}