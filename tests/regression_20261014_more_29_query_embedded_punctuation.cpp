#include "QueryProcessor.h"
int main() {
    InvertedIndex index;
    index.addDocument(8, {"alpha", "beta"});
    index.addDocument(9, {"alphabeta"});
    index.addDocument(10, {"beta"});
    return QueryProcessor{}.search(index, "alpha-beta") == std::vector<int>{8} ? 0 : 1;
}
