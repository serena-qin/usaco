#include <bits/stdc++.h>
using namespace std;
int main() {
    freopen("lemonade.in","r",stdin);
    freopen("lemonade.out","w",stdout);
	int n;
    cin>>n;
    vector<int> wait(n);
    for (int i=0;i<n;i++) {
        cin>>wait[i];
    }
    sort(wait.begin(), wait.end());
    reverse(wait.begin(), wait.end());
    int linelength =0;
    for (int w:wait) {
        if (linelength<=w) {
            linelength++;
        } else {
            cout << linelength <<endl;
            break;
        }
    }
    if (linelength==n) cout << n<<endl;
}
