#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int t;
    cin >> t;

    while(t--){
        int n, c;
        cin >> n >> c;

        vector<int> stall(n);
        for(int i = 0; i < n; i++)
            cin >> stall[i];

        sort(stall.begin(), stall.end());

        int low = 1, high = stall[n-1] - stall[0], ans = 0;
        while(low <= high){
            int mid = (low + high)/2;
            int sapi_ditaruh = 1;
            int last = stall[0];

            for(int i = 1; i < n; i++){
                if(stall[i] - last >= mid){
                    sapi_ditaruh++;
                    last = stall[i];

                    if(sapi_ditaruh == c)
                        break;
                }
            }

            if(sapi_ditaruh == c){
                ans = mid;
                low = mid+1;
            } else
                high = mid-1;
        }

        cout << ans << endl;
    }
    return 0;
}