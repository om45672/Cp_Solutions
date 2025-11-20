#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

const int INF = 1e9;

int main() {
    // Fast I/O
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, k;
    if (!(cin >> n >> m >> k)) return 0;

    string s;
    cin >> s;

    // Base case: String of length 1 always has 1 segment
    if (n == 1) {
        cout << 1 << endl;
        return 0;
    }

    // Create Transition Array T
    // T[i] = 1 if adjacent characters S[i] and S[i+1] are different
    // Size of T is n-1. Indices 0 to n-2.
    vector<int> T(n - 1);
    for (int i = 0; i < n - 1; ++i) {
        T[i] = (s[i] != s[i + 1]);
    }

    // total_dp[j] stores the max transitions gained using exactly j operations across processed chains
    vector<int> total_dp(m + 1, -INF);
    total_dp[0] = 0;

    // Process each independent chain based on remainder modulo k
    for (int r = 0; r < k; ++r) {
        vector<int> chain_indices;
        for (int i = r; i < n - 1; i += k) {
            chain_indices.push_back(i);
        }

        if (chain_indices.empty()) continue;

        // Check for boundary operations availability
        // An op at string index 0 affects transition k-1. 
        // An op at string index n-k affects transition n-k-1.
        bool has_head = (r == k - 1); 
        bool has_tail = false;
        if (chain_indices.back() == n - 1 - k) {
            has_tail = true;
        }

        int len = chain_indices.size();
        
        // Max relevant operations for this chain cannot exceed length + boundary extras
        int max_chain_ops = len + 2;
        
        // curr_dp[ops][flipped]
        // ops: operations used so far
        // flipped: 1 if the incoming edge (from left) flipped the current node, 0 otherwise
        vector<vector<int>> curr_dp(max_chain_ops + 1, vector<int>(2, -INF));

        // Initialization considering the "Head Flip"
        if (has_head) {
            curr_dp[0][0] = 0; // No head flip
            curr_dp[1][1] = 0; // Head flip used (cost 1, marks incoming flip as true)
        } else {
            curr_dp[0][0] = 0;
        }

        // Process nodes in the chain
        for (int i = 0; i < len; ++i) {
            int original_val = T[chain_indices[i]];
            vector<vector<int>> next_dp(max_chain_ops + 1, vector<int>(2, -INF));

            // Optimization: Only iterate up to plausible operation count
            int limit_ops = min(max_chain_ops, i + 3);

            for (int j = 0; j <= limit_ops; ++j) {
                for (int flipped = 0; flipped < 2; ++flipped) {
                    if (curr_dp[j][flipped] == -INF) continue;

                    // Option 1: Do NOT flip the edge to the right (to i+1)
                    // Cost: 0
                    // Value of current node i becomes: original ^ flipped_from_left
                    // Outgoing flip state to i+1 is 0
                    int val_no_flip = original_val ^ flipped;
                    
                    if (j <= max_chain_ops) {
                        // We store result in index 0 of next state because outgoing flip is 0
                        next_dp[j][0] = max(next_dp[j][0], curr_dp[j][flipped] + val_no_flip);
                    }

                    // Option 2: Flip the edge to the right
                    // Cost: 1
                    // Value of current node i becomes: original ^ flipped_from_left ^ 1
                    int val_yes_flip = original_val ^ flipped ^ 1;

                    if (i == len - 1) {
                        // Special Case: The "edge to the right" at the last node is the Tail Flip
                        if (has_tail && j + 1 <= max_chain_ops) {
                            // Tail flip connects to nothing, so we land in state 0 for convenience
                            next_dp[j + 1][0] = max(next_dp[j + 1][0], curr_dp[j][flipped] + val_yes_flip);
                        }
                    } else {
                        // Standard Case: Flip edge connecting i and i+1
                        if (j + 1 <= max_chain_ops) {
                            // Outgoing flip state is 1
                            next_dp[j + 1][1] = max(next_dp[j + 1][1], curr_dp[j][flipped] + val_yes_flip);
                        }
                    }
                }
            }
            curr_dp = next_dp;
        }

        // Extract best results for this chain
        vector<int> chain_best(max_chain_ops + 1, -INF);
        for (int j = 0; j <= max_chain_ops; ++j) {
            chain_best[j] = curr_dp[j][0]; 
        }

        // Merge chain results into total_dp (Knapsack-style merge)
        vector<int> new_total_dp(m + 1, -INF);
        for (int j = 0; j <= m; ++j) {
            if (total_dp[j] == -INF) continue;
            
            // Try adding every possible valid op count from the current chain
            for (int w = 0; w <= max_chain_ops; ++w) {
                if (j + w <= m && chain_best[w] != -INF) {
                    new_total_dp[j + w] = max(new_total_dp[j + w], total_dp[j] + chain_best[w]);
                }
            }
        }
        total_dp = new_total_dp;
    }

    // The result is the max transitions found + 1 (because segments = transitions + 1)
    int ans = 0;
    for (int x : total_dp) ans = max(ans, x);
    
    cout << ans + 1 << endl;

    return 0;
}