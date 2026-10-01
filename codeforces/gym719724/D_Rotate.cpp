#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
#define pii pair<int, int>
using namespace std;

void call(int size, vector<vector<pair<int,int>>>&arr, vector<int>&ans)
  { vector<int>temp(size + 1,0);
    for(int i = 0;i<arr.size();i++){
      map<int,int>pos;
      for(int j =0;j<size;j++){
        pos[arr[i][j].first] = j;
      }

     for(int j=0;j<size;j++){
      if(pos.find(arr[i][j].second) != pos.end()){
        int t =pos[arr[i][j].second];
        if(t >= j) temp[t -j]++;
        else temp[size + t - j]++;
      }
     }
    }
    for(int i=0;i<ans.size();i++){
        ans[i] += temp[i%size];
    }
}
void solve() {
    int n, k;
    cin >> n >> k;
    vector<int> perm(n), arr(n);
    for(int& i : perm){
        cin >> i;
        i--;
    } 
    for(int& i : arr){
        cin >> i;
        i--;
    } 
    vector<int>ans(k+5,0);
    vector<bool> vis(n, false);
    vector<vector<vector<pii>>> chains(n+1);//perm demand

    fr(i, n){
        if(!vis[i]){
            vector<pii> chain;
            int j = i;
            while(!vis[j]){
                chain.push_back({j, arr[j]});
                vis[j] = true;
                j = perm[j];
            }
            chains[chain.size()].push_back(chain);
        }
    }

    for(int size =1;size<=n;size++){
        if(chains[size].size()>0) {
            call(size, chains[size], ans);
        }
    }

    int a = -1, maxi =-1;
    for(int i=k;i>=1;i--){
        if(ans[i] >= maxi) {
            a=i;
            maxi= ans[i];
        }
    }
    cout <<maxi<<endl;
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