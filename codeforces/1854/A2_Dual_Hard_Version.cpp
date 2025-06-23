/*
*   author: kartik8800
*/
 
#include<bits/stdc++.h>
#define ll long long
#define pb push_back
#define fr(a,b) for(int i = a; i < b; i++)
#define rep(i,a,b) for(int i = a; i < b; i++)
#define mod 1000000007
#define inf (1LL<<60)`
#define all(x) (x).begin(), (x).end()
#define prDouble(x) cout << fixed << setprecision(10) << x
#define triplet pair<ll,pair<ll,ll>>
#define goog(tno) cout << "Case #" << tno++ <<": "
#define fast_io ios_base::sync_with_stdio(false);cin.tie(NULL)
#define read(x) int x; cin >> x
using namespace std;

void init_code(){
    fast_io;
    #ifndef ONLINE_JUDGE
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
    #endif 
}

vector<pair<int, int>> make_all_negative(const vector<int>& nums) {
   int largest_num = *max_element(nums.begin(), nums.end());
   int smallest_num = *min_element(nums.begin(), nums.end());

   if(largest_num == 0 && smallest_num == 0){
      // all good, nothing needs to be done.
      return vector<pair<int, int>>(0);
   }

   if(smallest_num >= 0){
      // impossible to make all negative.
      return vector<pair<int, int>>(13);  
   }

   vector<pair<int,int>> steps;
   int smallest_index = min_element(nums.begin(), nums.end()) - nums.begin();
   while(abs(smallest_num) < abs(largest_num)){
      smallest_num *= 2;
      steps.push_back({smallest_index + 1, smallest_index + 1});
   }

   fr(0, nums.size()){
      if(nums[i] > 0){
         steps.push_back({i + 1, smallest_index + 1});     
      }
   }

   return steps;
}

vector<pair<int, int>> make_all_positive(const vector<int>& nums) {
   int largest_num = *max_element(nums.begin(), nums.end());
   int smallest_num = *min_element(nums.begin(), nums.end());

   if(largest_num == 0 && smallest_num == 0){
      // all good, nothing needs to be done.
      return vector<pair<int, int>>(0);
   }

   if(largest_num <= 0){
      // impossible to make all positive.
      return vector<pair<int, int>>(13);  
   }

   vector<pair<int,int>> steps;
   int largest_index = max_element(nums.begin(), nums.end()) - nums.begin();
   while(abs(largest_num) < abs(smallest_num)){
      largest_num *= 2;
      steps.push_back({largest_index + 1, largest_index + 1});
   }

   fr(0, nums.size()){
      if(nums[i] < 0){
         steps.push_back({i + 1, largest_index + 1});     
      }
   }

   return steps;
}

int main() {
   init_code();
   read(t);
   while(t--){
      read(n);
      vector<int> nums(n); fr(0, n) cin >> nums[i];
      
      vector<pair<int, int>> steps_for_positive = make_all_positive(nums);
      vector<pair<int, int>> steps_for_negative = make_all_negative(nums);

      assert(min(steps_for_positive.size(), steps_for_negative.size()) <= 12);

      if(steps_for_positive.size() <= steps_for_negative.size()){
         cout << steps_for_positive.size() + nums.size() - 1 << '\n';
         fr(0, steps_for_positive.size()){
            cout << steps_for_positive[i].first << ' ' << steps_for_positive[i].second << '\n'; 
         }
         fr(1, nums.size()){
            cout << i + 1 << ' ' << i << '\n';  
         }
      }
      else{
         cout << steps_for_negative.size() + nums.size() - 1 << '\n';
         fr(0, steps_for_negative.size()){
            cout << steps_for_negative[i].first << ' ' << steps_for_negative[i].second << '\n'; 
         }
         for(int i = nums.size(); i >= 2; i--){
            cout << i - 1 << ' ' << i << '\n';  
         }  
      }
   }
}