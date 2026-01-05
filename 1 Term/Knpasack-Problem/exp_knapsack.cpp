#include <iostream>
#include <vector>
#include <algorithm>
#include <utility>

using Value = long long;
using Weight = long long;


struct Item {
    Weight weight = 0;
    Value value = 0;
};


struct Subset {
    Weight weight = 0;
    Value value = 0;
    int mask = 0;
};


class SubsetGenerator {
 public:
    static std::vector<Subset> generate(const std::vector<Item>& items, int start, int count) {
        std::vector<Subset> subsets;
        subsets.reserve(1 << count);
        
        for (int mask = 0; mask < (1 << count); ++mask) {
            Subset current;
            current.mask = mask;
            for (int bit = 0; bit < count; ++bit) {
                if (mask & (1 << bit)) {
                    current.weight += items[start + bit].weight;
                    current.value += items[start + bit].value;
                }
            }
            subsets.push_back(current);
        }
        return subsets;
    }
    
    static std::vector<Subset> filter(std::vector<Subset>& subsets) {
        if (subsets.empty()) {
            return {};
        }
        
        std::sort(subsets.begin(), subsets.end(), 
            [](const Subset& a, const Subset& b) {
                return a.weight != b.weight ? a.weight < b.weight : a.value > b.value;
            });
        
        std::vector<Subset> filtered;
        Value max_value = -1;
        
        for (const auto& subset : subsets) {
            if (subset.value > max_value) {
                max_value = subset.value;
                filtered.push_back(subset);
            }
        }
        return filtered;
    }
};


class KnapsackSolver {
 private:
    int item_count = 0;
    Weight lower_bound = 0;
    Weight upper_bound = 0;
    std::vector<Item> items;
    
    std::vector<Subset> left_subsets;
    std::vector<Subset> right_filtered;
    
    struct Solution {
        bool found = false;
        Value value = -1;
        int left_mask = 0;
        int right_mask = 0;
    };
    
 public:
    KnapsackSolver(int item_count, Weight lower_bound, Weight upper_bound, 
                   const std::vector<Item>& items) 
        : item_count(item_count), lower_bound(lower_bound), 
          upper_bound(upper_bound), items(items) {}
    
    void precompute() {
        int left_count = item_count / 2;
        int right_count = item_count - left_count;
        
        left_subsets = SubsetGenerator::generate(items, 0, left_count);
        auto right_subsets = SubsetGenerator::generate(items, left_count, right_count);
        right_filtered = SubsetGenerator::filter(right_subsets);
    }
    
    Solution findBest() {
        Solution best;
        
        for (const auto& left : left_subsets) {
            if (left.weight > upper_bound) {
                continue;
            }
            
            Weight min_needed = lower_bound > left.weight ? lower_bound - left.weight : 0;
            Weight max_allowed = upper_bound - left.weight;
            
            auto it = std::upper_bound(right_filtered.begin(), right_filtered.end(),
                max_allowed, [](Weight w, const Subset& s) { return w < s.weight; });
            
            if (it == right_filtered.begin()) {
                continue;
            }
            
            const Subset& right = *std::prev(it);
            Weight total_weight = left.weight + right.weight;
            
            if (total_weight >= lower_bound && total_weight <= upper_bound) {
                Value total_value = left.value + right.value;
                if (total_value > best.value) {
                    best.value = total_value;
                    best.left_mask = left.mask;
                    best.right_mask = right.mask;
                    best.found = true;
                }
            }
        }
        return best;
    }
    
    std::vector<int> buildIndices(const Solution& solution) {
        std::vector<int> indices;
        int left_count = item_count / 2;
        int right_count = item_count - left_count;
        
        for (int i = 0; i < left_count; ++i) {
            if (solution.left_mask & (1 << i)) {
                indices.push_back(i + 1);
            }
        }
        for (int i = 0; i < right_count; ++i) {
            if (solution.right_mask & (1 << i)) {
                indices.push_back(left_count + i + 1);
            }
        }
        return indices;
    }
};


int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int item_count = 0;
    Weight lower_bound = 0;
    Weight upper_bound = 0;
    if (!(std::cin >> item_count >> lower_bound >> upper_bound)) {
        return 0;
    }
    
    std::vector<Item> items(item_count);
    for (int i = 0; i < item_count; ++i) {
        std::cin >> items[i].weight >> items[i].value;
    }
    
    KnapsackSolver solver(item_count, lower_bound, upper_bound, items);
    solver.precompute();
    auto solution = solver.findBest();
    
    if (!solution.found) {
        std::cout << "0\n";
    } else {
        auto indices = solver.buildIndices(solution);
        std::cout << indices.size() << "\n";
        for (size_t i = 0; i < indices.size(); ++i) {
            std::cout << indices[i] << (i == indices.size() - 1 ? "" : " ");
        }
        std::cout << "\n";
    }
    
    return 0;
}
