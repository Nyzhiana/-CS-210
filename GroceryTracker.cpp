#include "GroceryTracker.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <cctype>

// Normalize search text so capitalization does not affect results.
static std::string normalize(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    if (!text.empty()) text[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(text[0])));
    return text;
}

bool GroceryTracker::load(const std::string& filename) {
    std::ifstream input(filename);
    if (!input) return false;
    frequencies.clear();
    std::string item;
    // Each occurrence increases the corresponding map count.
    while (input >> item) ++frequencies[normalize(item)];
    return input.eof() && !input.bad();
}

bool GroceryTracker::backup(const std::string& filename) const {
    std::ofstream output(filename);
    if (!output) return false;
    for (const auto& entry : frequencies)
        output << entry.first << ' ' << entry.second << '\n';
    output.close();
    return !output.fail();
}

int GroceryTracker::frequency(const std::string& item) const {
    const auto found = frequencies.find(normalize(item));
    return found == frequencies.end() ? 0 : found->second;
}

void GroceryTracker::printList() const {
    for (const auto& entry : frequencies)
        std::cout << entry.first << ' ' << entry.second << '\n';
}

void GroceryTracker::printHistogram() const {
    for (const auto& entry : frequencies)
        std::cout << entry.first << ' ' << std::string(entry.second, '*') << '\n';
}
