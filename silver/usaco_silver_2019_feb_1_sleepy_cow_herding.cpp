#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("herding.in", "r", stdin);
    freopen("herding.out","w",stdout);
    int n;
    cin>>n;
    vector<int> cows(n);
    for (int i=0;i<n;i++) {
        cin>>cows[i];
    }
    sort(cows.begin(), cows.end());
    //min
    int pointer = 0; //right / end pointer
    int maxcows=INT_MIN;
    for (int i=0;i<n;i++) {
        while (pointer<n&&cows[pointer]-cows[i]<n){
            pointer++;
        }
        maxcows=max(maxcows, pointer-i);//pointer minus i because pointer is the which-cow-index-have-we-gotten-to-adding aka representative of the cows we've already added, and i is the start of the interval
    }
    int minmoves=n-maxcows;//just the number of empty spaces~
    //edge case: XXXXX _ _ X
    if (cows[n-1]-cows[n-2]>2&&cows[n-2]-cows[0]==n-2) minmoves=2;
    //edge case: X _ _ XXXXX
    if(cows[1]-cows[0]>2 && cows[n-1]-cows[1]== n-2) minmoves=2;
    cout<<minmoves<<endl;
    //max
    int leftgap=cows[1]-cows[0]-1;
    int rightgap=cows[n-1]-cows[n-2]-1;
    int totalempty=cows[n-1]-cows[0]+1-n;
    cout<<totalempty-min(leftgap,rightgap)<<endl;
}