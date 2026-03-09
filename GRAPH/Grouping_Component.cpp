//3607. Power Grid Maintenance

#include<bits/stdc++.h>
using namespace std;

class Solution {
    public:
        void dfs(int node, unordered_map<int, vector<int>>& adj,  vector<bool>& visited, 
            vector<int>& node_id, int com_id, unordered_map<int,set<int>>& com_mp){
            
            visited[node] = true;
            node_id[node] = com_id;
            com_mp[com_id].insert(node);
    
            for(auto child: adj[node]){
                if(!visited[child])
                    dfs(child,adj,visited,node_id,com_id,com_mp);
            }
            return;
        }
        vector<int> processQueries(int c, vector<vector<int>>& connections, vector<vector<int>>& queries) {
            //Grouping of component 
            unordered_map<int, vector<int>> adj;
            for(auto edges: connections){
                adj[edges[0]].push_back(edges[1]);
                adj[edges[1]].push_back(edges[0]);
            }
    
            vector<bool> visited(c+1, false);
            vector<int> node_id(c+1);
            unordered_map<int,set<int>> com_mp;
    
            int com_id = 0;
            for(int node = 1; node<=c; node++){
                if(visited[node] == false){
                    dfs(node, adj, visited, node_id, com_id, com_mp);
                    com_id++;
                }
            }
    
            // process queries
            vector<int> ans;
            for(auto q: queries){
                int type = q[0];
                int node = q[1]; 
    
                if(type == 1){
                    int cid = node_id[node];
                    auto itr = com_mp[cid].find(node);
                    if(itr !=  com_mp[cid].end())
                        ans.push_back(node);
                    else
                        if(com_mp[cid].begin() != com_mp[cid].end())
                            ans.push_back(*com_mp[cid].begin());
                        else
                            ans.push_back(-1);
                }
                else if(type == 2){
                    int cid = node_id[node];
                    com_mp[cid].erase(node);
                }
            }
    
            return ans;
        }
    };