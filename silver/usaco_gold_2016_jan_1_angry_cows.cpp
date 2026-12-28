#include <bits/stdc++.h>
using namespace std;
#define int long long
int b(int r, const vector<int>& bales, int x) {
    //left
    int rr=r;
    int leftp=x-rr;
    while (rr>0) {
        int uhm=lower_bound(bales.begin(),bales.end(),leftp)-bales.begin();
        if (uhm<0) break;
	    rr-=2;
        if (bales[uhm]-rr>=leftp)break;
	    leftp=bales[uhm]-rr;
    }
    if (leftp>bales[0]) return 0; //0 means chain can't reach the first bale: blast is too far right (feedback for a())
    //right
    int rightp=x+r;
    while (r>0) {
        int uhmm=upper_bound(bales.begin(),bales.end(),rightp)-bales.begin()-1;
        if (uhmm<0) break;
	    r-=2;
	    if (bales[uhmm]+r<=rightp)break;
        rightp=bales[uhmm]+r;
    }
    if (rightp<bales[bales.size()-1]) return 1; //1 means left is fine, but chain can't reach the last bale: blast is too far left (feedback for a())
    return 2;//2 means all good, this works, a-ok!~
}
bool a(int r, const vector<int>& bales) {
    int low=0;
    int high=bales.size()-1;
    int mid;
    while (high>low) {
        mid = low+(high-low+1)/2;
	    int testthis= b(r,bales,bales[mid]+r);
        if (testthis==2) return true;
        if (testthis==1) low=mid;
        if (testthis==0) high=mid-1;
    }
    return b(r,bales,bales[low]+r)==2; //dont just give up and return false here, we still get to test the last candidate!~
}
signed main() {
    freopen("angry.in","r",stdin);
    freopen("angry.out","w",stdout);
    int n;
    cin>>n;
    vector<int> bales(n);
    for (int i=0;i<n;i++) {
        cin>>bales[i];
        bales[i]*=2;
    }
    sort(bales.begin(),bales.end());
    //1 to n/2
    int low=1;
    int high=bales[n-1]-bales[0];
    int mid;
    while (high>low) {
        mid=low+(high-low)/2; //not +1 aka upper mid cuz this ones reversed; if possible its not go up, its go down cuz we want minimum blast strength value
        if (a(mid,bales)) {
            high=mid;
        } else {
	        low=mid+1;
        }
    }
    cout<<low/2<<"."<<low%2*5<<endl;
}