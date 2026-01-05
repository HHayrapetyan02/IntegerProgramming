#include <iostream>
#include <vector>
#include <queue>
#include <memory>

class GameField {
    int rows_ = 0;
    int cols_ = 0;
    std::vector<std::string> grid_;

public:
    GameField(int r, int c) : rows_(r), cols_(c) {
        grid_.resize(rows_);
    }

    void readGrid() {
        for (int i = 0; i < rows_; i++) {
            std::cin >> grid_[i];
        }
    }

    bool isValid(int i, int j) const {
        return i >= 0 && i < rows_ && j >= 0 && j < cols_;
    }

    bool isFree(int i, int j) const {
        return isValid(i, j) && grid_[i][j] == '.';
    }

    void setCell(int i, int j, char c) {
        grid_[i][j] = c;
    }

    char getCell(int i, int j) const {
        return grid_[i][j];
    }

    int getRows() const { return rows_; }
    int getCols() const { return cols_; }

    void print() const {
        for (const std::string& row : grid_) {
            std::cout << row << std::endl;
        }
    }
};

class BipartiteGraph {
    const GameField& field_;
    std::vector<std::pair<int, int>> black_, white_;
    std::vector<std::vector<int>> blackId_, whiteId_;
    std::vector<std::vector<int>> graph_;

    static const int dx[4];
    static const int dy[4];

public:
    BipartiteGraph(const GameField& f);
    void buildBipartition();
    void buildGraph();
    
    const std::vector<std::vector<int>>& getGraph() const { return graph_; }
    int blackCount() const { return black_.size(); }
    int whiteCount() const { return white_.size(); }
    int getBlackId(int i, int j) const { return blackId_[i][j]; }
    int getWhiteId(int i, int j) const { return whiteId_[i][j]; }
};

BipartiteGraph::BipartiteGraph(const GameField& f) : field_(f) {
    int R = field_.getRows();
    int C = field_.getCols();
    blackId_.resize(R, std::vector<int>(C, -1));
    whiteId_.resize(R, std::vector<int>(C, -1));
    buildBipartition();
    buildGraph();
}

void BipartiteGraph::buildBipartition() {
    int R = field_.getRows();
    int C = field_.getCols();
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            if (!field_.isFree(i, j)) continue;

            if ((i + j) % 2 == 0) {
                blackId_[i][j] = black_.size();
                black_.push_back(std::make_pair(i, j));
            } else {
                whiteId_[i][j] = white_.size();
                white_.push_back(std::make_pair(i, j));
            }
        }
    }
}

void BipartiteGraph::buildGraph() {
    int R = field_.getRows();
    int C = field_.getCols();
    graph_.resize(black_.size());

    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            if (!field_.isFree(i, j) || (i + j) % 2 != 0) continue;

            int u = blackId_[i][j];
            for (int d = 0; d < 4; d++) {
                int ni = i + dx[d];
                int nj = j + dy[d];
                if (field_.isFree(ni, nj)) {
                    int v = whiteId_[ni][nj];
                    graph_[u].push_back(v);
                }
            }
        }
    }
}

const int BipartiteGraph::dx[4] = {0, 0, 1, -1};
const int BipartiteGraph::dy[4] = {1, -1, 0, 0};

class KuhnMatching {
    int whiteCount_ = 0;
    const std::vector<std::vector<int>>& graph_;
    std::vector<int> match_;
    std::vector<bool> used_;

    bool dfs(int);

public:
    KuhnMatching(const std::vector<std::vector<int>>&, int);
    std::vector<int> findMatching();
};

KuhnMatching::KuhnMatching(const std::vector<std::vector<int>>& g, int wc) 
    : graph_(g), whiteCount_(wc) {
    match_.resize(whiteCount_, -1);
    used_.resize(whiteCount_, false);
}

bool KuhnMatching::dfs(int u) {
    for (int v : graph_[u]) {
        if (used_[v]) continue;
        used_[v] = true;
        if (match_[v] == -1 || dfs(match_[v])) {
            match_[v] = u;
            return true;
        }
    }
    return false;
}

std::vector<int> KuhnMatching::findMatching() {
    for (int u = 0; u < graph_.size(); ++u) {
        std::fill(used_.begin(), used_.end(), false);
        dfs(u);
    }
    return match_;
}

class WinningStrategy {
    const BipartiteGraph& bipartite_;
    const std::vector<int>& matchR_;
    std::vector<bool> blackIsLosing_;
    std::vector<bool> whiteIsLosing_;

    void analyze();

public:
    WinningStrategy(const BipartiteGraph&, const std::vector<int>&);
    bool isWinningBlack(int);
    bool isWinningWhite(int);
};

WinningStrategy::WinningStrategy(const BipartiteGraph& bg, const std::vector<int>& match)
    : bipartite_(bg), matchR_(match) {
    analyze();
}

void WinningStrategy::analyze() {
    int blackCount = bipartite_.blackCount();
    int whiteCount = bipartite_.whiteCount();
    const auto& graph = bipartite_.getGraph();

    std::vector<int> matchL(blackCount, -1);
    for (int w = 0; w < whiteCount; ++w) {
        if (matchR_[w] != -1) {
            matchL[matchR_[w]] = w;
        }
    }

    std::vector<std::vector<int>> revGraph(whiteCount);
    for (int b = 0; b < blackCount; ++b) {
        for (int w : graph[b]) {
            revGraph[w].push_back(b);
        }
    }

    blackIsLosing_.assign(blackCount, false);
    std::queue<int> q;

    for (int b = 0; b < blackCount; ++b) {
        if (matchL[b] == -1) {
            blackIsLosing_[b] = true;
            q.push(b);
        }
    }

    while (!q.empty()) {
        int u = q.front(); q.pop();
        
        for (int v : graph[u]) {
            if (matchL[u] != v) {
                int nextBlack = matchR_[v];
                if (nextBlack != -1 && !blackIsLosing_[nextBlack]) {
                    blackIsLosing_[nextBlack] = true;
                    q.push(nextBlack);
                }
            }
        }
    }
    whiteIsLosing_.assign(whiteCount, false);
    
    std::queue<int> emptyQ;
    std::swap(q, emptyQ);

    for (int w = 0; w < whiteCount; ++w) {
        if (matchR_[w] == -1) {
            whiteIsLosing_[w] = true;
            q.push(w);
        }
    }

    while (!q.empty()) {
        int v = q.front(); q.pop();
        for (int u : revGraph[v]) {
            if (matchR_[v] != u) {
                int nextWhite = matchL[u];
                if (nextWhite != -1 && !whiteIsLosing_[nextWhite]) {
                    whiteIsLosing_[nextWhite] = true;
                    q.push(nextWhite);
                }
            }
        }
    }
}

bool WinningStrategy::isWinningBlack(int id) {
    return !blackIsLosing_[id];
}

bool WinningStrategy::isWinningWhite(int id) {
    return !whiteIsLosing_[id];
}


int main() {
    int R = 0;
    int C = 0;
    std::cin >> R >> C;

    GameField field(R, C);
    field.readGrid();

    BipartiteGraph bipartite(field);
    KuhnMatching matcher(bipartite.getGraph(), bipartite.whiteCount());
    const auto& matching = matcher.findMatching();

    WinningStrategy strategy(bipartite, matching);

    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            if (!field.isFree(i, j)) continue;

            if ((i + j) % 2 == 0) {
                int id = bipartite.getBlackId(i, j);
                field.setCell(i, j, strategy.isWinningBlack(id) ? 'W' : 'L');
            } else {
                int id = bipartite.getWhiteId(i, j);
                field.setCell(i, j, strategy.isWinningWhite(id) ? 'W' : 'L');
            }
        }
    }

    field.print();

    return 0;
}
