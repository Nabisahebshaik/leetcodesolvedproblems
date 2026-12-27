class Solution {
    int row[9] = {}, col[9] = {}, box[9] = {};
    vector<pair<int, int>> empty;

    bool solve(vector<vector<char>>& board, int k) {
        if (k == (int)empty.size()) return true;

        // pick the empty cell with the fewest possible digits
        int best = k, bestMask = 0, fewest = 10;
        for (int i = k; i < (int)empty.size(); i++) {
            auto [r, c] = empty[i];
            int mask = 511 & ~(row[r] | col[c] | box[r / 3 * 3 + c / 3]);
            int cnt = __builtin_popcount(mask);
            if (cnt < fewest) {
                fewest = cnt; best = i; bestMask = mask;
            }
        }
        if (fewest == 0) return false;   // dead end

        swap(empty[k], empty[best]);
        auto [r, c] = empty[k];
        int b = r / 3 * 3 + c / 3;

        for (int m = bestMask; m; m &= m - 1) {
            int bit = m & -m;            // lowest available digit
            row[r] ^= bit; col[c] ^= bit; box[b] ^= bit;
            board[r][c] = '1' + __builtin_ctz(bit);
            if (solve(board, k + 1)) return true;
            row[r] ^= bit; col[c] ^= bit; box[b] ^= bit;   // undo
        }
        board[r][c] = '.';
        return false;
    }

public:
    void solveSudoku(vector<vector<char>>& board) {
        for (int r = 0; r < 9; r++)
            for (int c = 0; c < 9; c++) {
                if (board[r][c] == '.') { empty.push_back({r, c}); continue; }
                int bit = 1 << (board[r][c] - '1');
                row[r] |= bit; col[c] |= bit; box[r / 3 * 3 + c / 3] |= bit;
            }
        solve(board, 0);
    }
};