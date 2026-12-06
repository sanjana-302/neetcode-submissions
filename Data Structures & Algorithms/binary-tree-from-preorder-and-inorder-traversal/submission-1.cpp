/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
    // https://www.youtube.com/watch?v=aZNaLrVebKQ
public:
    unordered_map<int,int> lookup;
    TreeNode* buildTreeHelper(vector<int>& preorder,int currPre,vector<int>& inorder,int left,int right){
        // preorder=[1,2,3,4] 
        // inorder=[2,1,3,4]
        // 2:0, 1:1, 3:2, 4:3
        // currPre -> 0,1
        // left ->    0,0 
        // right ->   4,0
        // currIn ->  1,

        if(currPre==preorder.size() || left>right) return nullptr;
        TreeNode* root = new TreeNode(preorder[currPre]);
        int currIn = lookup[preorder[currPre]];
        // root leftRoot _ _ _ _ _ rightRoot _ _ _ _
        // _ _ _ _ leftRoot root rightRoot _ _ _ _
        // currIn - left -> number of elements in left substree 
        int countOfLeftTreeElements = currIn-left+1;
        if(currPre+1>=preorder.size()) return root;
        root->left = buildTreeHelper(preorder,currPre+1,inorder,left,currIn-1);
        root->right = buildTreeHelper(preorder,currPre+countOfLeftTreeElements,inorder,currIn+1,right);
        return root;
    }
    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
        // preorder -> root, left, right 
        // inorder -> left, root, right

        // preorder -> [1,2,3,4]
        // inorder -> [2,1,3,4]

        // for sure -> 1 is root 
        // in a hashmap store reverse mapping for inorder index 
        for(int i=0;i<inorder.size();i++){
            lookup[inorder[i]] = i;
        }

        return buildTreeHelper(preorder,0,inorder,0,inorder.size()-1);
    }
};
