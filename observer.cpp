




/*


----------------- Observer Design Pattern ----------------------


1. It's a behavioural pattern where one object, the subject, keeps a list of dependents, the observers, 
and notifies all of them automatically whenever its state  changes. 

2. The subject only know an interface and a list. 
3. it sets a one to many link


4. The subject will have three management methods: register, remove, notifyObservers.


Variants: Push or Pull 
Pull keeps the method signature stable but ties the observer to the subject's getters. 
Push keeps observers independent, but the signature changes when the data does. 


Edge Cases :
1. Unsubscribe during Notify
2. Lapsed listener leak - the subject holds a reference to each observer, so an observer that never unsubscribes is never garbage collected.
3. One failing observer - an exception in one update() stops the loop. Catch and loop per observer in production. 
4. Order and threads - do not depend on notification order, and protect the list with a lock or a copy on write list when threads registers and notify together. 
5. Async delivery - slow observers block the subject. an event bus or message queue delivers in the backgroud, which turns observer into the publish subscribe. 


Common Mistakes

1. Letting the subject import concrete observer classes, which brings back the coupling
2. forgetting to unsubscribe when a object is closed 
3. changing the subject's state inside update(), which can start an endless loop of notifications. 
4. Doing slow work like network calls inside update() on the subjects's thread
5. modifying the observer list while looping over it. 




Always unsubscribe before an observer dies. A common way to guarantee it is for the observer's destructor to unsubscribe itself.
Or store weak_ptr<Subscriber> in the list, and skip the ones that have expired. That's more advanced, and it's enough just to mention it.   








*/

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

class Subsriber {
    public:
    virtual ~Subscriber()=default;
    virtual void onNewVideo(const string& channel, const string& title) =0;

};


class Channel{
    public:
    explicit Channel (string name) = name_(move(name)) {}
    
    void subsribe( Subscriber* s){
        subscribers_push_back(s);
    }

    void unsubscribe(Subscriber* s){
        subsribers.erase(remove(subscribers_.begin(), subscribers_.end(), s), subscribers_.end());
    }

    void upload(const string& title)
    {
        cout << name_ << " uploaded \"" << title << "\"\n";
    }
    private:
    void notifyAll(const string& title)
    {
        for(Subscriber* s : subscribers_){
            s->onNewVideo(name_, title);
        }
    }
    
    string name_;
    vector<Subscriber*> subscribers_; 


};



class PhoneNotifier: public Subscriber{
    public:

    explicit EmailNotifier(string address): address_(move(address)){}

    void onNewVideo(const string& channel, const string& title0) override{
         cout << "  [email to " << address_ << "] New from " << channel << ": " << title << '\n';
    }

    private:
    string address_;
};


class WatchLater : public Subscriber {
public:
    void onNewVideo(const string& channel, const string& title) override {
        videos_.push_back(channel + " - " + title);
        cout << "  [watch later] saved, now " << videos_.size() << " video(s)\n";
    }
    void show() const {
        cout << "Watch later list:\n";
        for (const auto& v : videos_) cout << "  " << v << '\n';
    }
private:
    vector<string> videos_;                      // an observer can keep its own state
};


class WatchLater : public Subscriber {
public:
    void onNewVideo(const string& channel, const string& title) override {
        videos_.push_back(channel + " - " + title);
        cout << "  [watch later] saved, now " << videos_.size() << " video(s)\n";
    }
    void show() const {
        cout << "Watch later list:\n";
        for (const auto& v : videos_) cout << "  " << v << '\n';
    }
private:
    vector<string> videos_;                      // an observer can keep its own state
};


int main() {
    Channel tech("CodeWithAsha");
    Channel music("LofiBeats");

    PhoneNotifier ravi("ravi");
    EmailNotifier priya("priya@mail.com");
    WatchLater later;

    tech.subscribe(&ravi);
    tech.subscribe(&priya);
    tech.subscribe(&later);
    music.subscribe(&ravi);                      // one observer, two subjects
    music.subscribe(&later);

    cout << "== 1. Everyone subscribed hears it ==\n";
    tech.upload("Observer pattern in C++");

    cout << "\n== 2. Priya unsubscribes ==\n";
    tech.unsubscribe(&priya);
    tech.upload("Decorator pattern in C++");

    cout << "\n== 3. A different channel ==\n";
    music.upload("Rainy day mix");

    cout << '\n';
    later.show();
    return 0;
}
