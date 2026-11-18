#include <stdio.h>
#include <vector>
#include <map>
using namespace std;

int main(){
    int t;
    scanf("%d", &t);

    while(t--){
        int n;
        scanf("%d", &n);

        vector<int> a(n);
        for(auto &x : a)
            scanf("%d", &x);

        long long ans = 0;
        map<int, int> mp;
        vector<int> arr;

        for(int i = 0; i < n-4; i++){
            int cur = a[i] + a[i+2] - a[i+4];
            ans += mp[cur];

            if(i >= 2 && arr[i-2] == cur)
                ans--;
            if(i >= 4 && arr[i-4] == cur)
                ans--;

            mp[cur]++;
            arr.push_back(cur);
        }
        printf("%lld\n", ans);
    }
    return 0;
}