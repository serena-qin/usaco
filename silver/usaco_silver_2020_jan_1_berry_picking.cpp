#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("berries.in","r",stdin);
    freopen("berries.out","w",stdout);
    int n, k;
    cin >> n>>k;
    vector<int> berries(n);
    for (int i=0;i<n;i++) {
        cin>>berries[i];
    }
    sort(berries.begin(), berries.end());
    reverse(berries.begin(), berries.end());
    int sum=0;
    int ans=0;
    for (int fixmax=1; fixmax<=berries[0]; fixmax++) {
        vector<int> vals;
        vector<int> copy(berries);
        int summ=0;
        sum=0;
        int uhm=fixmax;
        for (int i=0;i<n;i++) { //DEBUG: no loop because just taking the first (largest) values of the leftovers disposed of into vals can fill in the rest of k-summ auto.
            if (copy[i]<uhm) {
                if(copy[0]<uhm)uhm=copy[0]+1;
                break;
            }
            int psh=min(k-summ,copy[i]/uhm);
            summ+=psh;
            copy[i]-=psh*uhm;
            for (int j=0;j<psh;j++) vals.push_back(uhm);
        }
        uhm--;
        sort(copy.rbegin(), copy.rend());
        for (int i=0;i<n&&sum<k;i++) { //DEBUG: adds back the leftovers (copy) from largest to smallest (as copy was just sorted) so we can recycle!~
            vals.push_back(copy[i]);
            summ++;
        }
        vals.resize(k);
        if (summ<k) continue;
        for (int i=k/2; i<k;i++) {
            sum+=vals[i];
        }
        ans=max(sum, ans);
    }
    cout<<ans<<endl;
}
