


/*


Turns a request into a standalone object allowing you to parameterize actions, queue them, log them,


or support undoable operations all while decoupling the sender from the reciever.


USeful when:


        1. to Encapsulate operations as objects.


        2. to queue, delay or log operations.


        3. Support undo / redo operations.


Example: Smart Home COntroller


Smart Home hub controls various devices like lights, thermostats, and more. And the commands needs to be 


send to these devices.


Naive approach: One controller to Rule all the devices.


*/


#include <iostream>


#include <string>


#include <stack>


#include <algorithm>


using namespace std;


class Light{


public:


    void on(){


        cout<<"Lights are ON." << endl;


    }


    void off(){


        cout<<"Lights are OFF." << endl;


    }


};



class Thermostat{


    int temperature = 20;


    public:


        void setTemperature(int temp){


            cout<< "Thermostat set to "<< temp << "C." << endl;


             temperature = temp;


        }


        int getTemp() const{


            return temperature;


        }


       


};


class SmartHomeController{


    Light* light;


    Thermostat* thermostat;


    public:


        SmartHomeController(Light* l, Thermostat* t) : light(l), thermostat(t){}


        void turnOnLight(){light->on();}


        void turnOffLight(){light->off();}


        void setThermostatTemperature(int temp){thermostat->setTemperature(temp);}


};



// int main(){


//     Light light;


//     Thermostat thermo;


//     SmartHomeController controller(&light, &thermo);


//     controller.turnOnLight();


//     controller.setThermostatTemperature(20);


//     controller.turnOffLight();


//     return 0;


// }


// Problem with above approach: Tight Coupling, Poor Scalability, No Undo/Redo Support.


// Use Command Pattern: Encapsulation  of requests as objects and decoupling of invoker and reciever.



// Recievers: The object that performs command (light, thermostat defined above are recievers)


// Command Interface: Common interface that all commands should implement. execute()


class Command{


    public:


        virtual ~Command() {}


        virtual void execute() = 0;


        virtual void undo() = 0;


};


// Concrete Command: Implements Command, bridges gap between invoker and reciever.


class LightONCommand: public Command{


    Light* light;


    public:


    LightONCommand(Light* l): light(l){}


    void execute() override{


        light->on();


    }


    void undo() override{


        light->off();


    }


};


class LightOFFCommand: public Command{


    Light* light;


    public:


    LightOFFCommand(Light* l): light(l){}


    void execute() override{


        light->off();


    }


    void undo() override{


        light->on();


    }


};


class SetTemperatureCommand: public Command{


    Thermostat* t;


    int newTemp;


    int prevTemp;


    public:


    SetTemperatureCommand(Thermostat* t, int newTemp): t(t), newTemp(newTemp){


    }


    void execute() override{


        prevTemp = t->getTemp();


        t->setTemperature(newTemp);


    }


    void undo() override{


        t->setTemperature(prevTemp);


    }


};



// Invoker: Triggers command execution, it does not know what command does or which reciever is involved.


class RemoteControl{


    stack<Command*> history;


    public: 


        void executeCommand(Command* command){


            command->execute();


            history.push(command);


        }


        void undoLast(){


            if (history.empty()){


                cout<< "Nothing to undo"<< endl;


                return;


            }


            Command* last = history.top();


            history.pop();


            last->undo();


        }


};



int main(){


    Light l;


    Thermostat t;


    LightOFFCommand off(&l);


    LightONCommand on(&l);


    SetTemperatureCommand temp(&t, 25);


    RemoteControl control;


    control.executeCommand(&on);


    control.executeCommand(&temp);


    control.executeCommand(&off);


    control.undoLast();


    control.undoLast();


    control.undoLast();


    control.undoLast();


    return 0;


}