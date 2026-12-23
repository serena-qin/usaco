#include <bits/stdc++.h>
#include <cerrno>
using namespace std;
int main() {
    freopen("hps.in","r",stdin);
    freopen("hps.out","w",stdout);
    int n;
    cin>>n;
    vector<vector<int>> rate(n+1);
    rate[0].resize(3);
    for (int i=1;i<n+1;i++) {
        char c;
        cin>>c;
        rate[i].resize(3);
        if (c=='P') {
            rate[i][2]=1;
        } else if (c=='H') {
            rate[i][1]=1;
        } else if (c=='S') {
            rate[i][0]=1;
        }
    }
    int winHP=0;
    int winPH=0;
    int winPS=0;
    int winSP=0;
    int winHS=0;
    int winSH=0;
    vector<vector<int>> progress(6);
    for (int i=0;i<=n;i++) {
        winHP+=rate[i][1];
        winPH+=rate[i][0];
        winPS+=rate[i][2];
        winSP+=rate[i][1];
        winHS+=rate[i][2];
        winSH+=rate[i][0];
    }
    progress[0].resize(n+1);
    progress[1].resize(n+1);
    progress[2].resize(n+1);
    progress[3].resize(n+1);
    progress[4].resize(n+1);
    progress[5].resize(n+1);
    progress[0][0]=winHP;
    progress[1][0]=winPH;
    progress[2][0]=winPS;
    progress[3][0]=winSP;
    progress[4][0]=winHS;
    progress[5][0]=winSH;
    for (int i=1;i<=n;i++) {
        progress[0][i]=progress[0][i-1]+rate[i][0]-rate[i][1];
        winHP=max(winHP,progress[0][i]);

        progress[1][i]=progress[1][i-1]+rate[i][1]-rate[i][0];
        winPH=max(winPH,progress[1][i]);

        progress[2][i]=progress[2][i-1]+rate[i][1]-rate[i][2];
        winPS=max(winPS,progress[2][i]);

        progress[3][i]=progress[3][i-1]+rate[i][2]-rate[i][1];
        winSP=max(winSP,progress[3][i]);

        progress[4][i]=progress[4][i-1]+rate[i][0]-rate[i][2];
        winHS=max(winHS,progress[4][i]);

        progress[5][i]=progress[5][i-1]+rate[i][2]-rate[i][0];
        winSH=max(winSH,progress[5][i]);
    }
    vector<int> ans;
    ans.push_back(winHP);
    ans.push_back(winPH);
    ans.push_back(winPS);
    ans.push_back(winSP);
    ans.push_back(winHS);
    ans.push_back(winSH);
    cout<<*max_element(ans.begin(), ans.end())<<endl;
}