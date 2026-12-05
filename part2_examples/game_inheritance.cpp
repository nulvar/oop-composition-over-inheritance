// Student Name: Hồ Quốc Huy
// Student ID: 25120335
#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Character{
    protected:
        string name;
    public:
        Character(const string& name) : name(name) {}
        virtual ~Character() = default;
        virtual void move() const = 0;
        virtual void attack() const = 0;
        virtual void defend() const = 0;
        
        void performTurn() const{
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
        // TODO: Tu viet hanh vi tan cong bang phep thuat (vd: casts a fireball, damage bao nhieu?)
        cout << " Attack: " << name << " casts a fireball (40 dmg).\n";
    }
    void defend() const override {
        // TODO: Tu viet hanh vi phong thu bang la chan phep (magic barrier)
        cout << " Defend: " << name << " magic barrier.\n";
    }
};

class WalkingBowDodgeArcher : public Character {
public:
    WalkingBowDodgeArcher(const string& name) : Character(name) {}

    void move() const override {
        // TODO: Goi y: giong het Knight -> ban se thay bat dau bi lap code o day!
        cout << "  Move:   " << name << " walks on foot.\n";
    }
    void attack() const override {
        // TODO: Tu viet hanh vi ban cung
        cout << " Attack: " << name << " shoot arrows.\n";
    }
    void defend() const override {
        // TODO: Tu viet hanh vi ne don (dodge)
        cout << " Defend: " << name << " dodge.\n";
    }
};

// Lop thu 4: Ket hop Fly (cua Mage) + Sword & Shield (cua Knight)
class FlyingSwordShieldPaladin : public Character {
public:
    FlyingSwordShieldPaladin(const string& name) : Character(name) {}

    void move() const override {
        // TODO: Tu viet hanh vi bay (bi lap lai tu Mage)
        cout << "  Move:   " << name << " flies through the air.\n";
    }
    void attack() const override {
        // TODO: Tu viet hanh vi chem kiem (bi lap lai tu Knight)
        cout << "  Attack: " << name << " slashes with a sword (25 dmg).\n";
    }
    void defend() const override {
        // TODO: Tu viet hanh vi do bang khien (bi lap lai tu Knight)
        cout << "  Defend: " << name << " blocks with a steel shield.\n";
    }
};

int main() {
    cout << "Student: Hồ Quốc Huy - ID: 25120335.\n";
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