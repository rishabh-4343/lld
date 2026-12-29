

// Composite Pattern



/*


*/



#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;




class OrgComponent{

    public:
    virtual int getSalary() =0;
    virtual int getHeadCount() =0;
    virtual void PrintHeirarchy(string indent) =0;
    virtual ~OrgComponent(){};        
};

class Employee : public OrgComponent{
    public:
    
    Employee(string name, string title, int salary):
    name_(name), title_(title), salary_(salary){};


    int salary() override{
        return salary;
    }

    string getHeadCount() override{
        return 1;
    }

    void printHierarchy(string indent) override {
        cout << indent << "- " << name << " (" << title << ", $" << salary << ")" << endl;
    }
    
    
    private:
    string name_;
    string title_;
    int salary_;
};


class Manager : public OrgComponent{

private:
    string name, title;
    int salary;
    vector<OrgComponent*> members;

public:
    Manager(string name, string title, int salary)
        : name(name), title(title), salary(salary) {}

    void addMember(OrgComponent* member) {
        members.push_back(member);
    }

    void removeMember(OrgComponent* member) {
        members.erase(remove(members.begin(), members.end(), member), members.end());
    }

    int getSalary() override {
        int total = salary;
        for (OrgComponent* member : members) total += member->getSalary();
        return total;
    }

    int getHeadcount() override {
        int count = 1;
        for (OrgComponent* member : members) count += member->getHeadcount();
        return count;
    }

    void printHierarchy(string indent) override {
        cout << indent << "+ " << name << " (" << title << ", $" << salary << ")" << endl;
        for (OrgComponent* member : members) member->printHierarchy(indent + "  ");
    }
};

int main() {
    Employee dev1("Alice", "Senior Engineer", 120000);
    Employee dev2("Bob", "Engineer", 95000);
    Employee dev3("Charlie", "Engineer", 90000);
    Employee designer("Diana", "Designer", 100000);

    Manager techLead("Eve", "Tech Lead", 140000);
    techLead.addMember(&dev1);
    techLead.addMember(&dev2);

    Manager vpEng("Frank", "VP Engineering", 200000);
    vpEng.addMember(&techLead);
    vpEng.addMember(&dev3);

    Manager vpProduct("Grace", "VP Product", 190000);
    vpProduct.addMember(&designer);

    Manager ceo("Hank", "CEO", 300000);
    ceo.addMember(&vpEng);
    ceo.addMember(&vpProduct);

    cout << "---- Organization Chart ----" << endl;
    ceo.printHierarchy("");

    cout << "\nTotal Payroll: $" << ceo.getSalary() << endl;
    cout << "Total Headcount: " << ceo.getHeadcount() << endl;
    cout << "\nEngineering Payroll: $" << vpEng.getSalary() << endl;
    cout << "Engineering Headcount: " << vpEng.getHeadcount() << endl;

    return 0;
}