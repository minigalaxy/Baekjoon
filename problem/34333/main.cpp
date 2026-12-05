#include <iostream>

#include <vector>
#include <stack>

#include <algorithm>

int N, Q;
int A[500'001];
std::vector<int> edge[500'001];

int order = 0;
int in[500'001], out[500'001];
int tree[500'001];

int A_max[500'001];

void init_tree(){
    std::stack<int> s;
    std::stack<int> s_max;
    bool visited[500'001] = { false, };

    s.push(1);
    s_max.push(A[1]);
    
    while(!s.empty()){
        int cur = s.top();
        int cur_max = s_max.top();

        if(visited[cur]){
            out[cur] = order;

            s.pop();
            s_max.pop();

            continue;
        }

        order++;
        in[cur] = order;
        tree[order] = cur;
        A_max[cur] = cur_max;

        visited[cur] = true;

        for(int next: edge[cur]){
            if(!visited[next]){
                s.push(next);
                s_max.push(std::max(cur_max, A[cur]));
            }
        }
    }
}

struct LazySeg
{
    long long val;
    int lazy;
    bool has_lazy = false;
};

LazySeg S[2'000'000];
int changed[2'000'000] = { 0, };

void init_seg(int l, int r, int idx){
    if(l == r){
        S[idx].val = A[tree[l]];
        return;
    }

    int m = (l + r) / 2;

    init_seg(l, m, idx * 2);
    init_seg(m + 1, r, idx * 2 + 1);

    S[idx].val = S[idx * 2].val + S[idx * 2 + 1].val;
}
void push_seg(int l, int r, int idx){
    if(changed[idx] && l != r){
        changed[idx * 2] = changed[idx];
        changed[idx * 2 + 1] = changed[idx];
    }

    if(!S[idx].has_lazy) return;

    S[idx].val = 1LL * S[idx].lazy * (r - l + 1);

    if(l != r){
        S[idx * 2].lazy = S[idx].lazy;
        S[idx * 2 + 1].lazy = S[idx].lazy;

        S[idx * 2].has_lazy = true;
        S[idx * 2 + 1].has_lazy = true;
    }

    S[idx].has_lazy = false;
}
void update_seg(int a, int b, int val, int l, int r, int idx){
    push_seg(l, r, idx);

    if(b < l || r < a) return;

    if(changed[idx] >= b - a + 1) return;
    if(a <= l && r <= b){
        changed[idx] = b - a + 1;

        S[idx].has_lazy = true;
        S[idx].lazy = val;

        push_seg(l, r, idx);

        return;
    }
    

    int m = (l + r) / 2;

    update_seg(a, b, val, l, m, idx * 2);
    update_seg(a, b, val, m + 1, r, idx * 2 + 1);

    S[idx].val = S[idx * 2].val + S[idx * 2 + 1].val;
}
long long query_seg(int a, int b, int l, int r, int idx){
    push_seg(l, r, idx);

    if(b < l || r < a) return 0LL;
    if(a <= l && r <= b) return S[idx].val;

    int m = (l + r) / 2;

    return query_seg(a, b, l, m, idx * 2) + query_seg(a, b, m + 1, r, idx * 2 + 1);
}

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> Q;

    for(int i = 1; i <= N; ++i) std::cin >> A[i];

    for(int i = 0; i < N - 1; ++i){
        int u, v;
        std::cin >> u >> v;
    
        edge[u].push_back(v);
        edge[v].push_back(u);
    }

    init_tree();
    init_seg(1, N, 1);

    while(Q--){
        int q, i;
        std::cin >> q >> i;

        if(q == 1) update_seg(in[i], out[i], A_max[i], 1, N, 1);
        if(q == 2) std::cout << query_seg(in[i], out[i], 1, N, 1) << '\n';
    }

    return 0;
}