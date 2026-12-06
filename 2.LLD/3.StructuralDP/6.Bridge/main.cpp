#include <iostream>
#include <string>

using namespace std;

/* This pattern lets you decouple an abstraction from its implementation, allowing two to vary independently.

Useful when there are classes that can be extended in multiple orthogonal dimensions and we want to avoid deep
inheritance.

Eg: Remote types (basic and advanced) for various devices (radio and TV). 

*/

// NAively We will have to define 2*2=4 combinations of each remote working with each deivce.

class DeviceRemote{


};

class BasicTV : public DeviceRemote{

};
class AdvTV : public DeviceRemote{

};
class BasicRadio : public DeviceRemote{

};
class AdvRadio : public DeviceRemote{

};

// Above code is not extensibel and very redundant if more devices are added and remotes are as is.
// Poor maintainability and readability.

// Use Bridge Pattern!

// Implementor
class Device{
    public:
        virtual bool isEnabled() = 0;
        virtual void enable()= 0;
        virtual void disable() = 0;
        virtual void setVolume(int volume) = 0;
        virtual int getVolume() = 0;
        virtual ~Device() = default;
};


// ConcreteImplementor : TV
class TV : public Device{

    bool enabled = false;
    int volume = 30;
    public:
        bool isEnabled() override{ return enabled;}

        void enable() override{
            enabled = true;
            cout<< "TV turned ON." << endl;
        }

        void disable() override{
            enabled = false;
            cout<< "TV turned OFF." << endl;
        }

        int getVolume() override{
            return volume;
        }

        void setVolume(int vol) override{
            volume = max(0,min(100,vol));
            cout<< "TV volume set to "<< volume<<endl;
        }

};

class Radio : public Device{

    bool enabled = false;
    int volume = 20;
    public:
        bool isEnabled() override{ return enabled ;}

        void enable() override{
            enabled = true;
            cout<< "Radio turned ON." << endl;
        }

        void disable() override{
            enabled = false;
            cout<< "Radio turned OFF." << endl;
        }

        int getVolume() override{
            return volume;
        }

        void setVolume(int vol) override{
            volume = max(0,min(100,vol));
            cout<< "Radio volume set to "<< volume<<endl;
        }


};


// Abstarction

class Remote{

protected:
    Device* device;

public:
    Remote(Device *device):device(device){}
    virtual ~Remote() = default;

    void togglePower(){
        if(device->isEnabled()){
            device->disable();
        }
        else device->enable();
    }

    void volumeUP(){
        device->setVolume(device->getVolume()+10);
    }
    void volumeDown(){
        device->setVolume(device->getVolume()-10);
    }
};

// Refined Abstractions
class BasicRemote : public Remote{
    public:
        BasicRemote(Device *device) : Remote(device){}
};

class AdvancedRemote : public Remote{

    public:
        AdvancedRemote(Device* device): Remote(device){}

        void mute(){
            device->setVolume(0);
            cout<< "Advanced Remote muted device " << endl;
        }
};


int main(){

    cout<< "---Basic Remote with TV------" <<endl;

    TV tv;
    BasicRemote basicTV(&tv);
    basicTV.togglePower();
    basicTV.volumeUP();
    basicTV.volumeUP();
    basicTV.volumeDown();
    basicTV.togglePower();


    cout<< "---Advanced Remote with TV------"<<endl;

    AdvancedRemote advTV(&tv);
    advTV.togglePower();
    advTV.volumeUP();
    advTV.volumeUP();
    advTV.volumeDown();
    advTV.togglePower();



    cout<< "---Basic Remote with Radio------"<<endl;

    Radio  radio;
    BasicRemote basicRadio(&radio);
    basicRadio.togglePower();
    basicRadio.volumeUP();
    basicRadio.volumeUP();
    basicRadio.volumeDown();
    basicRadio.togglePower();


    cout<< "---Advanced Remote with Radio------"<<endl;
    AdvancedRemote advRadio(&radio);
    advRadio.togglePower();
    advRadio.volumeUP();
    advRadio.volumeUP();
    advRadio.volumeDown();
    advRadio.togglePower();


    return 0;
}