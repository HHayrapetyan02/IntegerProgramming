#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <memory>

class MonotonFunction {
    int n_ = 0;
    int k_ = 0;
    std::vector<std::vector<bool>> vectors_;
    std::vector<bool> values_;
    std::vector<std::vector<int>> graph_left_;
    std::vector<int> left_nodes_;
    std::vector<int> right_nodes_;
    std::vector<int> left_match_;
    std::vector<int> right_match_;
    std::vector<bool> visited_;
    std::vector<bool> in_cover_;

    bool isLessOrEqual(int, int);
    void BuildGraph();
    bool DFS(int);
    void KuhnMatching();
    void BuildVertexCover();

public:
    void ReadInput();
    std::vector<int> getResult();
};

void MonotonFunction::ReadInput() {
    std::cin >> n_ >> k_;
    vectors_.resize(n_, std::vector<bool>(k_));
    values_.resize(n_);
    
    for (int i = 0; i < n_; ++i) {
        for (int j = 0; j < k_; ++j) {
            int val = 0;
            std::cin >> val;
            vectors_[i][j] = (val == 1);
        }
        int value = 0;
        std::cin >> value;
        values_[i] = (value == 1);
    }
}

bool MonotonFunction::isLessOrEqual(int i, int j) {
    for (int l = 0; l < k_; ++l) {
        if (vectors_[i][l] && !vectors_[j][l]) {
            return false;
        }
    }
    return true;
}

void MonotonFunction::BuildGraph() {
    for (int i = 0; i < n_; ++i) {
        if (values_[i]) {
            left_nodes_.push_back(i);
        } else {
            right_nodes_.push_back(i);
        }
    }
    
    graph_left_.resize(left_nodes_.size());
    
    for (int i = 0; i < left_nodes_.size(); ++i) {
        int u = left_nodes_[i];
        for (int j = 0; j < right_nodes_.size(); ++j) {
            int v = right_nodes_[j];
            if (isLessOrEqual(u, v)) {
                graph_left_[i].push_back(j);
            }
        }
    }
}

bool MonotonFunction::DFS(int u) {
    for (int v : graph_left_[u]) {
        if (visited_[v]) continue;
        visited_[v] = true;
        if (right_match_[v] == -1 || DFS(right_match_[v])) {
            right_match_[v] = u;
            left_match_[u] = v;
            return true;
        }
    }
    return false;
}

void MonotonFunction::KuhnMatching() {
    left_match_.assign(left_nodes_.size(), -1);
    right_match_.assign(right_nodes_.size(), -1);
    
    for (int u = 0; u < left_nodes_.size(); ++u) {
        visited_.assign(right_nodes_.size(), false);
        DFS(u);
    }
}

void MonotonFunction::BuildVertexCover() {
    int left_size = left_nodes_.size();
    int right_size = right_nodes_.size();
    int total_nodes = left_size + right_size;
    std::vector<std::vector<int>> dir_graph(total_nodes);
    
    for (int u = 0; u < left_size; ++u) {
        for (int v : graph_left_[u]) {
            if (left_match_[u] == v) {
                dir_graph[left_size + v].push_back(u);
            } else {
                dir_graph[u].push_back(left_size + v);
            }
        }
    }
    
    std::vector<bool> reachable(total_nodes, false);
    std::queue<int> q;
    
    for (int u = 0; u < left_size; ++u) {
        if (left_match_[u] == -1) {
            reachable[u] = true;
            q.push(u);
        }
    }
    
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : dir_graph[u]) {
            if (!reachable[v]) {
                reachable[v] = true;
                q.push(v);
            }
        }
    }
    
    in_cover_.assign(n_, false);
    for (int u = 0; u < left_size; ++u) {
        if (!reachable[u]) {
            in_cover_[left_nodes_[u]] = true;
        }
    }
    for (int v = 0; v < right_size; ++v) {
        if (reachable[left_size + v]) {
            in_cover_[right_nodes_[v]] = true;
        }
    }
}

std::vector<int> MonotonFunction::getResult() {
    BuildGraph();
    KuhnMatching();
    BuildVertexCover();
    
    std::vector<int> result;
    for (int i = 0; i < n_; ++i) {
        if (in_cover_[i]) {
            result.push_back(i + 1);
        }
    }
    
    return result;
}

int main() {
    MonotonFunction corrector;
    corrector.ReadInput();
    
    std::vector<int> result = corrector.getResult();
    
    std::cout << result.size() << "\n";
    for (int index : result) {
        std::cout << index << " ";
    }
    std::cout << "\n";

    return 0;
}
