#include <bits/stdc++.h>
#define int long long
#define all(x) x.begin(), x.end()
#define fr(i,n) for(int i = 0; i < n; ++i)
using namespace std;

int sz;

pair<int, int> findCoord(int key){
    int currX = 0, currY = 0, currNum = 1, currSize = sz;
    while(currNum != key){
        int quad = currSize * currSize / 4;
        int halfLen = currSize / 2;
        int diff = key - currNum;
        if(diff >= 3 * quad){
            currNum += 3 * quad;
            currX += halfLen;
        }
        else if(diff >= 2 * quad){
            currNum += 2 * quad;
            currY += halfLen;
        }
        else if(diff >= quad){
            currNum += 1 * quad;
            currX += halfLen;
            currY += halfLen;
        }
        else{
            currNum += 0 * quad;
        }
        currSize /= 2;
    }
    return {currY + 1, currX + 1};
}

int getNum(int y, int x){
    int currNum = 1;
    int currX = 0, currY = 0, currSize = sz;
    while(currSize != 1){
        int quad = currSize * currSize / 4;
        int halfLen = currSize / 2;
        if(x - currX >= halfLen){
            if(y - currY>= halfLen){
                currNum += quad;
                currY += halfLen;
            }
            else{
                currNum += 3 * quad;
                
            }
            currX += halfLen;
        }
        else{
            if(y - currY>= halfLen){
                currNum += 2 * quad;
                currY += halfLen;
            }
            else{
                currNum += 0;
            }
        }
        currSize /= 2;
    }
    return currNum;
}

void solve() {
    int n, q; cin >> n >> q;
    sz = 1<<n;
    while(q--){
        string query; cin >> query;
        if(query[0] == '-'){
            int x, y;
            cin >> x >> y;
            cout << getNum(x - 1, y - 1) << '\n';
        }
        else{
            int d; cin >> d;
            auto [x, y] = findCoord(d);
            cout << x << " " << y << '\n';
        }
    }   
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while (t--) {
        solve();
        // cerr << "\\\";
    }
    return 0;
}