// Student Name: Ho Quoc Huy
// Student ID: 25120335
// Reference concept: Fragile Base Class Problem (adapted from Effective Java, Item 18)
#include <iostream>
#include <vector>
using namespace std;

// Base class simulating a library collection
class IntList {
private:
    vector<int> data;

public:
    virtual ~IntList() = default;

    virtual void add(int value) {
        data.push_back(value);
    }

    // Internal self-use: addAll() calls virtual add()
    virtual void addAll(const vector<int>& items) {
        for (int x : items) {
            add(x);
        }
    }

    size_t size() const { return data.size(); }
    int get(size_t index) const { return data.at(index); }
};

// Problematic design using Inheritance
class InheritedCountingList : public IntList {
private:
    int addCount = 0;

public:
    void add(int value) override {
        addCount++;
        IntList::add(value);
    }

    void addAll(const vector<int>& items) override {
        addCount += static_cast<int>(items.size());
        IntList::addAll(items);
    }

    int getAddCount() const { return addCount; }
};

// Refactored design using Composition (Wrapper / Forwarding)
class ComposedCountingList {
private:
    IntList internalList;
    int addCount = 0;

public:
    void add(int value) {
        addCount++;
        internalList.add(value);
    }

    void addAll(const vector<int>& items) {
        addCount += static_cast<int>(items.size());
        internalList.addAll(items);
    }

    // Forwarding methods required by composition wrapper
    size_t size() const { return internalList.size(); }
    int get(size_t index) const { return internalList.get(index); }
    int getAddCount() const { return addCount; }
};

int main() {
    cout << "Student: Ho Quoc Huy - ID: 25120335\n";
    cout << "Part 3 Demo: Fragile Base Class Problem & Refactoring\n\n";

    vector<int> sample = {10, 20, 30};
    int expected = static_cast<int>(sample.size());

    cout << "=== Test A: Inheritance (InheritedCountingList) ===\n";
    InheritedCountingList badList;
    badList.addAll(sample);
    cout << "Added {10, 20, 30} using addAll().\n";
    cout << "List size: " << badList.size() << "\n";
    cout << "Expected addCount: " << expected
         << " | Actual addCount: " << badList.getAddCount() << "\n";
    if (badList.getAddCount() == expected) {
        cout << "[TEST PASSED]\n";
    } else {
        cout << "[TEST FAILED]\n";
    }

    cout << "\n=== Test B: Composition (ComposedCountingList) ===\n";
    ComposedCountingList goodList;
    goodList.addAll(sample);
    cout << "Added {10, 20, 30} using addAll().\n";
    cout << "List size: " << goodList.size() << "\n";
    cout << "Expected addCount: " << expected
         << " | Actual addCount: " << goodList.getAddCount() << "\n";
    if (goodList.getAddCount() == expected) {
        cout << "[TEST PASSED]\n";
    } else {
        cout << "[TEST FAILED]\n";
    }

    return 0;
}
