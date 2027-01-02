#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
	int n,m,k;
    cin>>n>>m>>k;
    //m - max # towers
    //<topweight, # towers>
    vector<pair<int,int>> towers;
    int totalcows=0;
    for (int i=0;i<n;i++) {
        int a,b;
        cin>>a>>b;
        towers.push_back(make_pair(a,b));
    }
    sort(towers.rbegin(), towers.rend());
    queue<pair<int,int>> slots;
    //m,INF
    slots.push(make_pair(LLONG_MAX,m));
    for (auto &a:towers) {
        //note to self, debug: the TLE is because it pushes a new queue entry inside the while loop; a cow type that covers many slots pops them one by one and pushes the same number back, all with the same weight
        int placed=0;
        while (!slots.empty()&&a.first+k<=slots.front().first&&a.second>0) {//add empty condition bc a pop can leave the queue with nothing in it & the next push doesnt happen until after the loop
            int x=min(a.second,slots.front().second);
            slots.front().second-=x;
            a.second-=x;
            if(slots.front().second==0)slots.pop();
            placed+=x;
        }
        if (placed>0) {
            slots.push(make_pair(a.first,placed));
            totalcows+=placed;
        }
    }
    cout<<totalcows<<endl;
}
