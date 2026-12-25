#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >>t;
    for (int bruh=0; bruh<t;bruh++) {
        int n,m;
        cin>>n>>m;
        vector<int> mod(n);
        for (int i=0;i<n;i++) {
            int x;
            cin>>x;
            mod[i]=x%m;
        }
        sort(mod.begin(),mod.end());
        vector<int>extended;
        for(int i=0;i<n;i++) {
            extended.push_back(mod[i]-m);
        }
        for (int i=0;i<n;i++) extended.push_back(mod[i]); //extended is new, remember to add the original mod[i] values too!
        for (int i=0;i<n;i++) extended.push_back(mod[i]+m);
        vector<long long> pre(3*n+1); //prefix sums to make adding things up in our next step SUUUPER easy!
        for (int i=0;i<extended.size();i++) {
            pre[i+1]=1LL*(pre[i]+extended[i]);
        }
        //we're adding a[i]+M and a[i]-M so that any i can be the median and its surrounding n elements can be anywhere
        //and the median is designed to be the mod value to strive for (bring all other values the same as)
        long long ans = LLONG_MAX;
        for (int i=n;i<2*n;i++) {//for every i, make it the median
            int left=i-n/2; //find the left edge of a group of n items around 'i'
            int right=left+n-1;
            long long targetmod=extended[i]; //we wanna get all values to value a[i] mod m
            long long leftcost=targetmod*(i-left)-(pre[i]-pre[left]); //count how many total steps items on the left take to move UP to `targetmod`
            long long rightcost=(pre[right+1]-pre[i+1])-targetmod*(right-i);
            long long cost=leftcost+rightcost; //add the left steps and right steps together for the total operational cost of this group
            ans=min(ans,cost);//save this cost if it is cheaper than the best cost we have seen so far! we want the least cost in the end!~
        }
        cout<<ans<<endl;
    }
}

