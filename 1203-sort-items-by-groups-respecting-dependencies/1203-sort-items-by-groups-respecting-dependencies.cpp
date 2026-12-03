
class Solution {
public:

    vector<int> topoSort(vector<vector<int>>& adj,
                         vector<int>& indegree) {

        queue<int> q;
        vector<int> ans;

        for(int i = 0; i < indegree.size(); i++) {
            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        while(!q.empty()) {

            int node = q.front();
            q.pop();

            ans.push_back(node);

            for(int neigh : adj[node]) {

                indegree[neigh]--;

                if(indegree[neigh] == 0) {
                    q.push(neigh);
                }
            }
        }

        if(ans.size() != adj.size()) {
            return {};
        }

        return ans;
    }

    vector<int> sortItems(int n, int m,
                          vector<int>& group,
                          vector<vector<int>>& beforeItems) {

        // Step 1: Assign unique groups
        for(int i = 0; i < n; i++) {
            if(group[i] == -1) {
                group[i] = m++;
            }
        }

        // Step 2: Create graphs
        vector<vector<int>> itemGraph(n);
        vector<vector<int>> groupGraph(m);

        vector<int> itemIndegree(n, 0);
        vector<int> groupIndegree(m, 0);

        // Step 3: Build graphs
        for(int i = 0; i < n; i++) {

            for(int prev : beforeItems[i]) {

                itemGraph[prev].push_back(i);
                itemIndegree[i]++;

                if(group[i] != group[prev]) {

                    groupGraph[group[prev]].push_back(group[i]);
                    groupIndegree[group[i]]++;
                }
            }
        }

        // Step 4: Topological sorting
        vector<int> groupOrder =
            topoSort(groupGraph, groupIndegree);

        vector<int> itemOrder =
            topoSort(itemGraph, itemIndegree);

        // Step 5: Check cycles
        if(groupOrder.size() != m ||
           itemOrder.size() != n) {
            return {};
        }

        // Step 6: Store items group-wise
        vector<vector<int>> orderedGroups(m);

        for(int item : itemOrder) {
            orderedGroups[group[item]].push_back(item);
        }

        // Step 7: Construct answer
        vector<int> ans;

        for(int g : groupOrder) {

            for(int item : orderedGroups[g]) {
                ans.push_back(item);
            }
        }

        return ans;
    }
};
