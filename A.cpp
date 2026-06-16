#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t;
    cin >> t;
    
    while (t--) {
        long long n, x, y, z;
        cin >> n >> x >> y >> z;
        
        // Option 1: No AI - combined speed x + y
        long long opt1 = (n + (x + y) - 1) / (x + y);
        
        // Option 2: With AI
        long long lines_during_setup = x * z;
        long long opt2;
        
        if (lines_during_setup >= n) {
            // Project finishes during setup phase
            opt2 = (n + x - 1) / x;
        } else {
            long long remaining = n - lines_during_setup;
            long long combined_ai = x + 10 * y;
            opt2 = z + (remaining + combined_ai - 1) / combined_ai;
        }
        
        cout << min(opt1, opt2) << "\n";
    }
    
    return 0;
}