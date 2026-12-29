

// #include <iostream>
// #include <string>

// using namespace std;


// class Coffee{
    
    
//     public:

//     virtual double getCost() =0;
//     virtual string getDescription()=0;
//     virtual ~Coffee()=default;


// };



// class baseCoffee : public Coffee{

//     public:
//     double getCost() override{
//         return 1.00;
//     }

//     string getDescription() override{
//         return "base coffee";
//     }

// };




// class addOn :   public Coffee{

//     public:
//         explicit addOn( unique_ptr<Coffee> inner) : inner_(move(inner)) {};

//         int getCost() {return inner_->getCost()};
//         string getDescription() { return inner_->getDescription()};


//     private:
//     unique_ptr<Coffee> inner_;
// };

// class milkOn : public Addon{

//     public:
//     using addOn :: addOn;
//     int cost() const override { return inner_->cost() + 20; }
//     string description() const override { return inner_->description() + ", milk"; }

// };

// class Sugar : public AddOn {
// public:
//     using AddOn::AddOn;
//     int cost() const override { return inner_->cost() + 5; }
//     string description() const override { return inner_->description() + ", sugar"; }
// };

// class WhippedCream : public AddOn {
// public:
//     using AddOn::AddOn;
//     int cost() const override { return inner_->cost() + 30; }
//     string description() const override { return inner_->description() + ", whipped cream"; }
// };


// // =====================================================================
// // CLIENT: sees only Coffee. Has no idea how many layers there are.
// // =====================================================================
// void printBill(const Coffee& drink) {
//     cout << drink.description() << " = Rs " << drink.cost() << '\n';
// }

// int main() {
//     // 1. Plain drink, no layers
//     unique_ptr<Coffee> plain = make_unique<Espresso>();
//     printBill(*plain);

//     // 2. Build an order one layer at a time
//     unique_ptr<Coffee> order = make_unique<Espresso>();
//     order = make_unique<Milk>(std::move(order));          // wrap espresso in milk
//     order = make_unique<WhippedCream>(std::move(order));  // wrap that in cream
//     printBill(*order);

//     // 3. Same extra twice: double milk, plus sugar, on a different base
//     unique_ptr<Coffee> strong = make_unique<FilterCoffee>();
//     strong = make_unique<Milk>(std::move(strong));
//     strong = make_unique<Milk>(std::move(strong));
//     strong = make_unique<Sugar>(std::move(strong));
//     printBill(*strong);

//     // 4. All in one expression, inside-out
//     auto oneLine = make_unique<Sugar>(make_unique<Milk>(make_unique<Espresso>()));
//     printBill(*oneLine);
//     return 0;
// }


/// decorator have both : a "has-a" relation and a "is-a" relation with the interface it decorates, because it inherits it as well as holds a variable of it as well 


#include <iostream>
#include <memory>
#include <string>
#include <utility>

using namespace std;

class Coffee {
public:
    virtual double getCost() const = 0;
    virtual string description() const = 0;
    virtual ~Coffee() = default;
};

class Espresso : public Coffee {
public:
    double getCost() const override { return 20; }
    string description() const override { return "espresso coffee"; }
};

class AddOn : public Coffee {
public:
    explicit AddOn(unique_ptr<Coffee> inner) : inner_(std::move(inner)) {}

    double getCost() const override { return inner_->getCost(); }
    string description() const override { return inner_->description(); }

protected:
    unique_ptr<Coffee> inner_;
};

class Caramel : public AddOn {
public:
    using AddOn::AddOn;

    double getCost() const override { return inner_->getCost() + 10; }
    string description() const override { return inner_->description() + " + caramel"; }
};

class Cream : public AddOn {
public:
    using AddOn::AddOn;

    double getCost() const override { return inner_->getCost() + 20; }
    string description() const override { return inner_->description() + " + cream"; }
};

int main() {
    unique_ptr<Coffee> order = make_unique<Espresso>();
    cout << order->description() << " = " << order->getCost() << '\n';

    order = make_unique<Caramel>(std::move(order));
    cout << order->description() << " = " << order->getCost() << '\n';

    order = make_unique<Cream>(std::move(order));
    cout << order->description() << " = " << order->getCost() << '\n';

    order = make_unique<Caramel>(std::move(order));   // double caramel
    cout << order->description() << " = " << order->getCost() << '\n';
    return 0;
}