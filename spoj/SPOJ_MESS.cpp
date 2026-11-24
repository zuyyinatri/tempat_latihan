#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <string>
#include <vector>
#include <queue>
#include <map>
using namespace std;

#define N 5005

struct graph{
    long vertexCount, edgeCount;
    vector<vector<long>> adjList;

    void init(long v){
        vertexCount = v;
        edgeCount = 0;
        for(int i=0; i<vertexCount; i++)
            adjList.push_back(vector<long>());
    }

    void add_edge(long vertex1, long vertex2){
        adjList[vertex1].push_back(vertex2);
        adjList[vertex2].push_back(vertex1);
        edgeCount++;
    }

    void bfs(vector<long> &result, long start){
        vector<bool> visited(vertexCount, false);
        queue<long> q;

        q.push(start);
        visited[start] = true;
        result.push_back(start);

        while(!q.empty()){
            long temp = q.front();
            q.pop();

            for(size_t i = 0; i < adjList[temp].size(); i++){
                long vertex = adjList[temp][i];
                if (!visited[vertex]){
                    q.push(vertex);
                    visited[vertex] = true;
                    result.push_back(vertex);
                }
            }
        }
    }
};

graph GS, GM;
map<string,int> idx;
string subj[N];
int sem[N];

int getId(const char *s){
    string key(s);
    auto it = idx.find(key);
    if (it != idx.end())
        return it->second;

    int id = (int)idx.size();
    idx[key] = id;
    return id;
}

void setSubj(int a, const string &val){
    vector<long> r;
    GS.bfs(r, a);

    for(size_t i = 0; i < r.size(); i++)
        subj[r[i]] = val;
}

void setSem(int a, int val){
    vector<long> r;
    GM.bfs(r, a);

    for(size_t i = 0; i < r.size(); i++)
        sem[r[i]] = val;
}

void linkS(int a, int b){
    GS.add_edge(a, b);

    if (subj[a] != "") {
        string tmp = subj[a];
        setSubj(a, tmp);
    } else if (subj[b] != "") {
        string tmp = subj[b];
        setSubj(b, tmp);
    }
}

void linkM(int a, int b){
    GM.add_edge(a, b);
    
    if (sem[a] != 0)
        setSem(a, sem[a]);
    else if (sem[b] != 0)
        setSem(b, sem[b]);
}

bool connected(graph &g, int a, int b){
    vector<long> r;
    g.bfs(r, a);

    for(size_t i = 0; i < r.size(); i++)
        if (r[i] == b)
            return true;

    return false;
}

int main(){
    GS.init(N);
    GM.init(N);

    char w0[256], w1[256], w2[256], w3[256], w4[256];
    while (scanf("%255s", w0) == 1){
        if (strcmp(w0, "END") == 0)
            break;

        if (strcmp(w0, "!") == 0){
            scanf("%255s %255s", w1, w2);
            int a = getId(w1);

            if (strcmp(w2, "studies") == 0){
                scanf("%255s", w3);
                setSubj(a, string(w3));
            } else if (strcmp(w2, "enters") == 0){
                scanf("%255s %255s", w3, w4);
                setSem(a, atoi(w4));
            } else {
                scanf("%255s", w3);
                int b = getId(w3);
                scanf("%255s", w4);

                if (w4[0] == 'c'){
                    scanf("%255s %255s %255s", w1, w2, w3);
                    linkS(a, b);
                } else {
                    scanf("%255s %255s %255s", w1, w2, w3);

                    if (w3[0] == 's')
                        linkM(a, b);
                    else {
                        linkS(a, b);
                        linkM(a, b);
                    }
                }
            }
        } else {
            scanf("%255s", w1);
            if (strcmp(w1, "What") == 0){
                scanf("%255s %255s %255s", w2, w3, w4);
                int a = getId(w3);

                if (subj[a] == "")
                    printf("Sorry, I have no clue yet\n");
                else
                    printf("%s studies %s\n", w3, subj[a].c_str());

            } else if (strcmp(w1, "Which") == 0){
                scanf("%255s %255s %255s %255s", w2, w3, w4, w0);
                int a = getId(w4);

                if (sem[a] == 0)
                    printf("Sorry, I have no clue yet\n");
                else
                    printf("%s enters semester %d\n", w4, sem[a]);

            } else {
                char A[256], B[256];
                scanf("%255s %255s %255s %255s", A, w2, B, w3);
                int a = getId(A), b = getId(B);

                bool sameSubj = connected(GS, a, b) || (subj[a] != "" && subj[a] == subj[b]);
                bool diffSubj = subj[a] != "" && subj[b] != "" && subj[a] != subj[b];
                bool sameSem = connected(GM, a, b) || (sem[a] != 0 && sem[a] == sem[b]);
                bool diffSem = sem[a] != 0 && sem[b] != 0 && sem[a] != sem[b];

                if (sameSubj && sameSem)
                    printf("Yes, %s and %s are classmates\n", A, B);
                else if (diffSubj || diffSem)
                    printf("No, this is not possible\n");
                else if (sameSubj)
                    printf("Possible, given that %s and %s study the same subject\n", A, B);
                else if (sameSem)
                    printf("Possible, given that %s and %s are in the same semester\n", A, B);
                else
                    printf("Sorry, I have no clue yet\n");
            }
        }
    }
    return 0;
}