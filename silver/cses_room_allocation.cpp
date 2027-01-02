#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
	int n;
    cin>>n;
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> times;
    for (int i=0;i<n;i++) {
        int a,b;
        cin>>a>>b;
        times.push(make_tuple(a,b,i));
    }
    vector<int> assignments(n); 
    priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> rooms;
    rooms.push(make_tuple(LLONG_MAX,LLONG_MAX,0));
    int ans=0;
    int curroom=1;
    while (!times.empty()) {
        if (get<0>(rooms.top())<get<0>(times.top())) {
            rooms.push(make_tuple(get<1>(times.top()), get<0>(times.top()), get<2>(times.top())));
            assignments[get<2>(times.top())]=assignments[get<2>(rooms.top())];
            times.pop();
            rooms.pop();
        } else {
            rooms.push(make_tuple(get<1>(times.top()), get<0>(times.top()), get<2>(times.top())));
            ans++;
            assignments[get<2>(times.top())]=curroom;
            curroom++;
            times.pop();
        }
    }
    cout<<ans<<endl;
    for (int x:assignments) {
        cout<<x<<" ";
    }
    cout<<endl;
}