#include <bits/stdc++.h>
using namespace std;
bool f(const vector<int>& a, int n, int k, int i) {
    long long cost=0;
    for (int j=(n-1)/2; j<n;j++) {
        cost+=max(0,i-a[j]);
    }
    if (cost <=k) return true;
    return false;
}
int bs(const vector<int>& a, int n, int k) {
    int low=a[(n-1)/2];
    int high=INT_MAX;
    int pointer;
    while (low<high) {
        pointer=low+(high-low+1)/2;
        if (f(a,n,k,pointer)) {
            low=pointer;
        } else {
            high=pointer-1;
        }
    }
    return low;
}
int main() {
    int n,k;
    cin>> n>>k;
    vector<int> a(n);
    for (int i=0;i<n;i++) {
        cin>>a[i];
    }
    sort(a.begin(), a.end());
    cout<<bs(a,n,k)<<endl;
}