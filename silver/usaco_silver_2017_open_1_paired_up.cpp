#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("pairup.in","r",stdin);
    freopen("pairup.out","w",stdout);
	int n;
    cin>>n;
    vector<pair<int,int>> vals(n);
    int total=0;
    for (int i=0; i<n;i++){
        cin>>vals[i].second>>vals[i].first;
        total+=vals[i].second;
    }
    sort(vals.begin(),vals.end());
    int ans=INT_MIN;
    while (total > 0){
        if (vals[0].second == 0) vals.erase(vals.begin());
        if (vals[vals.size()-1].second == 0) vals.erase(vals.end());
        int x=min(vals[0].second,vals[vals.size()-1].second);
        ans=max(ans, vals[0].first+vals[vals.size()-1].first);
        vals[0].second-=x;
        vals[vals.size()-1].second-=x;
        total-=2*x;
    }
    cout<<ans<<endl;
}