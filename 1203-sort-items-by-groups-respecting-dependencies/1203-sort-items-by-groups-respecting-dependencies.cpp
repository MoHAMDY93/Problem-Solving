
class Solution {
private:
    vector<int> topoSort(vector<vector<int>>& adj, vector<int>& indegree) {
        queue<int> q;

        for (int i = 0; i < indegree.size(); i++) {
            if (indegree[i] == 0)
                q.push(i);
        }

        vector<int> order;

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            order.push_back(u);

            for (int v : adj[u]) {
                if (--indegree[v] == 0)
                    q.push(v);
            }
        }

        if (order.size() != adj.size())
            return {};

        return order;
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // 1. Give each ungrouped item its own group.
        int groupCount = m;

        for (int i = 0; i < n; i++) {
            if (group[i] == -1)
                group[i] = groupCount++;
        }

        // 2. Build the two graphs.
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(groupCount);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(groupCount, 0);

        for (int i = 0; i < n; i++) {
            for (int prev : beforeItems[i]) {

                if (group[prev] == group[i]) {
                    // Dependency within the same group.
                    itemGraph[prev].push_back(i);
                    itemIndegree[i]++;
                }
                else {
                    // Dependency between two different groups.
                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // 3. Topologically sort items.
        vector<int> sortedItems = topoSort(itemGraph, itemIndegree);

        if (sortedItems.empty())
            return {};

        // 4. Topologically sort groups.
        vector<int> sortedGroups = topoSort(groupGraph, groupIndegree);

        if (sortedGroups.empty())
            return {};

        // 5. Distribute sorted items into their groups.
        vector<vector<int>> itemsInGroup(groupCount);

        for (int item : sortedItems) {
            itemsInGroup[group[item]].push_back(item);
        }

        // 6. Construct the final answer.
        vector<int> ans;
        ans.reserve(n);

        for (int g : sortedGroups) {
            for (int item : itemsInGroup[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
