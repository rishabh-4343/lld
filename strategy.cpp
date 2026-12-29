

/*

 ------------------------ Strategy Pattern --------------------------


-> it's a Behavioural pattern
-> It puts each version of an algorithm in its own class behind a shared interface, so the code that uses it can swap the algorithm without itself.

-> Two ideas defines this pattern : 
1. Encapsulated Algorithms 
2. Runtime swapping



-> Three Players (Actors) 
1. Strategy 
2. Concrete Strategies
3. Context 

*/


#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

struct Student {
    string name;
    double grade;
    int age;
    int roll;

};

class SortStrategy {
    public:
    Virtual ~SortStrategy() =  default;
    virtual void sort (vector <Student>& s) const=0;

};



class SortByName :  public SortStrategy{

    public:
    void sort(vector<Student>& s) const override{
        sort(s.begin(), s.end(), [] (const Student& a, const Student& b) { return a.name <  b.name});
    }
};


class SortByGrade : public  SortStrategy{
    
    public:
    void sort(vector<Student>& s) const override{
        sort(s.begin(), s.end(), [] (const Student& a, const Student& b) { return a.grade > b.grade});
    }
};


class StudentSorter {
    unique_ptr<SortStrategy> strategy;

    public:
    explicit StudentSorter( unique_ptr<SortStrategy> s) :  strategy(move(s)) {}
    void setStrategy(unique_ptr<SortStrategy> s) { strategy = move(s); }
    void sort(vector<Student>& students) const{
        strategy->sort(students);
    }
};
