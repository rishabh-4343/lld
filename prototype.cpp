// Prototype Pattern

/
/* 
Prototype is a creational pattern that creates new objects by copying an existing, 
fully initialized instance, instead of building a fresh one from raw inputs. 



We need to keep some points in mind when working of prototype: 

1. Deep copy vs Shallow  Copy
2. Writing copy constructors by our own for some important things that need to be copied down with manual code.
the default copy constructors can only work for integers, strings, vectors..... 

the things which stores values somewhere else, and copying them in usual way will result in  two owners pointing to same thing. 


*/


#include <iostream>
#include <string>
#include <memory>
#include <utility>

using namespace std;



// ---------- A polymorphic part that the enemy OWNS through a base pointer ----------



class Weapon{

    public:

    virtual ~Weapon() = default;
    virtual unique_ptr<Weapon> clone() const =0; 
    virtual string name() const=0;
};




class Sword : public Weapon{
    
    public:
    string name() const override{
        return "sword";
    }


    unique_ptr<Weapon> clone() const override{
       return make_unique<Sword>(*this); 
    }


};



class Bow: public Weapon{

    public:
    string name() const override{
        return "bow";
    }

    unique_ptr<Weapon> clone() const override{
        make_unique<Sword>(*this);
    }
}


// ---------- A plain value part: copies itself, no help needed ----------



struct Stats {
    int attack = 0;
    int defense = 0;
};




class Enemy{


    public:
    Enemy( string name, Stats stats, unique_ptr<Weapon> weapon) :
    name_(move(name)), stats_(stats), weapon_(move(weapon)) {}


    virtual ~Enemy()=default();


    Enemy(const Enemy& other):
    name_(other.name_);
    stats_(other.stats_);
    weapon_(other.weapon_? other.weapon_-> clone() : nullptr()){}


    Enemy& operator=(const Enemy& ) = delete;

    virtual unique_ptr<Enemy> clone() const=0;


    void setName(string n) { name_ = std::move(n); }
    void setWeapon(unique_ptr<Weapon> w) { weapon_ = std::move(w); }
    const Weapon* weapon() const { return weapon_.get(); }

    void describe() const {
        cout << name_ << " atk=" << stats_.attack << " def=" << stats_.defense
             << " weapon=" << (weapon_ ? weapon_->name() : "none")
             << " (weapon at " << weapon_.get() << ")\n";
    }


    

    private:
        string name_;
        Stats stats_;
        unique_ptr<Weapon> weapon_;
};

class Goblin : public Enemy {
    public:
        Goblin() : Enemy("goblin", Stats{5, 2}, make_unique<Sword>()) {}
        // make_unique<Goblin>(*this) runs Goblin's implicit copy constructor,
        // which calls Enemy's hand-written copy constructor above.
        unique_ptr<Enemy> clone() const override { return make_unique<Goblin>(*this); }
    };



int main() {
    Goblin original;
    unique_ptr<Enemy> copy = original.clone();

    cout << "== Right after cloning ==\n";
    original.describe();
    copy->describe();                                  // different weapon address = deep copy

    cout << "\n== Swap the copy's weapon to a bow ==\n";
    copy->setWeapon(make_unique<Bow>());
    original.describe();                               // original keeps its sword
    copy->describe();
    return 0;
}
