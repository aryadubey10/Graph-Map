#include<bits/stdc++.h>
using namespace std;

bool check(vector<int>&a){
    int n=a.size();
    map<int,int>cnt,fst,lst;
    for(int i=0;i<n;i++){
        cnt[a[i]]++;
        if(!fst.count(a[i]))fst[a[i]]=i;
        lst[a[i]]=i;
    }
    for(auto&[v,c]:cnt)
        if(lst[v]-fst[v]+1!=c)return false;
    return true;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int tstCNum;
    cin>>tstCNum;
    while(tstCNum--){
        int n;
        cin>>n;
        vector<int>a(n);
        for(auto&x:a)cin>>x;
        if(check(a)){cout<<"YES\n";continue;}
        map<int,int>cnt,fst,lst;
        for(int i=0;i<n;i++){
            cnt[a[i]]++;
            if(!fst.count(a[i]))fst[a[i]]=i;
            lst[a[i]]=i;
        }
        // collect broken types
        vector<int>broken;
        for(auto&[v,c]:cnt)
            if(lst[v]-fst[v]+1!=c)broken.push_back(v);
        // more than 2 broken types → impossible with 1 swap
        if((int)broken.size()>2){cout<<"NO\n";continue;}
        // candidates = fst and lst of each broken type
        vector<int>cv;
        for(int v:broken){
            cv.push_back(fst[v]);
            cv.push_back(lst[v]);
        }
        sort(cv.begin(),cv.end());
        cv.erase(unique(cv.begin(),cv.end()),cv.end());
        // try all pairs (at most C(4,2)=6)
        bool found=false;
        for(int i=0;i<(int)cv.size()&&!found;i++){
            for(int j=i+1;j<(int)cv.size()&&!found;j++){
                swap(a[cv[i]],a[cv[j]]);
                if(check(a))found=true;
                swap(a[cv[i]],a[cv[j]]);
            }
        }
        cout<<(found?"YES":"NO")<<"\n";
    }
}