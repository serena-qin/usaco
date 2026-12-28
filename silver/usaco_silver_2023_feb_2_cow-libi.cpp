#include <bits/stdc++.h>
using namespace std;
using ll=long long;
ll sq(ll x){
    return x*x;
}
int main() {
	ll n,g;
    cin>>g>>n;
    vector<tuple<ll,ll,ll>> incidents(g);
    for (ll i=0;i<g;i++) {
        cin>> get<1>(incidents[i])>>get<2>(incidents[i])>>get<0>(incidents[i]);
    }
    ll ans=0;
    sort(incidents.begin(), incidents.end());
    for (int i=0;i<n;i++) {
        ll time,x,y;
        cin>>x>>y>>time;
        bool beforebad=false;
        bool afterbad=false;
        ll before=lower_bound(incidents.begin(),incidents.end(),make_tuple(time,LLONG_MAX,LLONG_MAX))-incidents.begin()-1;
        if (before<0) {
            before=LLONG_MAX;
            beforebad=true;
        }
        ll after=lower_bound(incidents.begin(),incidents.end(),make_tuple(time,LLONG_MIN,LLONG_MIN))-incidents.begin();
        if (after==g) {
            after=LLONG_MAX;
            afterbad=true;
        }
        ll dist1=LLONG_MAX, dist2=LLONG_MAX;
        if (!beforebad) dist1=sq(x-get<1>(incidents[before]))+sq(y-get<2>(incidents[before]));
        if(!afterbad)dist2=sq(x-get<1>(incidents[after]))+sq(y-get<2>(incidents[after]));
        if ((beforebad||dist1<=sq(time-get<0>(incidents[before])))&&(afterbad||dist2<=sq(get<0>(incidents[after])-time))) {
            continue;
        }else{
            ans++;
        }
    } 
    cout<<ans<<endl;
}
