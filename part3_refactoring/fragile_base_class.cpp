// Student Name: Ho Quoc Huy
// Student ID: 25120335
// Reference concept: Fragile Base Class Problem (adapted from Effective Java, Item 18)
#include <iostream>
#include <vector>
using namespace std;

// ===================== 1. BASE CLASS (SIMULATED LIBRARY CLASS) =====================
class IntList {
private:
    vector<int> data;

public:
    virtual ~IntList() = default;

    virtual void add(int value) {
        data.push_back(value);
    }

    // CHI TIET CAI DAT NOI BO (Self-use):
    // Lop cha goi lai chinh ham virtual add() ben trong addAll()!
    virtual void addAll(const vector<int>& items) {
        for (int x : items) {
            add(x); // Dynamic dispatch: neu la lop con, dong nay se nhay xuong override add()!
        }
    }

    size_t size() const { return data.size(); }
    int get(size_t index) const { return data.at(index); }
};

// ===================== 2. PROBLEMATIC DESIGN: INHERITANCE =====================
class InheritedCountingList : public IntList {
private:
    int addCount = 0;

public:
    void add(int value) override {
        addCount++;
        IntList::add(value);
    }

    void addAll(const vector<int>& items) override {
        // TODO (QUAN TRONG):
        // 1. Cong items.size() vao addCount (vi tac gia lop con nghi addAll them N phan tu)
        // 2. Goi IntList::addAll(items)
        // -> Hay quan sat: IntList::addAll lai goi nguoc lai ham add() o tren -> bi dem GAP DOI!
        addCount += items.size();
        IntList::addAll(items);
    }

    int getAddCount() const { return addCount; }
};

// ===================== 3. REFACTORED DESIGN: COMPOSITION (WRAPPER) =====================
class ComposedCountingList {
private:
    IntList internalList; // HAS-A: Chua IntList thay vi ke thua
    int addCount = 0;

public:
    void add(int value) {
        // TODO (QUAN TRONG): Tang addCount len 1, sau do uy quyen cho internalList.add(value)
        addCount++;
        internalList.add(value);
    }

    void addAll(const vector<int>& items) {
        // TODO (QUAN TRONG): Cong items.size() vao addCount, sau do uy quyen cho internalList.addAll(items)
        // -> Du internalList.addAll co goi internalList.add bao nhieu lan,
        //    no CHI goi ham cua IntList, KHONG bao gio nhay ra ComposedCountingList!
        addCount += items.size();
        internalList.addAll(items);
    }

    // NHUOC DIEM CUA COMPOSITION (Forwarding boilerplate - ghi nho cho Phan 3 muc 4!):
    // Phai viet lai cac ham chuyen tiep thu cong cho size() va get()
    size_t size() const {
        // TODO: Tra ve internalList.size()
        return internalList.size();
    }

    int get(size_t index) const {
        // TODO: Tra ve internalList.get(index)
        return internalList.get(index);
    }

    int getAddCount() const { return addCount; }
};

// ===================== 4. MAIN: EVIDENCE (FAILING TEST -> PASSING TEST) =====================
int main() {
    cout << "Student: Ho Quoc Huy - ID: 25120335\n";
    cout << "Part 3 Demo: Fragile Base Class Problem & Refactoring\n\n";

    vector<int> sample = {10, 20, 30};
    int expected = static_cast<int>(sample.size()); // 3

    // --- Test A: Problematic Inheritance ---
    cout << "=== Test A: Inheritance (InheritedCountingList) ===\n";
    InheritedCountingList badList;
    badList.addAll(sample);
    cout << "Added {10, 20, 30} using addAll().\n";
    cout << "List size: " << badList.size() << "\n";
    cout << "Expected addCount: " << expected
         << " | Actual addCount: " << badList.getAddCount() << "\n";
    // TODO: Dung if/else in ra "[TEST PASSED]" neu badList.getAddCount() == expected,
    // nguoc lai in ra "[TEST FAILED] - Double-counting caused by Fragile Base Class!"
    if(badList.getAddCount() == expected) cout << "[TEST PASSED]\n";
    else cout << "[TEST FAILED]\n";

    cout << "\n";

    // --- Test B: Refactored with Composition ---
    cout << "=== Test B: Composition (ComposedCountingList) ===\n";
    // TODO: Tao ComposedCountingList goodList, goi goodList.addAll(sample),
    // in ra list size, Expected vs Actual addCount, va kiem tra [TEST PASSED] / [TEST FAILED].
    ComposedCountingList goodList;
    goodList.addAll(sample);
    cout << "List size: " << goodList.size() << "\n";
    cout << "Expected addCount: " << expected
         << " | Actual addCount: " << goodList.getAddCount() << "\n";
    if(goodList.getAddCount() == expected) cout << "[TEST PASSED]\n";
    else cout << "[TEST FAILED]\n";

    return 0;
}