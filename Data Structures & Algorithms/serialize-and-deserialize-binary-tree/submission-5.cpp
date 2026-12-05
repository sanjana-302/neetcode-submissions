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

class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string result;
        if(!root) return result;
        // n in result stands for nullptr 
        queue<TreeNode*> q;
        q.push(root);
        while(!q.empty()){
            TreeNode* front = q.front();
            q.pop();
            if(front){
                result += to_string(front->val) + ";"; // delimiter is semi-colon
            }else{
                result += "n;";
                continue; // do not need to check children
            }

            q.push(front->left);
            q.push(front->right);
        }
        // cout << result << endl;
        return result;
    }

    // Decodes your encoded data to tree.
    int findStartingPoint(string &data,int start){
        // start from start and find next semicolon
        for(int i=start;i<data.size();i++){
            if(data[i]==';') return i+1;
        }

        return data.size();
    }

    TreeNode* deserialize(string data) {
        if(data.empty()) return nullptr;
        int i = findStartingPoint(data,0);
        string rootVal = data.substr(0,i-1);
        TreeNode* root = new TreeNode(stoi(rootVal));
        TreeNode* result = root;

        queue<TreeNode*> q;
        q.push(root);

        while(!q.empty()){
            int run = 2;
            TreeNode* front = q.front();
            q.pop();
            while(run && front && i<data.size()){
                run--;
                int j = findStartingPoint(data,i); // gives me where next value starts
                string dataVal = data.substr(i,j-i-1); // 1;19;n i = 2, j = 5
                TreeNode* child = nullptr;

                if(dataVal!="n"){
                    child = new TreeNode(stoi(dataVal));
                    if(run%2){
                        front->left = child;
                        q.push(child);
                    }else{
                        front->right = child;
                        q.push(child);
                    }
                }

                i = j;
            }

        }

        return result;
    }
};
