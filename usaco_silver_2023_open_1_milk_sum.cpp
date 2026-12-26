#include <bits/stdc++.h>
using namespace std;
using ll=long long;
int main() {
    ll n;
    cin>>n;
    vector<pair<ll,ll>> cowsort(n+1);
    vector<pair<ll,ll>> cowprod(n+1);
    for (int i=1;i<=n;i++) {
        cin >> cowsort[i].first;
        cowprod[i].first=cowsort[i].first;
        cowsort[i].second=i;
    }
    sort(cowsort.begin()+1, cowsort.end());
    for (int i=1;i<=n;i++) {
        cowprod[cowsort[i].second].second = i;
    }
    ll t=0;
    for (int i=1;i<=n;i++) {
        t+=cowsort[i].first * i;
    }
    vector<ll> precowsort(n+2);
    for (int i=1;i<=n;i++) {
        precowsort[i+1]=precowsort[i]+cowsort[i].first;
    }
    int q;
    cin>>q;
    for (int qq=0;qq<q;qq++) {
        ll v,j;
        cin>>v>>j;
        ll temp =1LL*t;
        ll target = lower_bound(cowsort.begin()+1, cowsort.end(), make_pair(j, v)) - cowsort.begin();
        if (target>cowprod[v].second) target--;
        if (target<cowprod[v].second) {
            temp+=precowsort[cowprod[v].second]-precowsort[target];
        } else if (target>cowprod[v].second) {
            temp-=precowsort[target+1]-precowsort[cowprod[v].second+1];
        }
        temp -= cowprod[v].first*cowprod[v].second;
        temp += j*target;
        cout<<temp<<endl;
    }
}
