#include <bits/stdc++.h>
using namespace std;
#define int long long
bool f(int n, int k, int m, int x) {
    //test if n gallons of milk are given out within k days for a certain x
    int g=0;
    int days=0;
    while (days<k&&g<n) {
        int y = (n-g)/x;
        if (y<=m) {
	        g+=(k-days)*m;
            break;
	    } else {
	        int d=(n-g-x*y)/y+1;//d needs +1 to include the current batch's final day
    	    d=min(d,k-days);//because the possible same-adds might be greater than the number of days left
	        g+=d*y;
	        days+=d;
	    }
    }
    if (g>=n) return true;
    return false;
}
signed main() {
    freopen("loan.in", "r",stdin);
    freopen("loan.out","w",stdout);
	int n,k,m;
    cin>>n>>k>>m;
    //1 to n;
    int low=1;
    int high=n;
    int mid;
    while (high>low) {
        mid=low+(high-low+1)/2;
        if (f(n,k,m,mid)) {
            low=mid;
        } else {
            high=mid-1;
        }
    }
    cout<<low<<endl;
}
