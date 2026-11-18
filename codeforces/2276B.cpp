#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    cin >> t;

    while(t--){
        string s;
        cin >> s;
        int n = s.length();
        int plus = 0, minus = 0;

        for(int i = 1; i < n-1; i++){
            char a = s[i-1], b = s[i], c = s[i+1];
            if(a == b && b == c)
                plus = 1;
            else if(a == c && a != b)
                minus = 1;
        }

        cout << 1 + plus + minus << endl;
    }
    return 0;
}