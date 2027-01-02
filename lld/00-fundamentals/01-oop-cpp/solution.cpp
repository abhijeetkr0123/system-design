/* requirements : 

user -> id, name, email, phone, set of channels.

set of channels -> email, sms, push

NotificationService::notify(userId, message) sends the messsage 
through all of the user's preferred channels.


A message can be formatted before sending: plain, or uppercase "URGENT" style. 
The format is chosen per call.

If a user has no channels, or the user doesn't exist → handle gracefully (no crash).

*/


/* constraints:
Adding a WhatsApp channel must require only a new class + registering it —
no edits inside NotificationService.

No public data fields on User.

No if/else or switch on channel type anywhere.

Every base class has a virtual destructor; every override uses override.
No raw new / delete.


*/


#include<iostream>
#include<string>
#include<stdexcept>
#include<memory>
#include<vector>
#include<cctype>
#include <unordered_map>

class Channels;

class User {
public:
    User(const int id, const std::string& name, const std::string& email, const std::string& phoneNo,
    const std::vector<Channels*>& channels) : id_(id), name_(name), email_(email), phoneNo_(phoneNo), channels_(channels) {}

    const std::string& GetPhoneNo() const {
        return phoneNo_;
    }

    const std::string& GetEmail() const{
        return email_;
    }

    int GetId() const {
        return id_;
    }

    const std::vector<Channels*>& GetChannels() const {
        return channels_;
    }

private:
    const int id_;
    const std::string name_;
    const std::string email_;
    const std::string phoneNo_;
    std::vector<Channels*> channels_;
};


class Channels {
public:
    virtual ~Channels() = default;
    virtual const std::string& name() const = 0; 

    virtual void send(const User& u, const std::string& message) const = 0;
};

class Email : public Channels {
public:
    const std::string& name() const override {
        return name_;
    }

    void send(const User& u, const std::string& message) const override {
        std::cout << "Email to " << u.GetEmail() << ": " << message << "\n";
    }

private:
    const std::string name_ = "Email";
};

class SMS : public Channels {
public:
    const std::string &name() const override {
        return name_;
    }

    void send(const User& u, const std::string& message) const override {
        std::cout << "SMS to " << u.GetPhoneNo() << ": " << message << "\n";
    }

private:
    const std::string name_ = "SMS";
};

class Push : public Channels {
public:
    const std::string &name() const override {
        return name_;
    }

    void send(const User& u, const std::string& message) const override {
        std::cout << "Push to " << u.GetId() << ": " << message << "\n";
    }

private:
    const std::string name_ = "Push";
};

class Formatter {

public:
    virtual ~Formatter() = default;
    virtual std::string format(std::string msg) const = 0;
};

class PlainFormatter: public Formatter {

public:
    std::string format(std::string msg) const override {
        return msg;
    }
};

class UrgentFormatter: public Formatter {

public:
    std::string format(std::string msg) const override {
        for (char& ch : msg) {
            ch = std::toupper(ch);
        }

        return "URGENT: " + msg;
    }
};

class NotificationService {
public: 
    Channels* registerChannel(std::unique_ptr<Channels> ch) {
        channels_.push_back(std::move(ch));
        return channels_.back().get();
    }

    void addUser(const User& u) {
        auto result = mp_.emplace(u.GetId(), u);
        if (!result.second) std::cout << "user already exists\n";
    }

    void notify(int userId, const std::string& msg, const Formatter& f) {
        auto it = mp_.find(userId);
        if(it == mp_.end()) {
            std::cout << "user not found\n";
        } else {
            const User& u = it->second;
            const std::vector<Channels*> &ch = u.GetChannels();

            if(ch.empty()){
                std::cout << "user" << it->first << " has no channels\n";
            } else {
                std::string m = f.format(msg);

                for (auto c : ch) {
                    c->send(u, m);
                }
            }

        }
    }

private:
    std::vector<std::unique_ptr<Channels>> channels_;
    std::unordered_map<int, User> mp_;
};


int main() {
    NotificationService service;
    Channels* email = service.registerChannel(std::make_unique<Email>()); 
    Channels* sms = service.registerChannel(std::make_unique<SMS>());
    Channels* push = service.registerChannel(std::make_unique<Push>());

    User a(1, "abhijeet", "abhijeet@gmail.com", "8207", {email, sms});
    User b(2, "phenom", "phenom@gmail.com", "8604", {sms, push});
    User c(4, "noob", "noob@gmail.com", "9931", {sms});
    User d(3, "bot", "bot@gmail.com", "8450", {});
    User e(4, "pro", "pro@gmail.com", "9930", {push});

    service.addUser(a);
    service.addUser(b);
    service.addUser(c);
    service.addUser(d);
    service.addUser(e);


    PlainFormatter f;
    UrgentFormatter F;

    service.notify(1, "Hi, how are you!", f);
    service.notify(2, "Hey, whats up?", F);

    service.notify(4, "Hi, no any channels", f);

    service.notify(3, "Oh, come on!", f);
}