// Provides interface for creating families of related or dependent objects without specifying their concrete classes.

/*
It’s particularly useful in situations where:

You need to create objects that must be used together and are part of a consistent family (e.g., GUI elements like buttons, checkboxes, and menus).
Your system must support multiple configurations, environments, or product variants (e.g., light vs. dark themes, Windows vs. macOS look-and-feel).
You want to enforce consistency across related objects, ensuring that they are all created from the same factory.

The Abstract Factory Pattern encapsulates object creation into factory interfaces.

Each concrete factory implements the interface and produces a complete set of related objects. This ensures that your code remains extensible, consistent, and loosely coupled to specific product implementations.

*/

// Problem: Invoice and Payment Gateway must be grouped together for a particular Region.


#include<iostream>
#include <memory>
using namespace std;
class PaymentGateway{
        public:
        virtual void processPayment(long long amount)= 0;
        virtual ~PaymentGateway() = default;
};

class RazorPay : public PaymentGateway{

    public:
    void processPayment(long long amount) override{
        cout<<"Processing Payment of amount " << amount << " via RazorPay"<< endl;
    }
};
class PayPal : public PaymentGateway{

    public:
    void processPayment(long long amount) override{
        cout<<"Processing Payment of amount " << amount << " via PayPal"<< endl;
    }
};

class Invoice{
    public:
    virtual void generateInvoice()=0;
    virtual ~Invoice() = default;
};


class GST: public Invoice{
    public:
    void generateInvoice() override{
        cout<<"Generated GST Invoice." << endl;
    }

};
class USInvoice : public Invoice{
    public:
    void generateInvoice() override{
        cout<<"Generated US Invoice." << endl;
    }

};

class RegionFactory{

    public:
        virtual Invoice* generateInvoice()= 0;
        virtual PaymentGateway* createGateway()= 0;
        virtual ~RegionFactory() = default;

};

class IndiaFactory : public RegionFactory{

    public:
    Invoice* generateInvoice() override{
        return new GST();
    }
        

    PaymentGateway* createGateway() override{
        return new RazorPay();

    }
};
class USFactory : public RegionFactory{

    public:

    Invoice* generateInvoice() override{
        return new USInvoice();
    }
        

    PaymentGateway* createGateway() override{
        return new PayPal();

    }
};
// ?Client
class CheckoutService {
    RegionFactory * factory;
    public:
    CheckoutService(RegionFactory* factory ): factory(factory){};

    void completeOrder(long long amount){
        PaymentGateway* gateway = factory->createGateway();
        gateway->processPayment(amount);
        Invoice* invoice = factory->generateInvoice();
        invoice->generateInvoice();

        delete gateway;
        delete invoice;
    }

};

int main(){
    cout<< "Completing India Order" << endl;
    IndiaFactory infactory;
    CheckoutService incheckout(&infactory);
    incheckout.completeOrder(10000);
    cout << endl;
    cout<< "Completing US Order" << endl;

    USFactory usfactory;

    CheckoutService uscheckout(&usfactory);
    uscheckout.completeOrder(5000);
 
    return 0;
}