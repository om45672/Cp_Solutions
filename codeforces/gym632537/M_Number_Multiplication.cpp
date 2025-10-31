#include <bits/stdc++.h>
using namespace std;
const int N = (int)sqrt(1e15+5);

vector<int> seive(){
    vector<int> s(N);
    iota(begin(s),end(s),0);
    for(int i=2;i<N;++i){
        if(s[i]==i){
            for(int j=2*i;j<N;j+=i){
                if(s[j]==j) s[j]=i;
            }
        }
    }
    vector<int> prime;
    for(int i=2;i<N;++i){
        if(s[i]==i) prime.push_back(i);
    }
    return prime;
}
int m,n,k; 
vector<long long> c;
using T = tuple<int,int,int>;
vector<T> a;
void solve() {
    cin>>m>>n>>k;
    c.resize(n);
    
    for(auto& it: c) cin>>it;
    a.resize(k);
    for(auto& [x,y,z]: a){
        cin>>x>>y>>z;
        --x,--y;
    }

    vector<int> prime = seive();
    
    vector<long long> res(m, 0);
    sort(begin(a),end(a));
    int pidx=  0,prevIdx = -1;

    for(auto& [x,y,d]: a){
        if(x == prevIdx){
            c[y] = c[y] / (int)pow(res[x], d);
        }
        else{
            while(pidx < prime.size() && c[y] % prime[pidx] != 0){
                pidx++;
            }
            if(pidx < prime.size()){
                c[y] = c[y] / (int)pow(prime[pidx], d);
                res[x] = prime[pidx];
            }
            else{
                res[x] = c[y];
            }
            // cout << res[x] << " " << prime[pidx] << '\n';
            prevIdx = x;
        }
    }

    for(auto& i : res){
        cout << i << " ";
    }
    cout << '\n';
}

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}