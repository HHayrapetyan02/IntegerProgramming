#include <iostream>
#include <vector>
#include <deque>
#include <algorithm>
#include <utility>

using Value = long long;
using Weight = long long;
using Count = long long;
using Index = long long;

using Candidate = std::pair<Value, Index>;
constexpr Value kInf = -1e18;

class ItemGroup {
 public:
    Weight weight = 0;
    Value cost = 0;
    Count count = 0;

    ItemGroup() = default;
    ItemGroup(Weight w, Value c, Count k) : weight(w), cost(c), count(k) {}
};

class BoundedKnapsackSolver {
    Weight capacity_ = 0;
    std::vector<ItemGroup> items_;
    std::vector<Value> dp_;

 public:
    explicit BoundedKnapsackSolver(Weight s);
    void addItemGroup(Weight weight, Value cost, Count count);
    void solveQueue();
    Value getMaxValue() const;

 private:
    void processResidue(Weight residue, Weight weight, Value value,
                        Count max_count, const std::vector<Value>& temp);
};

BoundedKnapsackSolver::BoundedKnapsackSolver(Weight s) : capacity_(s) {
    dp_.resize(s + 1, kInf);
    dp_[0] = 0;
}

void BoundedKnapsackSolver::addItemGroup(Weight weight, Value cost, Count count) {
    if (weight <= capacity_) {
        items_.emplace_back(weight, cost, count);
    }
}

void BoundedKnapsackSolver::solveQueue() {
    std::vector<Value> temp(capacity_ + 1);

    for (const auto& group : items_) {
        Weight weight = group.weight;
        Value cost = group.cost;
        Count count = group.count;
 
        temp = dp_;

        for (Weight residue = 0; residue < std::min(weight, capacity_ + 1); ++residue) {
            processResidue(residue, weight, cost, count, temp);
        }
    }
}

void BoundedKnapsackSolver::processResidue(Weight residue, Weight weight, Value value,
                        Count max_count, const std::vector<Value>& temp) {
    std::deque<Candidate> queue;

    Index max_index = (capacity_ - residue) / weight;
    max_count = std::min(max_count, max_index);

    for (Index item_count = 0; item_count <= max_index; ++item_count) {
        Weight current_weight = residue + item_count * weight;

        Value candidate_value = temp[current_weight];
        if (candidate_value != kInf) {
            candidate_value -= item_count * value;
        }
        
        while (!queue.empty() && queue.back().first <= candidate_value) {
            queue.pop_back();
        }
        queue.emplace_back(candidate_value, item_count);

        while (!queue.empty() && queue.front().second < item_count - max_count) {
            queue.pop_front();
        }

        if (!queue.empty()) {
            Value best_value = queue.front().first + item_count * value;
            if (best_value > dp_[current_weight]) {
                dp_[current_weight] = best_value;
            }
        }
    }
}

Value BoundedKnapsackSolver::getMaxValue() const {
    Value max_val = 0;
    for (Value val : dp_) {
        if (val > max_val) {
            max_val = val;
        }
    }
    return max_val;
}


int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Count n = 0;
    Weight s = 0;
    std::cin >> n >> s;

    if (s < 0) {
        std::cout << 0 << "\n";
        return 0;
    }

    BoundedKnapsackSolver solver(s);
    for (Count i = 0; i < n; ++i) {
        Weight w = 0;
        Value c = 0;
        Count k = 0;
        std::cin >> w >> c >> k;
        solver.addItemGroup(w, c, k);
    }

    solver.solveQueue();
    std::cout << solver.getMaxValue() << "\n";

    return 0;
}
