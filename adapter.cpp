
/*

The problem Adapter solves

Your code expects one interface, but the class you need to use has a different one, and you can't or shouldn't change it. Typical reasons:

It's a third-party library or SDK.
It's old code that other parts of the system still depend on.
It's another team's class.

Rewriting every caller to match each library is messy, and your app code ends up full of library-specific details.

The idea

Put a small class in between. It speaks the interface your code wants on one side, and the other class's language on the other side.


*/








#include <cmath>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

// ---------- TARGET: the interface our app already uses ----------
class PaymentProcessor {
public:
    virtual ~PaymentProcessor() = default;
    virtual bool pay(double amountInRupees) = 0;
};

// ---------- ADAPTEES: existing classes we cannot (or should not) change ----------
// Old bank library: wants paise (integer) and an account code, returns 0 on success
class LegacyBankApi {
public:
    int makeTransaction(long amountInPaise, const string& accountCode) {
        cout << "  [LegacyBankApi] " << amountInPaise << " paise from " << accountCode << '\n';
        return 0;
    }
};

// Third-party SDK: wants a double and a currency code, returns a status string
class GlobalPaySdk {
public:
    string charge(double amount, const string& currency) {
        cout << "  [GlobalPaySdk] charging " << amount << ' ' << currency << '\n';
        return "OK";
    }
};

// ---------- ADAPTERS: implement the Target, wrap an Adaptee ----------
class LegacyBankAdapter : public PaymentProcessor {
public:
    explicit LegacyBankAdapter(string accountCode) : accountCode_(std::move(accountCode)) {}

    bool pay(double amountInRupees) override {
        long paise = std::lround(amountInRupees * 100);        // translate the unit
        return api_.makeTransaction(paise, accountCode_) == 0;  // translate the result
    }

private:
    LegacyBankApi api_;          // the adaptee, held inside (composition)
    string accountCode_;
};

class GlobalPayAdapter : public PaymentProcessor {
public:
    bool pay(double amountInRupees) override {
        return sdk_.charge(amountInRupees, "INR") == "OK";      // translate the result
    }

private:
    GlobalPaySdk sdk_;
};

// ---------- CLIENT: knows only PaymentProcessor ----------
void checkout(PaymentProcessor& processor, double amount) {
    if (processor.pay(amount)) {
        cout << "  payment of " << amount << " succeeded\n";
    } else {
        cout << "  payment failed\n";
    }
}

int main() {
    vector<unique_ptr<PaymentProcessor>> processors;
    processors.push_back(make_unique<LegacyBankAdapter>("ACC-42"));
    processors.push_back(make_unique<GlobalPayAdapter>());

    for (auto& p : processors) {
        checkout(*p, 499.50);
    }
    return 0;
}