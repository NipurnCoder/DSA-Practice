#include<iostream>
#include<vector>
#include<unordered_map>
#include<queue>
using namespace std;        //LeetCode : 1345 Hard

//Revision Day 129 [21/11/2026]

/*
    LeetCode 1345 : Jump Game IV (Hard)
    Approach: BFS + Unordered Map

    Topic: Jump Game IV

    Key Concepts:
    1. Use unordered_map<int, vector<int>> to store all indices
       having the same array value.

    2. BFS explores all possible jumps level by level.
       Each BFS level represents one jump.

    3. Three possible movements:
       a. Move to index i-1 (Left).
       b. Move to index i+1 (Right).
       c. Jump to any index having the same value.

    4. Use vector<bool> vis(n, false) to avoid revisiting
       already visited indices.

    5. Mark visited when pushing into the queue:
       vis[next] = true;

    6. Most Important Optimization:
       m[arr[idx]].clear();

       Clear the processed value's index list so that
       the same-value group is not traversed repeatedly.

    7. Increment jumps after processing one complete
       BFS level.

    Important Notes:
    - If n == 1, return 0.
    - BFS guarantees the minimum number of jumps.
    - Always mark the starting index as visited:
      vis[0] = true;

    Time Complexity: O(N) Average
    Space Complexity: O(N)

    Key Takeaway:
    BFS + Hash Map + Clearing Processed Groups
    gives an optimal O(N) average-time solution.
*/

class Solution{     
public:
    int minJumps(vector<int>& arr){ //use BFS, unordered map 

        int n = arr.size();

        //contain 1 element only
        if(n == 1) return 0;

        unordered_map<int, vector<int>> m;  //map

        //Store same value in arr 
        for(int i=0; i<n ;i++){
            m[arr[i]].push_back(i);
        }

        queue<int> q;
        vector<bool> vis(n, false);

        int jumps = 0;

        q.push(0);
        vis[0] = true;

        while(!q.empty()){
            int sz = q.size();

            while(sz--){

                int idx = q.front();
                q.pop();

                //Reached at end
                if(idx == n-1){
                    return jumps;
                }

                //Visite same element
                for(int next : m[arr[idx]]){
                    if(!vis[next]){
                        vis[next] = true;
                        q.push(next);
                    }
                }

                //Most imp to clear map for repeating on same val
                m[arr[idx]].clear();

                //Right
                if(idx+1 < n && !vis[idx+1]){
                    vis[idx+1] = true;
                    q.push(idx+1);
                }

                //Left
                if(idx-1 >= 0 && !vis[idx-1]){
                    vis[idx-1] = true;
                    q.push(idx-1);
                }
            }
            jumps++;
        }
        return -1;
    }
};

int main(){

    Solution s;

    vector<int> arr = {100, -23, -23, 404, 100, 23, 23, 23, 3, 404}; //0-->4-->3-->9 index

    cout<<s.minJumps(arr)<<endl;

    return 0;
}