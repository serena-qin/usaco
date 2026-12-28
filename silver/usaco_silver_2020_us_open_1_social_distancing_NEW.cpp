#include <bits/stdc++.h>
using namespace std;
using ll = long long;
bool f(ll d, const vector<pair<ll,ll>>& grass, ll n, ll m) {
    ll pointer=grass[0].first;
    ll down=1;
    ll interv=0;
    ll target=pointer+d;
    while (down<n) {
        down++;
        while (interv<m&&target>grass[interv].second) {
            interv++;
        }
        if (interv==m) return false; //Because interv==m means you've gone past the last available interval
        //^^ also replaces the old "pointer<grass[grass.size()-1]" condition more accurately lol
        pointer=max(target, grass[interv].first);
        target=pointer+d;
    }
    if (down==n) return true;
    return false;
}
int main() {
    freopen("socdist.in","r",stdin);
    freopen("socdist.out","w",stdout);
    ll n,m;
    cin>>n>>m;
    vector<pair<ll,ll>> grass;
    for (int i=0;i<m;i++) {
        ll a,b;
        cin>>a>>b;
        grass.push_back(make_pair(a,b));
    }
    sort(grass.begin(),grass.end());
    //1, n-1
    ll low=1;
    ll high=grass[m-1].second-grass[0].first; //how far is the last available grazing spot aka the endpoint of the last grazing patch FROM the first available grazing spot aka the startpoint of the first grazing patch
    ll d;
    while (low<high) {
        d=low+(high-low+1)/2; //uppermid, aka high-low+1 instead of high-low, prevents an infinite loop when low and high differ by 1.
        if (f(d, grass, n,m)) {
            low=d;
        } else {
            high=d-1;
        }
    }
    cout<<low<<endl;
}