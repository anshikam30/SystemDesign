
#include <string>
#include <iostream>
#include <memory>
// Provides interface for creating objects in the superclass but allow sublcasses to alter the type of objects that will be created.
// used when type of object is not known until runtime, to avoid if-else statements. Supports OCP.

using namespace std;
/* 
Problem: Sending Notifications

Naively: Have an if-else statement of notification types.

*/

class EmailNotification{
    public:
    void send(const string &msg) override{
        cout<<"Sending message via Email"<< msg <<endl;
    }
};
class SMSNotification{
    public:
    void send(const string &msg) override{
        cout<<"Sending message via SMS"<< msg <<endl;
    }
};
class WANotification{
    public:
    void send(const string &msg) override{
        cout<<"Sending message via WhatsApp"<<msg << endl;
    }
};
class NotificationService{

    public:
        void sendNotification(const string &type, const string &msg){

            if(type=="EMAIL"){
                EmailNotification email;
                email.send(msg);
            }
            else if(type=="SMS"){
                SMSNotification sms;
                sms.send(msg);
            }
            else if(type=="WhatsApp"){
                WANotification wa;
                wa.send(msg);
            }
            
        }

};

// Adding a new type of notification service would mean to modify the Notiifcation Service code. This will be a nightmare to maintain.
// Every time you add a new notification channel, you must modify the same core logic. Violates OCP Principle.

// SO Create a simple factory, maintains a creation logic of object in one class. 



// Product Interface
class Notification{
    public:
    virtual void send(const string &msg) = 0;
    virtual ~Notification() = default;
};


// Concrete Classes
class EmailNotification: public Notification{
    public:
    void send(const string &msg) override{
        cout<<"Sending message via Email"<< msg <<endl;
    }
};
class SMSNotification: public Notification{
    public:
    void send(const string &msg) override{
        cout<<"Sending message via SMS"<< msg <<endl;
    }
};
class WANotification: public Notification{

    public:
    void send(const string &msg) override{
        cout<<"Sending message via WhatsApp"<<msg << endl;
    }
};

// Define an abstract class that declares the factory method and will create the object.
// Think of this class as a template: it does not know what notification it is sending, but it knows how to send it. 
// It defers the choice of notification type to its subclasses.
class NotificationCreator{

    public:
    virtual unique_ptr<Notification> createNotification() = 0;
    void send(const string &msg){
        auto notification = createNotification();
        notification->send(msg);
    }
    virtual ~NotificationCreator() = default;

};

// ?Concrete Creators
class EmailNotificationCreator: public NotificationCreator{
    public:
    unique_ptr<Notification> createNotification() override{
        return make_unique<EmailNotification>();
    }
};
class SMSNotificationCreator: public NotificationCreator{
    public:
    unique_ptr<Notification> createNotification() override{
        return make_unique<SMSNotification>();
    }
};
class WANotificationCreator: public NotificationCreator{

    public:
    unique_ptr<Notification> createNotification() override{
        return make_unique<WANotification>();
    }
};

// Client Code:


int main(){

    unique_ptr<NotificationCreator> creator = make_unique<EmailNotificationCreator>();
    creator->send("Welcome to TUF!");

    creator = make_unique<SMSNotificationCreator>();
    creator->send("Your OTP is 12346");
    return 0;
}

// If we want to add any new service eg sending notification to SLACK just define the corresponsing concrete class of Notification interface and NotificationCreator.