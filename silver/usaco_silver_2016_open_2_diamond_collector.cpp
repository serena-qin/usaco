#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("diamond.in", "r", stdin);
    freopen("diamond.out","w",stdout);
	int n,k;
    cin>>n>>k;
    vector<int> diamonds(n);
    for (int i=0;i<n;i++) {
        cin>>diamonds[i];
    }
    sort(diamonds.begin(), diamonds.end());
    int upperbar;
    vector<int> best(n+1);
    vector<int> pre(n+1);
    for (int i=0;i<n;i++) {
        upperbar=diamonds[i] + k;
        best[i]=(upper_bound(diamonds.begin(), diamonds.end(), upperbar)-diamonds.begin())-i;
        pre[i+best[i]]=max(pre[i+best[i]], best[i]);
    }
    int ans=0;
    for (int i=1;i<=n;i++) {
        pre[i]=max(pre[i],pre[i-1]); //cuz pre[x] only stores the largest group ending exactly at x. we to account for largest group ending at or before x for the other case
    }
    for (int i=0;i<n;i++) {
        ans=max(ans, best[i]+pre[i]);
    }
    cout<<ans<<endl;
}
