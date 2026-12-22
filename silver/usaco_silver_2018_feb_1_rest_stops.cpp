#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("reststops.in","r",stdin);
    freopen("reststops.out","w",stdout);
	int L;
    int N;
    int speedjohn;
    int speedbessie;
    cin >> L>>N>>speedjohn>>speedbessie;
    vector<int>tastiness(N);
    vector<int>location(N);
    for (int i=0;i<N;i++) {
        cin>>location[i]>>tastiness[i];
    }
    long long ans=0;
    int diff = speedjohn-speedbessie;
    int prevloc=0;
    while (location.size()>0) {
        int maxx = (max_element(tastiness.begin(), tastiness.end()))-tastiness.begin();
        ans+=(long long)tastiness[maxx]*diff*(location[maxx]-prevloc);
        prevloc=location[maxx];
        for (int i=location.size()-1;i>=0;i--) {
            if (location[i]<=prevloc) {
                tastiness.erase(tastiness.begin() + i);
                location.erase(location.begin()+i);
            }
        }
    }
    cout<<ans<<endl;
}
