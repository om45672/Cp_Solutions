#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

void solve() {
    int n; cin>>n;
    string s; cin>>s;
    string a, b;
    a+='1'; b+='1';
    bool castesim = false;
    for(int i=1;i<s.size();++i){
        if(s[i]=='0'){
            a+='0';
            b+='0';
        }
        else{
            if(s[i] == '2'){    
                if(castesim){
                    a += '0';
                    b += '2';
                }
                else{
                    a += '1';
                    b += '1';
                }
            }
            else{
                if(castesim){
                    a += '0';
                    b += '1';
                }
                else{
                    a += '1';
                    b += '0';
                    castesim = true;
                }
                
            }
        }
    }
    cout << a << '\n' << b << '\n';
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