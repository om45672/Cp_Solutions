#include <bits/stdc++.h>
using namespace std;
 
void solve() {
    string s;
    cin >> s;
    int server = 0;
    vector<int> gamesWon(2, 0), currPoints(2, 0);
    bool lastQ = false;
    bool matchWon = false;
    for(char& c : s){
        lastQ = false;
        if(c == 'Q'){
            lastQ = true;
            if(matchWon) continue;
            cout << gamesWon[0] << " (" << currPoints[0];
            if(server == 0) cout << "*";
            cout << ") - ";
            cout << gamesWon[1] << " (" << currPoints[1];
            if(server == 1) cout << "*";
            cout << ")\n";
        }
        else if(c == 'S'){
            currPoints[server]++;
        }
        else{
            server = 1 - server;
            currPoints[server]++;
        }
        int hi = max(currPoints[0], currPoints[1]);
        int lo = min(currPoints[0], currPoints[1]);
        if(hi - lo >= 2 && hi >= 5 || hi == 10){
            if(currPoints[0] > currPoints[1]){
                gamesWon[0]++;
                server = 0;
            }
            else{
                gamesWon[1]++;
                server = 1;
            } 
            currPoints[0] = 0, currPoints[1] = 0;
        }
        if((gamesWon[0] == 2 || gamesWon[1] == 2)){
            matchWon = true;
        }    
    }
 
    if(lastQ && (gamesWon[0] == 2 || gamesWon[1] == 2)){
        cout << gamesWon[0];
        if(gamesWon[0] == 2) cout << " (winner)";
        cout << " - ";
        cout << gamesWon[1];
        if(gamesWon[1] == 2) cout << " (winner)";
        cout << "\n";
    }
}
 
int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}