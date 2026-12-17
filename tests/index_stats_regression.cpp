#include "IndexStats.h"
#include <cmath>
#include <vector>

int main() {
    InvertedIndex index;
    auto valid = [&](std::size_t docs, std::size_t terms, std::size_t tokens) {
        const auto stats = collectIndexStats(index);
        return stats.documents == docs && stats.terms == terms &&
               index.totalTokenCount() == tokens &&
               std::abs(index.averageDocumentLength() -
                   (docs ? static_cast<double>(tokens) / docs : 0.0)) < 1e-12;
    };
    if (!valid(0, 0, 0)) return 1;
    index.addDocument(7, {"alpha", "beta", "alpha", ""});
    if (!valid(1, 2, 3)) return 2;
    index.addDocument(3, {"beta", "gamma"});
    if (!valid(2, 3, 5)) return 3;
    index.addDocument(7, {"beta", "gamma", ""});
    index.addDocument(5, {});
    if (!valid(3, 3, 7)) return 4;
    if (index.documentLength(7) != 5 || index.documentLength(3) != 2 ||
        index.documentLength(5) != 0 || index.documentLength(999) != 0) return 5;
    if (index.search("beta") != std::vector<int>{3, 7} ||
        index.documentFrequency("beta") != 2 ||
        index.termFrequency("beta", 7) != 2 ||
        index.termFrequency("beta", 3) != 1 ||
        index.termFrequency("alpha", 7) != 2 ||
        index.documentFrequency("gamma") != 2 ||
        index.termFrequency("gamma", 7) != 1 ||
        index.termFrequency("gamma", 3) != 1 ||
        index.termFrequency("missing", 7) != 0 || index.contains("")) return 6;
    return 0;
}
