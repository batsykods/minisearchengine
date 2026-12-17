#include "AutocompleteIndex.h"
int main() {
    AutocompleteIndex index;
    const std::string deep(100000, 'x');
    index.insert(deep);
    index.insert(deep + "b");
    index.insert(deep + "a");
    index.insert("y");
    index.insert(deep);
    if (index.size() != 4) return 1;
    if (index.suggest("x", 2) != std::vector<std::string>{deep, deep + "a"}) return 2;
    if (index.suggest(deep, 3) != std::vector<std::string>{deep, deep + "a", deep + "b"}) return 3;
    if (index.suggest("", 4) != std::vector<std::string>{deep, deep + "a", deep + "b", "y"}) return 4;
    return 0;
}
