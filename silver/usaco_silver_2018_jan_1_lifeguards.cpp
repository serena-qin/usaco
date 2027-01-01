#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    freopen("lifeguards.in","r",stdin);
    freopen("lifeguards.out","w",stdout);
	int n;
    cin>>n;
    vector<pair<int,int>> intervals;
    vector<tuple<int,int,int>> pref; //location, and start or end, and lifeguard number
    for (int i=0;i<n;i++) {
        int a,b;
        cin>>a>>b;
        intervals.push_back(make_pair(a,b));
        pref.push_back(make_tuple(a,1,i));
        pref.push_back(make_tuple(b,-1,i));
    }
    sort(intervals.begin(), intervals.end());
    sort(pref.begin(), pref.end());
    vector<int> minalone(n,0);
    int totalzero=0;
    int status=0;
    int startalone;
    bool isalone=false;
    int startzero;
    bool iszero=false;
    int activexor=0;
    int whichcow;
    for (int i=0;i<pref.size();i++) {
        status+=get<1>(pref[i]);
        activexor^=get<2>(pref[i]);
        //cout<<status<<" status"<<endl;
        if(status==1&&isalone==false&&1LL*i<pref.size()-1&&get<0>(pref[i+1])!=get<0>(pref[i])) {
            isalone=true;
            startalone=get<0>(pref[i]);
            whichcow=activexor;
            //cout<<startalone<<" start alone"<<endl;
        } else if (status!=1&&isalone==true) {
            minalone[whichcow]+=get<0>(pref[i])-startalone;
            isalone=false;
            //cout<<get<0>(pref[i])<<" end alone"<<endl;
            //cout<<get<0>(pref[i])-startalone<<endl;
        }
        if (status==0&&iszero==false) {
            iszero=true;
            startzero=get<0>(pref[i]);
        } else if (status!=0&&iszero==true) {
            iszero=false;
            totalzero+=get<0>(pref[i])-startzero;
        }
    }
    int totalorig=get<0>(pref[pref.size()-1])-get<0>(pref[0])-totalzero;
    int minnalone=LLONG_MAX;
    for (int x:minalone) {
        minnalone=min(x,minnalone);
    }
    //cout<<totalzero<<" "<<totalorig<<" "<<minnalone<<" ";
    cout<<totalorig-minnalone<<endl;
}
