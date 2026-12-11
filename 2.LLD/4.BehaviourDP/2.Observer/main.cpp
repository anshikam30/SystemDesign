
#include <iostream>


#include <string>


#include <algorithm>


#include <vector>


using namespace std;


/*


A behavioural design pattern that defines one to many mapping (dependency) between objects so that when one object


changes its state, all the other dependent objects (observers) are notiffied and updated. 


Useful when:


        1. multiple components have to react to a change of one central component.


        2. Dynamic , even druven communication is needed.


Example: Broadcasting fitness data.


Tracker Device tracks continuous real time fitness data in FitnessData Object, now multiple components like 


LiveDisplay, Logger, Notifier have to react to changes in this object.


*/


// Naive Aprroach: FitnessData Object notifies each of the other component on update i.e 


// holds and manages reference to these other components.


class LiveActivityDisplayNaive{


    public:


            void showStats(int , int , int){


            }


};


class ProgressLoggerNaive{


public: 


    void logDataPoint(int , int, int){


    }


};


class NotificationServiceNaive{


    public:


        void checkAndNotify(int steps){



        }


        void resetDailyNotifications(){


        }


};


class FitnessDataNaive{


    int steps, activeMinutes, calories;


    LiveActivityDisplayNaive liveDisplay;


    ProgressLoggerNaive logger;


    NotificationServiceNaive notificationService;


    public:


            FitnessDataNaive(): steps(0), activeMinutes(0), calories(0) {}


            void newFitnesssDataPushed(int newSteps, int newActiveMinutes, int newCalories){


                steps = newSteps;


                calories = newCalories;


                activeMinutes =newActiveMinutes;


                cout << "\nFitnessDataNaive: New Data received - Steps: " << newSteps << ", Active Minutes: "


                << newActiveMinutes << ", Calories: " << newCalories << endl;


                liveDisplay.showStats(steps, activeMinutes, calories);


                logger.logDataPoint(steps,activeMinutes, calories);


                notificationService.checkAndNotify(steps);


            }


            void dailyReset(){


                notificationService.resetDailyNotifications();


                cout<< "FitnessDataNaive: Daily Data Reset" << endl;


                newFitnesssDataPushed(0,0,0);


            }


};


// int main(){


//     FitnessDataNaive fitnessData;


//     fitnessData.newFitnesssDataPushed(500,5,20);


//     fitnessData.newFitnesssDataPushed(9000,68,350);


//     fitnessData.newFitnesssDataPushed(10040,100,1000);


//     fitnessData.dailyReset();


// }


// Problems with above approach: Tight Coupling, Violates OCP, scalability bottlenecks.



// Use Observer Pattern!


// Have an interface that registers class as an observer i.e Observer interface, it has update method that


// subject calls whenever it updates.


class FitnessData;


class FitnessDataObserver{


    public:


        virtual ~FitnessDataObserver() = default;


        virtual void update(FitnessData *data) = 0;


};



// Subject Interface: It manages observers: registering, removing and notifying


class FitnessDataSubject{


    public:


        virtual ~FitnessDataSubject(){}


        virtual void registerObserver(FitnessDataObserver *observer) = 0;


        virtual void removeObserver(FitnessDataObserver *observer) = 0;


        virtual void notifyObservers() = 0;


};


// Concrete Subjects: Holds Actual subject and notifies observers when state changes.



class FitnessData: public FitnessDataSubject{


    int steps, activeMinutes, calories;


    vector<FitnessDataObserver*> observers;


    public:


    FitnessData(): steps(0), activeMinutes(0), calories(0){}


        void registerObserver(FitnessDataObserver *observer) override{


            observers.push_back(observer);


        }


        void removeObserver(FitnessDataObserver *observer) override {


            observers.erase(remove(observers.begin(), observers.end(),observer), observers.end());


        }


        void notifyObservers() override {


            for(FitnessDataObserver* obser:observers ){


                obser->update(this); 


            }


        }


         void newFitnesssDataPushed(int newSteps, int newActiveMinutes, int newCalories){


                steps = newSteps;


                calories = newCalories;


                activeMinutes =newActiveMinutes;


                cout << "\nFitnessData: New Data received - Steps: " << newSteps << ", Active Minutes: "


                << newActiveMinutes << ", Calories: " << newCalories << endl;


                notifyObservers();


            }


        void dailyReset(){


            cout<< "FitnessData: Daily Data Reset" << endl;


            newFitnesssDataPushed(0,0,0);


            notifyObservers();


        }


        int getSteps() const{ return steps;}


        int getActiveMinutes() const{ return activeMinutes;}


        int getCalories() const{ return calories;}



};



// Concrete Observers: Defines what happens when subject notifies.


class LiveActivityDisplay: public FitnessDataObserver{


    public:


        void update(FitnessData* data) override{


            cout<< "Live Display -> Steps: " << data->getSteps() << ", Active Minutes: "


                << data->getActiveMinutes() << ", Calories: " << data->getCalories() << endl;


        }


};


class ProgressLogger: public FitnessDataObserver{


    public:


        void update(FitnessData* data) override{


            cout<< "Progress Logger -> Steps: " << data->getSteps() << ", Active Minutes: "


                << data->getActiveMinutes() << ", Calories: " << data->getCalories() << endl;


        }


};


class NotificationService: public FitnessDataObserver{


    int stepGoal;


    bool goalReached;


    public:


        NotificationService(): stepGoal(10000), goalReached(0){}


        void update(FitnessData* data) override{


            if(data->getSteps() >= stepGoal && !goalReached){


                goalReached = 1;


                cout<< "Congratulations!!!! Goal reached!!! " << endl;


            }


           


        }


        void reset(){


            goalReached= 0;


        }


};



int main(){


    cout<<"\n--------Observer Pattern------"<< endl;


    FitnessData fitnessData;


    LiveActivityDisplay liveDisplay;


    ProgressLogger progressLogger;


    NotificationService notifyService;



    fitnessData.registerObserver(&liveDisplay);


    fitnessData.registerObserver(&progressLogger);


    fitnessData.registerObserver(&notifyService);



    fitnessData.newFitnesssDataPushed(500,5,20);


    fitnessData.newFitnesssDataPushed(9000,68,350);


    fitnessData.newFitnesssDataPushed(10040,100,1000);


    fitnessData.removeObserver(&progressLogger);


    notifyService.reset();


    fitnessData.dailyReset();


    return 0;


}

