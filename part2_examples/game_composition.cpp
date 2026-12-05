// Student Name: Ho Quoc Huy
// Student ID: 25120335
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ===================== 1. INTERFACES (ABSTRACT CLASSES) =====================
class IMovement {
public:
    virtual ~IMovement() = default;
    virtual void move(const string& name) const = 0;
};

class IAttack {
public:
    virtual ~IAttack() = default;
    virtual void attack(const string& name) const = 0;
};

class IDefense {
public:
    virtual ~IDefense() = default;
    virtual void defend(const string& name) const = 0;
};

// ===================== 2. CONCRETE BEHAVIORS =====================
// --- Movement behaviors ---
class WalkMovement : public IMovement {
public:
    void move(const string& name) const override {
        cout << "  Move:   " << name << " walks on foot.\n";
    }
};

class FlyMovement : public IMovement {
public:
    void move(const string& name) const override {
        // TODO: Tu viet hanh vi bay
        cout << " Move: " << name << " flies through air.\n";
    }
};

// --- Attack behaviors ---
class SwordAttack : public IAttack {
public:
    void attack(const string& name) const override {
        cout << "  Attack: " << name << " slashes with a sword (25 dmg).\n";
    }
};

class BowAttack : public IAttack {
public:
    void attack(const string& name) const override {
        // TODO: Tu viet hanh vi ban cung
        cout << " Attack: " << name << " shoot arrows (35 dmg).\n";
    }
};

class MagicAttack : public IAttack {
public:
    void attack(const string& name) const override {
        // TODO: Tu viet hanh vi tan cong phep thuat
        cout << " Attack: " << name << " casts a fireball (40 dmg).\n";
    }
};

// --- Defense behaviors ---
class ShieldDefense : public IDefense {
public:
    void defend(const string& name) const override {
        cout << "  Defend: " << name << " blocks with a steel shield.\n";
    }
};

class DodgeDefense : public IDefense {
public:
    void defend(const string& name) const override {
        // TODO: Tu viet hanh vi ne don
        cout << " Defend: " << name << " dodge.\n";
    }
};

class BarrierDefense : public IDefense {
public:
    void defend(const string& name) const override {
        // TODO: Tu viet hanh vi tao la chan phep
        cout << " Defend: " << name << " magic barrier.\n";
    }
};

// ===================== 3. CHARACTER (COMPOSITION: HAS-A) =====================
class Character {
private:
    string name;
    IMovement* movement;
    IAttack* attackBehavior;
    IDefense* defense;

public:
    Character(const string& name, IMovement* move, IAttack* atk, IDefense* def)
        : name(name), movement(move), attackBehavior(atk), defense(def) {}

    // Cam copy de tranh loi double-free khi dung raw pointer (Rule of Three)
    Character(const Character&) = delete;
    Character& operator=(const Character&) = delete;

    ~Character() {
        // TODO (QUAN TRONG): Giai phong bo nho cho movement, attackBehavior, defense
        delete movement;
        delete attackBehavior;
        delete defense;
    }

    // Thay doi hanh vi tai RUNTIME
    void setMovement(IMovement* newMove) {
        // TODO (QUAN TRONG): Kiem tra newMove != nullptr va newMove != movement,
        // sau do delete movement cu truoc khi gan newMove
        if(newMove != nullptr && newMove != movement){
            delete movement;
            movement = newMove;
        }
    }

    void setAttack(IAttack* newAttack) {
        // TODO (QUAN TRONG): Tuong tu setMovement cho attackBehavior
        if(newAttack != nullptr && newAttack != attackBehavior){
            delete attackBehavior;
            attackBehavior = newAttack;
        }
    }

    void setDefense(IDefense* newDefense) {
        // TODO (QUAN TRONG): Tuong tu setMovement cho defense
        if(newDefense != nullptr && newDefense != defense){
            delete defense;
            defense = newDefense;
        }
    }

    void performTurn() const {
        cout << "=== " << name << "'s Turn ===\n";
        if (movement) movement->move(name);
        if (attackBehavior) attackBehavior->attack(name);
        if (defense) defense->defend(name);
    }
};

// ===================== 4. MAIN (3 TESTS DOI CHIEU BAN KE THUA) =====================
int main() {
    cout << "Student: Ho Quoc Huy - ID: 25120335\n";
    cout << "Demo: Game Characters using COMPOSITION\n\n";

    // --- Test 1: Tao lai dung 4 nhan vat (chu y Paladin KHONG can class moi!) ---
    cout << "--- Test 1: Assembling 4 Characters without Subclasses ---\n";
    Character arthur("Arthur", new WalkMovement(), new SwordAttack(), new ShieldDefense());
    Character merlin("Merlin", new FlyMovement(), new MagicAttack(), new BarrierDefense());
    // TODO: Tao robin (Walk + Bow + Dodge) va galahad (Fly + Sword + Shield)
    // sau do goi performTurn() cho ca 4 nhan vat.
    Character robin("Robin", new WalkMovement(), new BowAttack(), new DodgeDefense());
    Character galahad("Galahad", new FlyMovement(), new SwordAttack(), new ShieldDefense());

    arthur.performTurn();
    merlin.performTurn();
    robin.performTurn();
    galahad.performTurn();

    // --- Test 2: So sanh so luong lop (Khac phuc Subclass Explosion) ---
    cout << "--- Test 2: Class Count Comparison ---\n";
    // TODO: In phep tinh doi chieu voi ban Ke thua:
    // 3 + 3 + 3 = 9 concrete behavior classes (thay vi 3 x 3 x 3 = 27 subclasses).
    // Them 1 Move (Teleport) + 1 Attack (Spear) chi can them 2 lop (tong 11),
    // thay vi phai them 21 lop con (len 48 lop) nhu Ke thua!
    int moves = 3, attacks = 3, defenses = 3;
    int inheritanceClasses = moves * attacks * defenses;
    int compositionClasses = moves + attacks + defenses;
    cout << "With " << moves << " moves, " << attacks << " attacks, " << defenses << " defenses:\n";
    cout << "  Inheritance needs up to: " << inheritanceClasses << " subclasses (M * A * D)\n";
    cout << "  Composition needs only:  " << compositionClasses << " behavior classes (M + A + D)\n";

    int newMoves = moves + 1, newAttacks = attacks + 1;
    cout << "After adding 1 Move + 1 Attack:\n";
    cout << "  Inheritance jumps to:    " << (newMoves * newAttacks * defenses)
         << " subclasses (+" << (newMoves * newAttacks * defenses - inheritanceClasses) << " classes!)\n";
    cout << "  Composition grows to:    " << (newMoves + newAttacks + defenses)
         << " behavior classes (+" << ((newMoves + newAttacks + defenses) - compositionClasses) << " classes)\n\n";
    // --- Test 3: Doi hanh vi tai RUNTIME (Diem manh nhat cua Composition) ---
    cout << "--- Test 3: Runtime Behavior Change ---\n";
    // TODO:
    // 1. In thong bao: Arthur picks up a Bow and drinks a Flying Potion!
    // 2. Goi arthur.setAttack(new BowAttack()); va arthur.setMovement(new FlyMovement());
    // 3. Goi lai arthur.performTurn(); -> Quan sat Arthur doi hanh vi NGAY TREN CUNG DOI TUONG!
    cout << "Before pickup (object address: " << &arthur << "):\n";
    arthur.performTurn();

    cout << "\n>> Arthur picks up a Bow and drinks a Flying Potion! <<\n";
    arthur.setAttack(new BowAttack());
    arthur.setMovement(new FlyMovement());

    cout << "After pickup  (object address: " << &arthur << "):\n";
    arthur.performTurn();
    return 0;
}