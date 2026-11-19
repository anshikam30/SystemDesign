

#include<iostream>
#include<memory>
#include <chrono>
using namespace std;

class PaymentProcessor {
public:
   virtual void processPayment(double amount) = 0;
   virtual bool isPaymentSuccessful() = 0;
   virtual string getTransactionId() = 0;
   virtual ~PaymentProcessor() {}
};

class OurPaymentGateWay:  public PaymentProcessor{

    bool paymentSuccessful;
    string transactionID;
   

    public:

    void processPayment(double amount) override{
        cout<<"Processing payment of amount: " << amount << endl;
         auto now = chrono::duration_cast<chrono::milliseconds>(
            chrono::system_clock::now().time_since_epoch()).count();
        transactionID = "TXN_" + to_string(now);
        paymentSuccessful = true;
    }

    bool isPaymentSuccessful() override{
         return paymentSuccessful;
    } 

    string getTransactionId() override{
        return "The Transaction ID is: " + transactionID;
    }

};


class ThirdPartyPaymentGateway{

    long transactionReference = 0;
    bool isPaymentSuccesful = false;
public:

    void executeTransaction(double totalAmount){
        cout << "LegacyGateway: Executing " << totalAmount << endl;
        transactionReference = chrono::duration_cast<chrono::nanoseconds>(
            chrono::system_clock::now().time_since_epoch()).count();
        isPaymentSuccesful= true;
    }

    bool checkStatus(){
         return isPaymentSuccesful;
    } 

    long getTransactionReference(){
        return transactionReference;
    }


};


class PaymentGatewayAdapter: public PaymentProcessor{
    ThirdPartyPaymentGateway *orig_gateway;
    long transRef;

    public:
    void processPayment(double amount) override{
        cout<<"Processing payment of amount " << amount << " using Adapter" << endl;
         orig_gateway->executeTransaction(amount);
         transRef = orig_gateway->getTransactionReference();
    }

    bool isPaymentSuccessful() override{
         return orig_gateway->checkStatus();
    } 

    string getTransactionId() override{
        return to_string(transRef);
    }


};

class CheckoutService {
private:
    PaymentProcessor* paymentProcessor;

public:
    CheckoutService(PaymentProcessor* processor) : paymentProcessor(processor) {}

    void checkout(double amount) {
        std::cout << "Checkout: Processing order for $" << amount << std::endl;
        paymentProcessor->processPayment(amount);
        if (paymentProcessor->isPaymentSuccessful()) {
            std::cout << "Checkout: Order successful! Txn: "
                      << paymentProcessor->getTransactionId() << std::endl;
        } else {
            std::cout << "Checkout: Order failed." << std::endl;
        }
    }
};


int main() {
    OurPaymentGateWay processor;
    CheckoutService checkout(&processor);
    checkout.checkout(199.99);

    PaymentGatewayAdapter processor2;
    CheckoutService checkout2(&processor2);
    checkout2.checkout(100000);
    return 0;
}