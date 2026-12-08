class Solution {
public:
    vector<int> x;
    vector<int> y;
    void initializeDirections(){
        x = {1,0,0,-1};
        y = {0,1,-1,0};
    }
    bool isValid(int x,int y,int row,int col){
        if(x<0 || y<0 || x>=row || y>=col) return false;
        return true;
    }
    bool dfs(vector<vector<char>>& board,int i,int j,string word,int w,set<pair<int,int>> &visited){
        if(w==word.size()-1) return true;
        visited.insert({i,j});
        for(int dir=0;dir<4;dir++){
            int xNew = i+x[dir];
            int yNew = j+y[dir];
            if(isValid(xNew,yNew,board.size(),board[0].size()) && visited.find({xNew,yNew})==visited.end() && board[xNew][yNew]==word[w+1]){
                bool result = dfs(board,xNew,yNew,word,w+1,visited);
                if(result) return true;
            }
        }
        // when returning clean the visited
        visited.erase({i,j});
        return false;
    }
    bool exist(vector<vector<char>>& board, string word) {
        set<pair<int,int>> visited;
        initializeDirections();
        for(int i=0;i<board.size();i++){
            for(int j=0;j<board[0].size();j++){
                if(board[i][j]==word[0]){
                    bool result = dfs(board,i,j,word,0,visited);
                    if(result) return result;
                }
            }
        }
        return false;;
    }
};
