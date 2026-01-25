#include <iostream>
#include <vector>
#include <cmath>
#include <climits>
#include <unordered_map>
using namespace std;

const int MAXN = 1e5;
vector<vector<int>> tree;
vector<int> depth;
vector<int> parent;
vector<vector<int>> lift;
int LOG = 0;

void dfs(int node, int par) {
    parent[node] = par;
    for (int child : tree[node]) {
        if (child != par) {
            depth[child] = depth[node] + 1;
            dfs(child, node);
        }
    }
}

void preprocess_lca(int n) {
    LOG = ceil(log2(n)) + 1;
    lift.assign(n, vector<int>(LOG, -1));

    // Base case
    for (int i = 0; i < n; ++i)
        lift[i][0] = parent[i];

    // Fill lift table
    for (int j = 1; j < LOG; ++j) {
        for (int i = 0; i < n; ++i) {
            if (lift[i][j - 1] != -1)
                lift[i][j] = lift[lift[i][j - 1]][j - 1];
        }
    }
}

int lca(int a, int b) {
    if (depth[a] < depth[b])
        swap(a, b);

    for (int i = LOG - 1; i >= 0; --i) {
        if (lift[a][i] != -1 && depth[a] - (1 << i) >= depth[b])
            a = lift[a][i];
    }

    if (a == b)
        return a;

    for (int i = LOG - 1; i >= 0; --i) {
        if (lift[a][i] != -1 && lift[a][i] != lift[b][i]) {
            a = lift[a][i];
            b = lift[b][i];
        }
    }

    return parent[a];
}

// ✅ Function to find the k-th ancestor of a node
int kth_ancestor(int node, int k) {
    for (int i = 0; i < LOG && node != -1; ++i) {
        if (k & (1 << i))
            node = lift[node][i];
    }
    return node;
}

int main() {
    int n;
    cout << "Enter number of nodes: ";
    cin >> n;

    tree.assign(n, vector<int>());
    parent.assign(n, -1);
    depth.assign(n, 0);

    cout << "Enter edges (enter -1 -1 to stop):\n";
    while (true) {
        int a, b;
        cin >> a >> b;
        if (a == -1 || b == -1)
            break;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }

    dfs(0, -1);  // Assuming node 0 is the root
    preprocess_lca(n);

    // LCA Queries
    int q;
    cout << "Enter number of LCA queries: ";
    cin >> q;
    while (q--) {
        int u, v;
        cout << "Enter nodes to find LCA of: ";
        cin >> u >> v;
        cout << "LCA of " << u << " and " << v << " is: " << lca(u, v) << endl;
    }

    // K-th Ancestor Queries
    int kq;
    cout << "Enter number of k-th ancestor queries: ";
    cin >> kq;
    while (kq--) {
        int node, k;
        cout << "Enter node and k to find k-th ancestor: ";
        cin >> node >> k;
        int ancestor = kth_ancestor(node, k);
        if (ancestor == -1)
            cout << "No such ancestor exists.\n";
        else
            cout << k << "-th ancestor of " << node << " is: " << ancestor << endl;
    }

    return 0;
}
// just a dummy file...