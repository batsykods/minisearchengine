#include "AutocompleteIndex.h"

void AutocompleteIndex::insert(const std::string& word) {
    if (word.empty()) return;
    Node* node = &root;
    for (char character : word) {
        auto found = node->children.find(character);
        if (found == node->children.end()) {
            nodes.push_back(std::make_unique<Node>());
            try {
                found = node->children.emplace(character, nodes.back().get()).first;
            } catch (...) {
                nodes.pop_back();
                throw;
            }
        }
        node = found->second;
    }
    if (!node->terminal) {
        node->terminal = true;
        ++wordCount;
    }
}

void AutocompleteIndex::collect(const Node& node, std::string& current, std::vector<std::string>& output, std::size_t limit) {
    using Iterator = decltype(node.children.cbegin());
    struct Frame { Iterator next, end; };
    if (output.size() >= limit) return;
    const auto prefixLength = current.size();
    std::vector<Frame> stack;
    if (node.terminal) output.push_back(current);
    stack.push_back({node.children.cbegin(), node.children.cend()});
    while (!stack.empty() && output.size() < limit) {
        auto& frame = stack.back();
        if (frame.next == frame.end) {
            stack.pop_back();
            if (!stack.empty()) current.pop_back();
            continue;
        }
        const auto& [character, child] = *frame.next++;
        current.push_back(character);
        if (child->terminal) output.push_back(current);
        stack.push_back({child->children.cbegin(), child->children.cend()});
    }
    current.resize(prefixLength);
}

std::vector<std::string> AutocompleteIndex::suggest(const std::string& prefix, std::size_t limit) const {
    if (limit == 0) return {};
    const Node* node = &root;
    for (char character : prefix) {
        const auto found = node->children.find(character);
        if (found == node->children.end()) return {};
        node = found->second;
    }
    std::vector<std::string> output;
    output.reserve(limit < wordCount ? limit : wordCount);
    std::string current = prefix;
    collect(*node, current, output, limit);
    return output;
}

std::size_t AutocompleteIndex::size() const { return wordCount; }
bool AutocompleteIndex::empty() const { return wordCount == 0; }
