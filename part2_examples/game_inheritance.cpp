// Student Name: Ho Quoc Huy
// Student ID: 25120335
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Character {
protected:
    string name;

public:
    Character(const string& name) : name(name) {}
    virtual ~Character() = default;

    virtual void move() const = 0;
    virtual void attack() const = 0;
    virtual void defend() const = 0;

    void performTurn() const {
        cout << "=== " << name << "'s Turn ===\n";
        move();
        attack();
        defend();
    }
};

class WalkingSwordShieldKnight : public Character {
public:
    WalkingSwordShieldKnight(const string& name) : Character(name) {}

    void move() const override {
        cout << "  Move:   " << name << " walks on foot.\n";
    }
    void attack() const override {
        cout << "  Attack: " << name << " slashes with a sword (25 dmg).\n";
    }
    void defend() const override {
        cout << "  Defend: " << name << " blocks with a steel shield.\n";
    }
};

class FlyingMagicBarrierMage : public Character {
public:
    FlyingMagicBarrierMage(const string& name) : Character(name) {}

    void move() const override {
        cout << "  Move:   " << name << " flies through the air.\n";
    }
    void attack() const override {
        cout << "  Attack: " << name << " casts a fireball (40 dmg).\n";
    }
    void defend() const override {
        cout << "  Defend: " << name << " raises a magic barrier.\n";
    }
};

class WalkingBowDodgeArcher : public Character {
public:
    WalkingBowDodgeArcher(const string& name) : Character(name) {}

    void move() const override {
        cout << "  Move:   " << name << " walks on foot.\n";
    }
    void attack() const override {
        cout << "  Attack: " << name << " shoots arrows (35 dmg).\n";
    }
    void defend() const override {
        cout << "  Defend: " << name << " dodges the attack.\n";
    }
};

// Combines Fly (from Mage) with Sword & Shield (from Knight) -> duplicated code
class FlyingSwordShieldPaladin : public Character {
public:
    FlyingSwordShieldPaladin(const string& name) : Character(name) {}

    void move() const override {
        cout << "  Move:   " << name << " flies through the air.\n";
    }
    void attack() const override {
        cout << "  Attack: " << name << " slashes with a sword (25 dmg).\n";
    }
    void defend() const override {
        cout << "  Defend: " << name << " blocks with a steel shield.\n";
    }
};

int main() {
    cout << "Student: Ho Quoc Huy - ID: 25120335\n";
    cout << "Demo: Game Characters using INHERITANCE\n\n";

    WalkingSwordShieldKnight arthur("Arthur");
    FlyingMagicBarrierMage merlin("Merlin");
    WalkingBowDodgeArcher robin("Robin");
    FlyingSwordShieldPaladin galahad("Galahad");

    vector<Character*> party = { &arthur, &merlin, &robin, &galahad };
    for (Character* hero : party) {
        hero->performTurn();
        cout << "\n";
    }

    return 0;
}
