#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        
        if(n == 2){
            cout << "2 1 1 2 1 2 2 1\n";
            continue;
        }
        
        vector<int> arr;
        // Block 1: 1, 2, ..., n
        for(int i = 1; i <= n; i++) arr.push_back(i);
        // Block 2: n, n-1, ..., 1
        for(int i = n; i >= 1; i--) arr.push_back(i);
        // Block 3: 2, 3, ..., n, 1  (rotated forward)
        for(int i = 2; i <= n; i++) arr.push_back(i);
        arr.push_back(1);
        // Block 4: 1, n, n-1, ..., 2  (reverse of block 3)
        arr.push_back(1);
        for(int i = n; i >= 2; i--) arr.push_back(i);
        
        for(int i = 0; i < (int)arr.size(); i++){
            cout << arr[i];
            if(i+1 < (int)arr.size()) cout << ' ';
        }
        cout << '\n';
    }
}