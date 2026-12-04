#include <iostream>
#include <vector>
#include <algorithm>

int N, Q;

int A[500'001];
int A_max[500'001];

int indices[500'001];

int in[500'001], out[500'001], order = 0;
long long sum[2'000'000];
long long change[2'000'000];
bool changed[2'000'000] = { false, };
bool queried[2'000'000] = { false, };

std::vector<int> graph[500'001];

void init_in_out(int cur, int parent, int cur_max){
    A_max[cur] = cur_max;
    in[cur] = ++order;
    indices[order] = cur;

    for(int next: graph[cur])
        if(next != parent) init_in_out(next, cur, std::max(cur_max, A[cur]));

    out[cur] = order;
}

long long init_sum(int l, int r, int idx){
    if(l == r) return sum[idx] = A[indices[l]];
    
    int m = (l + r) / 2;

    return sum[idx] = init_sum(l, m, idx * 2) + init_sum(m + 1, r, idx * 2 + 1);
}

void push(int l, int r, int idx){
    if(!changed[idx]) return;

    sum[idx] = change[idx] * (r - l + 1);

    if(l != r){
        change[idx * 2] = change[idx];
        change[idx * 2 + 1] = change[idx];

        changed[idx * 2] = true;
        changed[idx * 2 + 1] = true;

        queried[idx * 2] = true;
        queried[idx * 2 + 1] = true;
    }

    changed[idx] = false;
}

void update(int node, int l, int r, int idx){
    push(l, r, idx);

    if(out[node] < l || in[node] > r) return;
    if(in[node] <= l && r <= out[node]){
        change[idx] = A_max[node];
        changed[idx] = true;
        queried[idx] = true;
        push(l, r, idx);
        return;
    }

    if(queried[idx]) return;

    int m = (l + r) / 2;

    update(node, l, m, idx * 2);
    update(node, m + 1, r, idx * 2 + 1);
    
    sum[idx] = sum[idx * 2] + sum[idx * 2 + 1];
}

long long query(int node, int l, int r, int idx){
    push(l, r, idx);

    if(out[node] < l || in[node] > r) return 0LL;
    if(in[node] <= l && r <= out[node]){
        //std::cout << "query " << l << " - " << r << " = " << sum[idx] << '\n';
        return sum[idx];
    }
    
    int m = (l + r) / 2;

    return query(node, l, m, idx * 2) + query(node, m + 1, r, idx * 2 + 1);
}

int main(){
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::cin >> N >> Q;

    for(int i = 1; i <= N; ++i) std::cin >> A[i];

    for(int i = 0; i < N - 1; ++i){
        int u, v;
        std::cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    init_in_out(1, 1, A[1]);
    init_sum(1, order, 1);

    while(Q--){
        int q, i;
        std::cin >> q >> i;

        if(q == 1) update(i, 1, order, 1);
        else std::cout << query(i, 1, order, 1) << '\n';
    }

    return 0;
}