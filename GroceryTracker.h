// CS 210 Project Three - Corner Grocer
#ifndef GROCERY_TRACKER_H
#define GROCERY_TRACKER_H
#include <map>
#include <string>

class GroceryTracker {
private:
    std::map<std::string, int> frequencies;
public:
    bool load(const std::string& filename);
    bool backup(const std::string& filename) const;
    int frequency(const std::string& item) const;
    void printList() const;
    void printHistogram() const;
};
#endif
