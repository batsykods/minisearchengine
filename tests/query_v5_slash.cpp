#include "QueryProcessor.h"
int main() {
    InvertedIndex index;
    index.addDocument(1, {"alpha", "beta"});
    index.addDocument(2, {"alpha"});
    index.addDocument(3, {"alphabeta"});
    return QueryProcessor{}.search(index, "alpha/beta") == std::vector<int>{1} ? 0 : 1;
}
