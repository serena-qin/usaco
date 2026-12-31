#include <bits/stdc++.h>
using namespace std;
#define int long long
bool sortt(const pair<int,int>& a, const pair<int,int>& b){
    if (a.first!=b.first) return a.first<b.first;
    return a.second>b.second;
}
signed main() {
    freopen("mountains.in","r",stdin);
    freopen("mountains.out","w",stdout);
    int n;
    cin>>n;
    vector<pair<int,int>> coord;
    for (int i=0;i<n;i++) {
        int x,y;
        cin>>x>>y;
        coord.push_back(make_pair(x,y));
    }
    vector<pair<int,int>> bases;
    for (int i=0;i<n;i++) {
        bases.push_back(make_pair(coord[i].first-coord[i].second,coord[i].first+coord[i].second));
    }
    sort(bases.begin(), bases.end(),sortt);
    int maxright=INT_MIN;
    int ans=0;
    for (int i=0;i<n;i++) {
        if (bases[i].second>maxright) {
            ans++;
            maxright=bases[i].second;
        }
    }
    cout<<ans<<endl;
}