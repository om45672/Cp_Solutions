#include<bits/stdc++.h>
signed main(){
    int t; std::cin>>t;
    while(t--){
        int a,b; std::cin>>a>>b;
        int ans = INT_MAX;
        auto get = [&](int num)->int{
            int res = num==1;
            num+=num==1;
            auto temp = a;
            while(temp){
                temp/=num;
                res++;
            }
            return res;
        };
        for(int i=0;i<=30;++i){
            ans = std::min(ans,i+get(b+i));
        }
        std::cout<<ans<<std::endl;
    }
}