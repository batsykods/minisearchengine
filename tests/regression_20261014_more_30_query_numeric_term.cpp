#include "QueryProcessor.h"
int main() {
    InvertedIndex index;
    index.addDocument(8, {"c", "17"});
    index.addDocument(9, {"c17"});
    index.addDocument(10, {"17"});
    return QueryProcessor{}.search(index, "C++17") == std::vector<int>{8} ? 0 : 1;
}
