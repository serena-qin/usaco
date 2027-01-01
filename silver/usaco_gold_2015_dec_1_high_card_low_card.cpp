#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("cardgame.in","r",stdin);
    freopen("cardgame.out","w",stdout);
	int n;
    cin>>n;
    int uhmm;
    vector<int> cards(2*n+1);
    vector<int> elsie;
    vector<int> bessie;
    //1=elsie
    //0=bessie
    for (int i=0;i<n;i++) {
        int x;
        cin>>x;
        cards[x]=1;
        elsie.push_back(x);
    }
    for (int i=1;i<2*n+1;i++) {
        if (cards[i]==0) {
            bessie.push_back(i);
        }
    }
    sort(bessie.begin(),bessie.end());
    vector<int> bessie1;
    vector<int>bessie2;

    for (int i=0;i<n;i++) {
        if (i<n/2) {
            bessie2.push_back(bessie[i]);

        } else {
            bessie1.push_back(bessie[i]);
        }
    }
    //tophalf
    int pts=0;
    for (int i=0;i<n/2;i++) {
        int x=upper_bound(bessie1.begin(), bessie1.end(),elsie[0])-bessie1.begin();
        if (x==bessie1.size()) {
            bessie1.erase(bessie1.begin());
            elsie.erase(elsie.begin());
        } else {
            bessie1.erase(bessie1.begin()+x);
            elsie.erase(elsie.begin());
            pts++;
        }
    }
    for (int i=0;i<n/2;i++) {
        int x=lower_bound(bessie2.begin(), bessie2.end(),elsie[0])-bessie2.begin()-1;
        if (x<0) { //when we're looking at different values, the undesired/unreachable conditions differ
            bessie2.erase(bessie2.begin()+(bessie2.size()-1));//...and the card we choose to discard optimally changes as well
            elsie.erase(elsie.begin());
        } else {
            bessie2.erase(bessie2.begin()+x);
            elsie.erase(elsie.begin());
            pts++;
        }
    }
    cout<<pts<<endl;
}
