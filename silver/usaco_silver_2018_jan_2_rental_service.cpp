#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
    freopen("rental.in","r",stdin);
    freopen("rental.out","w",stdout);
    int n,m,r;
    cin>>n>>m>>r;
    vector<int> cowprod(n);
    for (int i=0;i<n;i++) {
        cin>>cowprod[i];
    }
    sort(cowprod.rbegin(), cowprod.rend());
    vector<pair<int,int>> milk;
    vector<int> rent;
    for (int i=0;i<m;i++) {
        int a,b;
        cin>>a>>b;
        milk.push_back(make_pair(b,a));
    }
    sort(milk.rbegin(), milk.rend());
    for (int i=0;i<r;i++) {
        int a;
        cin>>a;
        rent.push_back(a);
    }
    sort(rent.rbegin(), rent.rend());
    vector<int> premilk(n+2);
    int cow=0;
    int k=0;
    for (int i=1;i<=n;i++) {//pre milk
        premilk[i]=premilk[i-1];
        int cur=cowprod[i-1];
        while (k<m&&cur>0) {
            int x=min(cur,milk[k].second);
            premilk[i]+=x*(milk[k].first);
            cur-=x;
            milk[k].second-=x;
            if (cur==0) cow++;
            if (milk[k].second==0) {
                k++;
            }
        }
    }
    vector<int> prerent(n+2);
    for (int i=1;i<=min(n,r);i++) { //prerent, min(n,r) cuz rent[i-1] can go out of bounds when i>r.
        prerent[i]=prerent[i-1]+rent[i-1];
    }
    int total=0;
    for (int i=0;i<=n;i++) {
        total=max(total, premilk[i]+prerent[min(n-i,r)]);//again, cuz what if i>r
    }
    cout<<total<<endl;
}