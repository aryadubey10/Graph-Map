#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        int K = 0;
        while ((1 << K) <= n) K++;

        vector<string> strs(K);
        for (int i = 0; i < K; i++) cin >> strs[i];

        // Precompute bit values: bits[s][i] = 1 if strs[s][i] == '1'
        // But also: remove duplicate strings early
        // Map each unique string to its indices, only permute unique ones
        // Then multiply answer by arrangements of duplicates (but duplicates
        // give same permutation so they don't add new ones — just skip them!)

        // Build order only over unique string indices to avoid redundant work
        // Use sorted order of duplicates to skip: enforce order[i] < order[j]
        // if strs[i] == strs[j]
        vector<int> order(K);
        iota(order.begin(), order.end(), 0);

        // Sort order so duplicate strings are in fixed relative order
        // (next_permutation will never swap them out of this order)
        sort(order.begin(), order.end(), [&](int a, int b) {
            return strs[a] < strs[b];
        });
        // Re-index strs by sorted order for next_permutation dedup
        // We'll use a custom check: only process if for equal strings, indices are ascending
        
        unordered_set<string> validPerms;

        do {
            // Skip if duplicate strings are not in ascending index order
            // (this avoids processing permutations that give identical results)
            bool skip = false;
            for (int i = 0; i < K - 1 && !skip; i++) {
                if (strs[order[i]] == strs[order[i+1]] && order[i] > order[i+1])
                    skip = true;
            }
            if (skip) continue;

            // Reconstruct array with early exit
            vector<int> arr(n, 0);
            bool valid = true;

            for (int bit = 0; bit < K && valid; bit++) {
                const string& s = strs[order[bit]];
                for (int i = 0; i < n; i++) {
                    if (s[i] == '1') arr[i] |= (1 << bit);
                }
            }

            // Validate: check all values in [1..n] and distinct
            vector<bool> seen(n + 1, false);
            for (int i = 0; i < n && valid; i++) {
                if (arr[i] < 1 || arr[i] > n || seen[arr[i]])
                    valid = false;
                else
                    seen[arr[i]] = true;
            }

            if (valid) {
                // Store as string key for fast hashing
                string key(n * 2, ' ');
                for (int i = 0; i < n; i++) {
                    key[i*2]   = (arr[i] >> 8) & 0xFF;
                    key[i*2+1] = arr[i] & 0xFF;
                }
                validPerms.insert(key);
            }

        } while (next_permutation(order.begin(), order.end()));

        cout << validPerms.size() << "\n";
    }

    return 0;
}