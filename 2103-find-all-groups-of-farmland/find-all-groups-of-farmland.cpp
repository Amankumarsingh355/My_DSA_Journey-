class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int n=land.size(), m=land[0].size();

        vector<vector<int>> ans;
        vector<pair<int, int>> prev(m), cur(m);

        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(!land[i][j])continue;
                if(i-1>=0 && land[i-1][j]){
                    cur[j]=prev[j];
                }else if(j-1>=0 && land[i][j-1]){
                    cur[j]=cur[j-1];
                }else{
                    cur[j]={i, j};
                }
                if((i+1>=n || land[i+1][j]==0) &&
                    (j+1>=m || land[i][j+1]==0)){
                    ans.push_back({cur[j].first, cur[j].second, i, j});
                }
            }
            prev=cur;
        }

        return ans;
    }
};