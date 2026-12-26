#include <bits/stdc++.h>
using namespace std;
using ll=long long;
int main() {
    ll n, m;
    cin>>n>>m;
    vector<ll> afreq(m+1);
    vector<ll> bfreq(m+1);
    for (ll i=0;i<n;i++) {
        int a,b;
        cin>>a>>b;
        afreq[a]++; 
        bfreq[b]++;
    }
    //formula is: (# pairs with a(i) + a(j) <= k) - (# pairs with b(i) + b(j) <k)
    vector<ll> asum(2*m+1);
    vector<ll> bsum(2*m+1);
    for (ll i=0;i<(m+1);i++){
        for (ll j=0;j<m+1;j++) {
            asum[i+j]+=afreq[i]*afreq[j];
            bsum[i+j]+=bfreq[i]*bfreq[j];
        }
    }
    ll x=asum.size();
    vector<ll> apre(2*m+2);
    vector<ll> bpre(2*m+2);
    for (ll i=0;i<x;i++) {
        apre[i+1]=asum[i]+apre[i];
        bpre[i+1]=bsum[i]+bpre[i];
    }
    for (ll k=1;k<=2*m+1;k++){
        cout<<apre[k]-bpre[k-1]<<endl;
    }
}
