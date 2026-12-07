class Solution {
public:
    vector<vector<int>> result;
    void createSubsets(vector<int>& nums,int index,vector<int> subset){
        if(index==nums.size()){
            result.push_back(subset);
            return;
        }

        createSubsets(nums,index+1,subset);
        subset.push_back(nums[index]);
        createSubsets(nums,index+1,subset);

        return;
    }
    vector<vector<int>> subsets(vector<int>& nums) {
        // [1,2,3]
        // {} {2} {2,3} {3}
        // {1} {1,2} {1,2,3} {1,3}
        createSubsets(nums,0,{});

        return result;

    }
};
