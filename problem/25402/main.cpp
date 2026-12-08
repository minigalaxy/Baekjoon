#include <iostream>

#include <vector>
#include <stack>

int N;

std::vector<int> edge[250'001];
int tree_parent[250'001];

int Q;

int parent[250'001];
int rank[250'001];
int cnt[250'001];
int visited[250'001];

int s[250'000];

void init_tree_parent(){
    std::stack<int> st;
    st.push(1);

    tree_parent[1] = 1;

    while(!st.empty()){
        int c = st.top();
        st.pop();

        for(int next: edge[c]){
            if(next == tree_parent[c]) continue;

            tree_parent[next] = c;
            st.push(next);
        }
    }
}

int find_root(int a){
    return (parent[a] == a) ? a : parent[a] = find_root(parent[a]);
}

void union_root(int a, int b){
    int ra = find_root(a);
    int rb = find_root(b);

    if(ra == rb) return;

    if(rank[ra] > rank[rb]){
        cnt[ra] += cnt[rb];
        parent[rb] = ra;
    } else if(rank[ra] < rank[rb]) {
        cnt[rb] += cnt[ra];
        parent[ra] = rb;
    } else {
        cnt[ra] += cnt[rb];
        parent[rb] = ra;
        ++rank[ra];
    }
}

long long con_str(long long n){
    return (n * (n - 1)) / 2;
}

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N;

    for(int i = 1; i <= N; ++i) cnt[i] = 1, rank[i] = 1;

    for(int i = 0; i < N - 1; ++i){
        int A, B;
        std::cin >> A >> B;

        edge[A].push_back(B);
        edge[B].push_back(A);
    }

    init_tree_parent();

    std::cin >> Q;

    while(Q--){
        int K;
        std::cin >> K;
        
        for(int i = 0; i < K; ++i){
            std::cin >> s[i];
            parent[s[i]] = s[i];
            cnt[s[i]] = 1;
            rank[s[i]] = 1;
            visited[s[i]] = Q + 1;
        }

        for(int i = 0; i < K; ++i)
            if(visited[tree_parent[s[i]]] == Q + 1) union_root(tree_parent[s[i]], s[i]);

        long long S = 0;

        for(int i = 0; i < K; ++i){
            int r = find_root(s[i]);

            if(r == s[i]) S += con_str(cnt[r]);
        }

        std::cout << S << '\n';
    }

    return 0;
}