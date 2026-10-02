#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int a,b,c;cin >>a>>b>>c;
    int t = 2*(a+b+c);
    vector<pair<int,int>>arr;
    int curr =1;
    if((b%2)==1){
        cout <<-1<<endl;
        return;
    }
     while(c > 2){
         arr.push_back({curr ,curr+3});
         arr.push_back({curr +1 ,curr+4});
         arr.push_back({curr+2 ,curr+5});
         curr +=6;c-=3;
    }
    if(c==2 && b>=2){
        arr.push_back({curr ,curr+2});
        arr.push_back({curr+1 ,curr+4});
        arr.push_back({curr+3 ,curr+6});
        arr.push_back({curr+5 ,curr+7});
        b-=2,c-=2,curr+=8;
    }if(c==1 && b>=2){
        arr.push_back({curr ,curr+2});
        arr.push_back({curr+1 ,curr+4});
        arr.push_back({curr+3 ,curr+5});
        b-=2,c-=1,curr+=6;
    }
    while(b >0){
        arr.push_back({curr ,curr+2});
        arr.push_back({curr+1,curr+3});
        b-=2;curr +=4;
    }
    if(a<c){
        cout <<-1<<endl;
        return;
    }
    while(c>0){
        arr.push_back({curr,curr+3});
        arr.push_back({curr+1,curr+2});
        c--;a--;curr +=4;
    }
    while(a>0){
        arr.push_back({curr,curr+1});
        a--;curr +=2;
    }
    for(int i=0;i<arr.size();i++){
        cout <<arr[i].first<<" "<<arr[i].second<<endl;
    }
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}