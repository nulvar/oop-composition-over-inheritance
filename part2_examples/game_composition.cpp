// Student Name: Ho Quoc Huy
// Student ID: 25120335
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Interfaces (Abstract Base Classes)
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

// Concrete Movement Behaviors
class WalkMovement : public IMovement {
public:
    void move(const string& name) const override {
        cout << "  Move:   " << name << " walks on foot.\n";
    }
};

class FlyMovement : public IMovement {
public:
    void move(const string& name) const override {
        cout << "  Move:   " << name << " flies through the air.\n";
    }
};

// Concrete Attack Behaviors
class SwordAttack : public IAttack {
public:
    void attack(const string& name) const override {
        cout << "  Attack: " << name << " slashes with a sword (25 dmg).\n";
    }
};

class BowAttack : public IAttack {
public:
    void attack(const string& name) const override {
        cout << "  Attack: " << name << " shoots arrows (35 dmg).\n";
    }
};

class MagicAttack : public IAttack {
public:
    void attack(const string& name) const override {
        cout << "  Attack: " << name << " casts a fireball (40 dmg).\n";
    }
};

// Concrete Defense Behaviors
class ShieldDefense : public IDefense {
public:
    void defend(const string& name) const override {
        cout << "  Defend: " << name << " blocks with a steel shield.\n";
    }
};

class DodgeDefense : public IDefense {
public:
    void defend(const string& name) const override {
        cout << "  Defend: " << name << " dodges the attack.\n";
    }
};

class BarrierDefense : public IDefense {
public:
    void defend(const string& name) const override {
        cout << "  Defend: " << name << " raises a magic barrier.\n";
    }
};

// Character using Composition (HAS-A)
class Character {
private:
    string name;
    IMovement* movement;
    IAttack* attackBehavior;
    IDefense* defense;

public:
    Character(const string& name, IMovement* move, IAttack* atk, IDefense* def)
        : name(name), movement(move), attackBehavior(atk), defense(def) {}

    // Prevent copying to avoid double-free with raw pointers (Rule of Three)
    Character(const Character&) = delete;
    Character& operator=(const Character&) = delete;

    ~Character() {
        delete movement;
        delete attackBehavior;
        delete defense;
    }

    void setMovement(IMovement* newMove) {
        if (newMove != nullptr && newMove != movement) {
            delete movement;
            movement = newMove;
        }
    }

    void setAttack(IAttack* newAttack) {
        if (newAttack != nullptr && newAttack != attackBehavior) {
            delete attackBehavior;
            attackBehavior = newAttack;
        }
    }

    void setDefense(IDefense* newDefense) {
        if (newDefense != nullptr && newDefense != defense) {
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

int main() {
    cout << "Student: Ho Quoc Huy - ID: 25120335\n";
    cout << "Demo: Game Characters using COMPOSITION\n\n";

    // Test 1: Assembling 4 characters without extra subclasses
    cout << "--- Test 1: Assembling 4 Characters without Subclasses ---\n";
    Character arthur("Arthur", new WalkMovement(), new SwordAttack(), new ShieldDefense());
    Character merlin("Merlin", new FlyMovement(), new MagicAttack(), new BarrierDefense());
    Character robin("Robin", new WalkMovement(), new BowAttack(), new DodgeDefense());
    Character galahad("Galahad", new FlyMovement(), new SwordAttack(), new ShieldDefense());

    arthur.performTurn();
    merlin.performTurn();
    robin.performTurn();
    galahad.performTurn();

    // Test 2: Class count comparison (M * A * D vs M + A + D)
    cout << "\n--- Test 2: Class Count Comparison ---\n";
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

    // Test 3: Runtime behavior change preserving object identity
    cout << "--- Test 3: Runtime Behavior Change ---\n";
    cout << "Before pickup (object address: " << &arthur << "):\n";
    arthur.performTurn();

    cout << "\n>> Arthur picks up a Bow and drinks a Flying Potion! <<\n";
    arthur.setAttack(new BowAttack());
    arthur.setMovement(new FlyMovement());

    cout << "After pickup  (object address: " << &arthur << "):\n";
    arthur.performTurn();

    return 0;
}
