#include <bits/stdc++.h>
using namespace std;
#define int long long
bool sortt(const pair<int,int>&a, const pair<int,int>&b) {
    return a.second>b.second;
}
signed main() {
    freopen("split.in","r",stdin);
    freopen("split.out","w",stdout);
    int n;
    cin>>n;
    vector<pair<int,int>> coords;
    int minx=INT_MAX;
    int miny=INT_MAX;
    int maxx=INT_MIN;
    int maxy=INT_MIN;
    for (int i=0;i<n;i++) {
        int a,b;
        cin>>a>>b;
        minx=min(minx,a);
        maxx=max(maxx,a);
        miny=min(miny,b);
        maxy=max(maxy,b);
        coords.push_back(make_pair(a,b));
    }
    int total=0;
    for (int dir=0;dir<2;dir++) {
        sort(coords.begin(), coords.end(), sortt);
        vector<pair<int,int>> pre(n+1); //max x, min x. min, max
        vector<pair<int,int>> suf(n+1); //bottom to top. min, max
        pre[0]=suf[n]={INT_MAX,INT_MIN};//cuz its not prefix SUM its prefix MAX and MIN lmao
        for (int i=1;i<=n;i++) {
            pre[i].first=min(pre[i-1].first,coords[i-1].first);
            pre[i].second=max(pre[i-1].second,coords[i-1].first);
        }
            //REMEMBER: suf 1-indexed, pre 0-indexed
        for (int i=n-1;i>=0;i--) {
            suf[i].first=min(suf[i+1].first,coords[i].first);
            suf[i].second=max(suf[i+1].second,coords[i].first);
        }
        for (int i=0; i<n-1;i++) { //n-1 cuz coord(n-1+1=n)out of bound
            if (coords[i].second==coords[i+1].second)continue;//If both sides of the split have the same y, the two rectangles can touch or overlap along that line, which the problem forbids, so this i arrangement is impossible
            int curtotal=0;
            curtotal+=(maxx-minx) * (coords[i].second-coords[i+1].second);
            curtotal+=(maxx-pre[i+1].second)*(maxy-coords[i].second);
            curtotal+=(pre[i+1].first-minx)*(maxy-coords[i].second);
            //now for the bottom. suffix part
            curtotal+=(maxx-suf[i+1].second)*(coords[i+1].second-miny);
            curtotal+=(suf[i+1].first-minx)*(coords[i+1].second-miny);
            total=max(total,curtotal);
        }
        for (auto &c:coords)swap(c.first,c.second);
        swap(minx,miny);
        swap(maxx, maxy); //we do this cuz the line can be hori or verti, and swap x and y values for the same code to work for both
    }
    cout<<total<<endl;
}
//minx=1
//maxx=14
//miny=1
//maxy=12
//curtotal+=13*4=52
//curtotal+=10*2=20->72

//curtotal+=0;
//curtotal+=35
