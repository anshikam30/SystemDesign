
#include<iostream>


#include<string>


#include<algorithm>


#include<vector>


using namespace std;


/*


Lets an object change its behavior when its internal state changes, as if it were switching to a 


different class at runtime.


Useful when:


        1. Object can be in one of many distinct states, each with different behavior.


        2. Objects's behavior depend son current conetxt and context chamges over time.


Example: Vending Machine states


States: IdleState, ItemSelectedState, HasMoneyState, DispensingState.


Machine supports various user-facing operations: 


    selectItem(string itemCode)


    insertCoint(double amount)


    dispenseItem()


Each of these operations behave differently depending on machine's state.


Like dispenseItem() in IdleState should do nothing or show an error.


*/


// Naive Aprroach: USe if-else statements to manage state transitions.


enum State{


    IDLE, ITEM_SELECTED, HAS_MONEY, DISPENSING 


};


class VendingMachineNaive{


    State currentState;


    string selectedItem;


    double insertedAmount;


    public:


    


    VendingMachineNaive(): currentState(IDLE), selectedItem(""), insertedAmount(0.0){}


    void selectItem(string itemCode){


        switch (currentState){


            case IDLE:


                selectedItem = itemCode;


                currentState = ITEM_SELECTED;


                break;


            case ITEM_SELECTED:


                cout<<"Item already selected!" << endl;


                break;


            case HAS_MONEY:


                cout<<"Payment already recieved!"<< endl;


                break;


            case DISPENSING:


                cout<<"Currently Dispensing" << endl;


                break;


        }


    }


    void insertCoin(double amount){


        switch (currentState){


            case IDLE:


                cout<<"No item selected!" << endl;


                break;


            case ITEM_SELECTED:


                insertedAmount = amount;


                cout<<"Inserted $" << amount << endl;


                currentState = HAS_MONEY;


                break;


            case HAS_MONEY:


                cout<<"Money already Inserted!"<< endl;


                break;


            case DISPENSING:


                cout<<"Currently Dispensing" << endl;


                break;


        }


    }


    void dispense(){


        switch (currentState){


            case IDLE:


                cout<<"No item selected!" << endl;


                break;


            case ITEM_SELECTED:


              


                cout<<"Please Insert COint First!"<< endl;


                break;


            case HAS_MONEY:


                cout<<"Dispensing Item '" << selectedItem << "'" << endl;


                currentState = DISPENSING;


                cout<< "Item Dispensed Succesful!" << endl;


                resetMachine();


                break;


            case DISPENSING:


                cout<<"Currently Dispensing" << endl;


                break;


        }


    }



    void resetMachine(){


        selectedItem= "";


        insertedAmount = 0.0;


        currentState = IDLE;


    }


};



// the above approach is not scalable if number of states increases, cluttered code and violates SRP.


// Use State Pattern! Encapsulates specific state behaviour and state driven transitions.



// State Interface: All its concrete classes defines the possible states. Declares methods that


// Corresponds to actions the context supports.


class VendingMachine;


class MachineState{


    public:


    virtual ~MachineState(){}


    virtual void selectItem(VendingMachine* context, string itemCode) = 0;


    virtual void insertCoin(VendingMachine* context, double amount) = 0;


    virtual void dispense(VendingMachine* context) = 0;



};


// Concrete States: eg IdleState, ItemSelectedStae


class IdleState;


class ItemSelectedState;


class HasMoneyState;


class DispensingState;


class IdleState: public MachineState{


    public:


    void selectItem(VendingMachine* context, string itemCode) override;


    void insertCoin(VendingMachine* context, double amount) override;


    void dispense(VendingMachine* context) override;


};


class ItemSelectedState: public MachineState{


    public:


    void selectItem(VendingMachine* context, string itemCode) override;


    void insertCoin(VendingMachine* context, double amount) override;


    void dispense(VendingMachine* context) override;


};


class HasMoneyState: public MachineState{


    public:


    void selectItem(VendingMachine* context, string itemCode) override;


    void insertCoin(VendingMachine* context, double amount) override;


    void dispense(VendingMachine* context) override;


};


class DispensingState: public MachineState{


    public:


    void selectItem(VendingMachine* context, string itemCode) override;


    void insertCoin(VendingMachine* context, double amount) override;


    void dispense(VendingMachine* context) override;


};



// Context: vendingMachine client interacts with it.


class VendingMachine{


    MachineState* currentState;


    string selectedItem;


    double insertedAmount;


    public:


    VendingMachine(): selectedItem(""), insertedAmount(0.0){ currentState = new IdleState(); }


    ~VendingMachine(){ delete currentState; }


    void setState(MachineState* newstate){ delete currentState; currentState = newstate; }


    void setSelectedItem(string itemCode){ selectedItem = itemCode; }


    void setInsertedAmount(double amount){ insertedAmount = amount; }


    string getSelectedItem(){ return selectedItem; }


    void reset(){ selectedItem = ""; insertedAmount = 0.0; setState(new IdleState()); }


    void selectItem(string itemCode){ currentState->selectItem(this, itemCode); }


    void insertCoin(double amount){ currentState->insertCoin(this, amount); }


    void dispenseItem(){ currentState->dispense(this); }


};


void IdleState::selectItem(VendingMachine* context, string itemCode){


    cout<<"Item selected: " << itemCode << endl;


    context->setSelectedItem(itemCode);


    context->setState(new ItemSelectedState());


}


void IdleState::insertCoin(VendingMachine* context, double amount){ cout<<"Please select Item First!" << endl; }


void IdleState::dispense(VendingMachine* context){ cout<<"No item selected, nothing to dispense!" << endl; }


void ItemSelectedState::selectItem(VendingMachine* context, string itemCode){ cout<<"Item already selected!" << endl; }


void ItemSelectedState::insertCoin(VendingMachine* context, double amount){


    cout<<"Inserting $" << amount << endl;


    context->setInsertedAmount(amount);


    context->setState(new HasMoneyState());


}


void ItemSelectedState::dispense(VendingMachine* context){ cout<<"Please insert coin first!" << endl; }


void HasMoneyState::selectItem(VendingMachine* context, string itemCode){ cout<<"Cannot change item after money has inserted!" << endl; }


void HasMoneyState::insertCoin(VendingMachine* context, double amount){ cout<<"Money already inserted!" << endl; }


void HasMoneyState::dispense(VendingMachine* context){


    cout<<"Dispensing!" << endl;


    context->setState(new DispensingState());


    cout<<"Item dispensed!" << endl;


    context->reset();


}


void DispensingState::selectItem(VendingMachine* context, string itemCode){ cout<<"Please wait! Item is being dispensed!" << endl; }


void DispensingState::insertCoin(VendingMachine* context, double amount){ cout<<"Please wait! Item is currently dispensing!" << endl; }


void DispensingState::dispense(VendingMachine* context){ cout<<"Already Dispensing! Please wait!" << endl; }




int main(){


    VendingMachine machine;


    cout<< "-----Transaction1----"  << endl;


    machine.insertCoin(1.0);


    machine.selectItem("A1");


    machine.insertCoin(2.0);


    machine.dispenseItem();


    cout<< "-----Transaction2----"  << endl;


    machine.selectItem("A4");


    machine.insertCoin(2.0);


    machine.dispenseItem();


    return 0;


}