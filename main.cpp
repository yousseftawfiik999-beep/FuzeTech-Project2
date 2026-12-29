class AIPlayer : public Player {
private:
    Difficulty difficulty;

    int minimax(const Board& board, bool isMaximizing) const {
        int score = evaluateBoard(board);
        if (score == 10 || score == -10 || board.isFull()) return score;

        char aiSym = getSymbol();
        char oppSym = (aiSym == 'O') ? 'X' : 'O';
        int n = board.getSize();

        if (isMaximizing) {
            int best = -1000;
            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (board.getCell(r, c) == ' ') {
                        Board copy = board;
                        copy.makeMove(r, c, aiSym);
                        int val = minimax(copy, false);
                        if (val > best) best = val;
                    }
                }
            }
            return best;
        } else {
            int best = 1000;
            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (board.getCell(r, c) == ' ') {
                        Board copy = board;
                        copy.makeMove(r, c, oppSym);
                        int val = minimax(copy, true);
                        if (val < best) best = val;
                    }
                }
            }
            return best;
        }
    }

public:
    AIPlayer(const string& name, char symbol, Difficulty difficulty)
        : Player(name, symbol), difficulty(difficulty) {}

    Difficulty getDifficulty() const { return difficulty; }
    void setDifficulty(Difficulty newDifficulty) { difficulty = newDifficulty; }

    void getMove(int& row, int& col) override {
        row = -1;
        col = -1;
    }

    void getRandomMove(const Board& board, int& row, int& col) const {
        vector<pair<int, int>> emptyCells;
        int n = board.getSize();
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (board.getCell(r, c) == ' ') emptyCells.push_back({r, c});
            }
        }
        if (emptyCells.empty()) {
            row = col = -1;
            return;
        }
        int idx = rand() % static_cast<int>(emptyCells.size());
        row = emptyCells[idx].first;
        col = emptyCells[idx].second;
    }

    int evaluateBoard(const Board& board) const {
        char aiSym = getSymbol();
        char oppSym = (aiSym == 'O') ? 'X' : 'O';
        if (board.checkWin(aiSym)) return 10;
        if (board.checkWin(oppSym)) return -10;
        return 0;
    }

    void getBestMove(Board& board, int& row, int& col) const {
        int bestScore = -1000;
        row = col = -1;
        char aiSym = getSymbol();
        int n = board.getSize();

        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (board.getCell(r, c) == ' ') {
                    Board copy = board;
                    copy.makeMove(r, c, aiSym);
                    int score = minimax(copy, false);
                    if (score > bestScore) {
                        bestScore = score;
                        row = r;
                        col = c;
                    }
                }
            }
        }
    }
};
