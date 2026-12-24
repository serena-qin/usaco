#include <bits/stdc++.h>
using namespace std;

//code made through the instructions of the Competitive Programming Initiative (https://usaco.guide/problems/usaco-1063-rectangular-pasture/solution).
//i take no credit for the creation of this code, and it is only here to serve as a part of my
//USACO learning experience archive.

int main() {
    int n;
    cin>>n;
    vector<pair<int,int>> cows(n);
    for (int i=0;i<n;i++) {
        cin>>cows[i].first>>cows[i].second;
    }
    sort(cows.begin(), cows.end()); //coordinate compression: instead of 0,5,6,9 as the given coords, for instance, we compress it to 0,1,2,3. that makes things simpler.
    vector<int> origx; //origx and origy to store original xcoords and ycoords of given cows separately before the coord compresion
    vector<int> origy;
    for (int i=0;i<n;i++) {
        origx.push_back(cows[i].first);
        origy.push_back(cows[i].second);
    }
    sort(origx.begin(), origx.end()); //gotta sort them to then compress them
    sort(origy.begin(),origy.end());
    for (int i=0;i<n;i++) {
        //we use lower_bound to locate the position (as in, index/rank) where the original x-coordinate appears in origx, same with ycoord and origy.
        //we can use lower_bound to do this b/c it gets the index pointer to the smallest element greater or EQUAL to the given target
        //however, since it returns an iterator (index pointer), we subtract orig?.begin() to cancel it out and get an integer!~
        cows[i].first=lower_bound(origx.begin(), origx.end(), cows[i].first)-origx.begin();
        cows[i].second=lower_bound(origy.begin(), origy.end(), cows[i].second)-origy.begin();
    }
    //build 2d prefix sums to count cows below and about each y-coord (the "barrier line")
    vector<vector<int>> prebelow(n, vector<int>(n+1,0)); //prefix sum for below (n+1 bc we must include the option of choosing the two boundary cows themselves
    vector<vector<int>> preabove(n, vector<int>(n+1,0));

    //note: y is indexed in 0, x in 1. specifically x = 1 means the first cow, while y = 0 means the lowest compressed y-coordinate.
    //note: thus, thru this code, prebelow[bottom][j+1] includes cows 0 through j. prebelow[bottom][i] includes cows 0 through i-1.
    for (int y=0;y<n;y++) {
        for (int x=1; x<=n; x++) {
            prebelow[y][x]=prebelow[y][x-1]+(cows[x-1].second<y); //add another cow below to the previous prebelow value if cows[x-1].second<y is true (if true, the parenthesis outputs 1. else, 0)
            preabove[y][x]=preabove[y][x-1]+(cows[x-1].second>y);
        }
    }
    long long total=0;//total # of valid rectangles
    for (int i=0;i<n;i++) {
        for (int j=i+1;j<n;j++) { //j starts from i+1 dont choose the 2nd boundary cow to be someone already scanned and dealt with thru i
            int bottom=min(cows[i].second, cows[j].second); //the bottom boundary of the base rectangle is...
            int top=max(cows[i].second, cows[j].second);
            int a=prebelow[bottom][j+1] - prebelow[bottom][i]; //j+1 and i because remember, the value in the second bracket "x" is the rank of the cow, not its true given coord (which is negligible here)
            int b=preabove[top][j+1]-preabove[top][i];
            total+=1LL*(a+1)*(b+1); //apparently u can multiply things by 1LL...
        }
    }
    cout<<total + n+1<<endl;//remember, individual cow cells count too! and so does a COMPLETELY EMPTY SUBSET-
}