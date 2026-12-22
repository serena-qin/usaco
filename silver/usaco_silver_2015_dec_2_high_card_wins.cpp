#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("highcard.in","r",stdin);
    freopen("highcard.out","w",stdout);
	int n;
    cin>>n;
    int uhmm;
    vector<int> cards(2*n);
    vector<int> elsie;
    for (int i=0; i<n;i++) {
        cin >>uhmm;
        cards[uhmm-1]=1;
        elsie.push_back(uhmm-1);
    }
    int bessiepoints=0;
    for (int e:elsie) {
        int pointer=e+1;
        bool found=false;
        while (!found && pointer<2*n) {
            if (cards[pointer]==0) {
                found=true;
                cards[pointer]=3;
                bessiepoints++;
            }
            pointer++;
        }
    }
    cout<<bessiepoints<<endl;
}
