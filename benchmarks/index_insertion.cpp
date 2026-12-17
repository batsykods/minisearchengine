#include "InvertedIndex.h"
#include <algorithm>
#include <chrono>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    using Clock = std::chrono::steady_clock;
    std::cout << "documents,order,trial,elapsed_ms\n";
    for (int count : {1000, 5000, 10000}) {
        std::vector<int> ids(count);
        std::iota(ids.begin(), ids.end(), 1);
        for (int reverse = 0; reverse < 2; ++reverse) {
            if (reverse) std::reverse(ids.begin(), ids.end());
            for (int trial = 1; trial <= 3; ++trial) {
                InvertedIndex index;
                const auto start = Clock::now();
                for (int id : ids) index.addDocument(id, {"common", "common", "second"});
                const auto elapsed = std::chrono::duration<double, std::milli>(Clock::now() - start).count();
                const auto& postings = index.search("common");
                if (index.documentCount() != static_cast<std::size_t>(count) ||
                    index.termCount() != 2 || index.totalTokenCount() != static_cast<std::size_t>(count) * 3 ||
                    postings.size() != static_cast<std::size_t>(count) ||
                    index.documentFrequency("common") != postings.size()) return 1;
                for (int i = 0; i < count; ++i)
                    if (postings[i] != i+1 || index.termFrequency("common", i+1) != 2 ||
                        index.documentLength(i+1) != 3) return 2;
                std::cout << count << ',' << (reverse ? "descending" : "ascending") << ',' << trial << ',' << elapsed << '\n';
            }
        }
    }
}
