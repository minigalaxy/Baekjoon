
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const ll INF = -(1LL << 60);

struct SegTree {
    int n;
    vector<ll> tree, lazy;
    vector<bool> hasLazy;

    SegTree(int n) : n(n) {
        tree.resize(4 * n);
        lazy.resize(4 * n);
        hasLazy.resize(4 * n, false);
    }

    void build(int node, int l, int r, const vector<ll>& a) {
        if (l == r) {
            tree[node] = a[l];
            return;
        }

        int mid = (l + r) / 2;

        build(node * 2, l, mid, a);
        build(node * 2 + 1, mid + 1, r, a);

        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    void apply(int node, int l, int r, ll val) {
        tree[node] = val * (r - l + 1);
        lazy[node] = val;
        hasLazy[node] = true;
    }

    void push(int node, int l, int r) {
        if (!hasLazy[node] || l == r) return;

        int mid = (l + r) / 2;

        apply(node * 2, l, mid, lazy[node]);
        apply(node * 2 + 1, mid + 1, r, lazy[node]);

        hasLazy[node] = false;
    }

    void update(int node, int l, int r,
                int ql, int qr, ll val) {
        if (qr < l || r < ql) return;

        if (ql <= l && r <= qr) {
            apply(node, l, r, val);
            return;
        }

        push(node, l, r);

        int mid = (l + r) / 2;

        update(node * 2, l, mid, ql, qr, val);
        update(node * 2 + 1, mid + 1, r, ql, qr, val);

        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    ll query(int node, int l, int r,
             int ql, int qr) {
        if (qr < l || r < ql) return 0;

        if (ql <= l && r <= qr) {
            return tree[node];
        }

        push(node, l, r);

        int mid = (l + r) / 2;

        return query(node * 2, l, mid, ql, qr)
             + query(node * 2 + 1, mid + 1, r, ql, qr);
    }

    void update(int l, int r, ll val) {
        update(1, 0, n - 1, l, r, val);
    }

    ll query(int l, int r) {
        return query(1, 0, n - 1, l, r);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, Q;
    cin >> N >> Q;

    vector<ll> A(N + 1);

    for (int i = 1; i <= N; i++) {
        cin >> A[i];
    }

    vector<vector<int>> adj(N + 1);

    for (int i = 0; i < N - 1; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    vector<int> tin(N + 1), tout(N + 1);
    vector<ll> mx(N + 1);

    // Iterative DFS
    vector<int> parent(N + 1, 0);
    vector<int> depth(N + 1, 0);

    vector<pair<int, int>> st;
    st.push_back({1, 0});

    int timer = 0;

    while (!st.empty()) {
        auto [v, state] = st.back();
        st.pop_back();

        if (state == 0) {
            tin[v] = timer++;

            mx[v] = (parent[v] == 0)
                  ? INF
                  : max(mx[parent[v]], A[parent[v]]);

            st.push_back({v, 1});

            for (int i = (int)adj[v].size() - 1; i >= 0; i--) {
                int to = adj[v][i];

                if (to == parent[v]) continue;

                parent[to] = v;
                st.push_back({to, 0});
            }
        } else {
            tout[v] = timer - 1;
        }
    }

    vector<ll> flat(N);

    for (int v = 1; v <= N; v++) {
        flat[tin[v]] = A[v];
    }

    SegTree seg(N);
    seg.build(1, 0, N - 1, flat);

    while (Q--) {
        int type, i;
        cin >> type >> i;

        if (type == 1) {
            seg.update(tin[i], tout[i], mx[i]);
        } else {
            cout << seg.query(tin[i], tout[i]) << '\n';
        }
    }

    return 0;
}
