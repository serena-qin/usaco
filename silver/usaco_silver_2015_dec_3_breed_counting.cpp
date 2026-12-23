#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("bcount.in","r",stdin);
    freopen("bcount.out","w",stdout);
    int n,q;
    cin>>n>>q;
    vector<vector<int>> pre(n+1);
    pre[0]={0,0,0};
    for (int i=1; i<=n;i++) {
        int x;
        cin>>x;
        pre[i].resize(3);
        pre[i][0]=pre[i-1][0];
        pre[i][1]=pre[i-1][1];
        pre[i][2]=pre[i-1][2];
        if (x==1) {
            pre[i][0]++;
        } else if(x==2) {
            pre[i][1]++;
        } else if(x==3) {
            pre[i][2]++;
        }
    }
    for (int i=0;i<q;i++) {
        int a,b;
        cin>>a>>b;
        cout << pre[b][0]-pre[a-1][0] << " " << pre[b][1]-pre[a-1][1] << " " <<pre[b][2]-pre[a-1][2] << endl;
    }
}