#include <iostream>
#include <utility>
#include <memory>
#include <string>

using namespace std;



class Channel{

    public:
    virtual ~Channel() = default;

    virtual void deliver(const string& to, const string& text) =0;

};

class EmailChannel : public Channel{

    public:
    void deliver( const string& to, const string& next)
     {
        cout<<"delivering to : " << to << " with content : "<<text<<"\n";
    }


};


class SmsChannel : public Channel{
    
    public:

    void deliver( const string& to, const string& next)
     {
        cout<<"delivering to : " << to << " with content : "<<text<<"\n";
    }


};


class PushChannel : public Channel{

    public:
    void deliver( const string& to, const string& next)
     {
        cout<<"delivering to : " << to << " with content : "<<text<<"\n";
    }


};





class Notification {

    public:
    explicit Notification(unique_ptr<Channel> channel) : channel_(move(channel)) {}
    virtual ~Notification()=default;


    virtual notify(const string& to, const string& text)=0;

    void setChannel(unique_ptr<Channel> channel){
        channel_ = move(channel);
    }


    protected:
    unique_ptr<Channel> channel_;

};

class Alert{
    public:
    using Notification::Notification // reuse the base constructor 

    void notify(const string& to, const string& message) override {
        channel_->deliver(to, "URGENT: " + message);
        channel_->deliver(to, "URGENT (repeat): " + message);
    }

};




class Reminder : public Notification {
public:
    Reminder(unique_ptr<Channel> channel, string when)
        : Notification(std::move(channel)), when_(std::move(when)) {}

    // A reminder is gentle: one message with the time attached
    void notify(const string& to, const string& message) override {
        channel_->deliver(to, "Reminder for " + when_ + ": " + message);
    }

private:
    string when_;
};




// =====================================================================
// Client: knows only Notification, never which kind or which channel
// =====================================================================
void tellUser(Notification& n, const string& user, const string& message) {
    n.notify(user, message);
}

int main() {
    cout << "Alert over SMS:\n";
    Alert smsAlert(make_unique<SmsChannel>());
    tellUser(smsAlert, "ravi", "server is down");

    cout << "\nAlert over email (same Alert class, different channel):\n";
    Alert emailAlert(make_unique<EmailChannel>());
    tellUser(emailAlert, "ravi", "server is down");

    cout << "\nReminder over push:\n";
    Reminder meeting(make_unique<PushChannel>(), "3 PM");
    tellUser(meeting, "ravi", "team meeting");

    cout << "\nSame reminder, channel swapped to email at runtime:\n";
    meeting.setChannel(make_unique<EmailChannel>());
    tellUser(meeting, "ravi", "team meeting");
    return 0;
}