class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        vector<set<int>> enemy(n);
        for (auto it : restrictions) {
            enemy[it[0]].insert(it[1]);
            enemy[it[1]].insert(it[0]);
        }
        vector<int> parent(n), rank(n, 1);
        iota(begin(parent), end(parent), 0);
        function<int(int)> find = [&](int node) {
            if (parent[node] == node)
                return node;
            return parent[node] = find(parent[node]);
        };
        auto unite = [&](int u, int v) {
            int pu = find(u), pv = find(v);
            if (pu == pv)
                return 1;
            for (auto x : enemy[pu]) {
                if (find(x) == pv)
                    return 0;
            }
            for (auto x : enemy[pv]) {
                if (find(x) == pu)
                    return 0;
            }
            if (rank[pu] > rank[pv]) {
                rank[pu] += rank[pv];
                parent[pv] = pu;
                for (auto x : enemy[pv])
                    enemy[pu].insert(x);
            } else {
                rank[pv] += rank[pu];
                parent[pu] = pv;
                for (auto x : enemy[pu])
                    enemy[pv].insert(x);
            }
            return 1;
        };
        vector<bool> ans;
        for (auto req : requests) {
            ans.push_back(unite(req[0], req[1]));
        }
        return ans;
    }
};