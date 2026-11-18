#include <bits/stdc++.h>
using namespace std;

int main(){
    int t;
    scanf("%d", &t);

    while(t--){
        int n;
        cin >> n;

        string str;
        cin >> str;

        vector<int> st;
        vector<bool> unprinted(n + 1, false);

        for(int i = 1; i <= n; i++){
            char c = str[i - 1];
            if(c == '1'){
                st.push_back(i);
                unprinted[i] = true;
            } else if(c == '2'){
                if(!st.empty()){
                    unprinted[st.back()] = false;
                    st.pop_back();
                    unprinted[i] = true;
                }
            }
        }

        vector<int> res;
        for(int i = 1; i <= n; i++)
            if(unprinted[i]) 
                res.push_back(i);

        printf("%d\n", (int)res.size());
        for(int x : res) 
            printf("%d ", x);
        printf("\n");
    }
    return 0;
}