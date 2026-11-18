#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin >> t;

    while(t--){
        int n, m;
        cin >> n >> m;

        vector<int> carrot(n);
        for(int i = 0; i < n; i++)
            cin >> carrot[i];

        vector<int> jumlah(m + 2);
        for(int i = 0; i < n; i++)
            jumlah[carrot[i]] += 1;

        for(int i = m; i >= 1; i--)
            jumlah[i-1] += jumlah[i];

        int ans = 0;
        for(int i = 1; i <= m; i++){
            int now = jumlah[i];

            if(i*2 <= m)
                now += jumlah[2*i] - jumlah[2*i + 1];
            
            ans = max(ans, now);
        }
        cout << ans << "\n";
    }
    return 0;
}