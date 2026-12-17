#ifndef AUTOCOMPLETE_INDEX_H
#define AUTOCOMPLETE_INDEX_H

#include <cstddef>
#include <map>
#include <memory>
#include <string>
#include <vector>

class AutocompleteIndex {
private:
    struct Node {
        bool terminal = false;
        std::map<char, Node*> children;
    };

    std::vector<std::unique_ptr<Node>> nodes;
    Node root;
    std::size_t wordCount = 0;
    static void collect(const Node& node, std::string& current, std::vector<std::string>& output, std::size_t limit);

public:
    AutocompleteIndex() = default;
    AutocompleteIndex(const AutocompleteIndex&) = delete;
    AutocompleteIndex& operator=(const AutocompleteIndex&) = delete;
    AutocompleteIndex(AutocompleteIndex&&) = default;
    AutocompleteIndex& operator=(AutocompleteIndex&&) = default;
    void insert(const std::string& word);
    std::vector<std::string> suggest(const std::string& prefix, std::size_t limit = 10) const;
    std::size_t size() const;
    bool empty() const;
};

#endif
