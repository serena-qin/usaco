#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("haybales.in","r",stdin);
    freopen("haybales.out","w",stdout);
	int n,q;
    cin>>n>>q;
    vector<int>bales(n);
    for (int i=0;i<n;i++) {
        cin>>bales[i];
    }
    sort(bales.begin(), bales.end());
    for (int i=0;i<q;i++) {
        int start,end;
        cin>>start>>end;
        int a=lower_bound(bales.begin(),bales.end(),start)-bales.begin();
        int b=upper_bound(bales.begin(),bales.end(),end)-bales.begin();
        if(a==b&&a==n) {
            cout<<0<<endl;
        }else {
            cout<<b-a<<endl;
        }
    }
}
