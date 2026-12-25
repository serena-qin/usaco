#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("paintbarn.in","r",stdin);
    freopen("paintbarn.out","w",stdout);
	int n,k;
    cin>>n>>k;
    vector<vector<int>> wall(1002);
    for (int i=0;i<1002;i++) {
        wall[i].resize(1002);
    }
    for (int i=0;i<n;i++) {
        int x1,y1,x2,y2;
        cin>>x1>>y1>>x2>>y2;
        wall[y1+1][x1+1]+=1;
        wall[y2+1][x2+1]+=1;
        wall[y2+1][x1+1]-=1;
        wall[y1+1][x2+1]-=1;
    }
    vector<vector<int>>pre(1002,vector<int>(1002));
    for (int i=1;i<1002;i++) {
        for (int j=1;j<1002;j++) {
            pre[i][j]=wall[i][j]+pre[i-1][j]+pre[i][j-1]-pre[i-1][j-1]; //magic of 2d prefix sums (like the route counting on grids i used to do in math class)
        }
    }
    int ans=0;
    for (int i=1;i<1002;i++){
        for (int j=1;j<1002;j++) {
            ans+=(pre[i][j]==k);
        }
    }
    cout<<ans<<endl;
}
