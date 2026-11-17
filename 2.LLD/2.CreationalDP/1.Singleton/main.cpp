#include<iostream>
#include<mutex>
#include<thread>

// Used when we want to create only single instance of the class, like in DB instance, Logger, cache, thread pools, etc.

/*
Can be of two types:

1. Eager Loading: The instance is created at the time when class is loaded. Is thread safe but is 
                  not memory efficient as the instance will be created even if we do not neeed it.
*/ 



class EagerSingleton{

    static EagerSingleton *instance;
    EagerSingleton(){
        // constructor is private.
    }
    public:
        static EagerSingleton* get_instance(){
            return instance;
        }

};
EagerSingleton* EagerSingleton::instance = new EagerSingleton();

/*
2. Lazy Loading: The instance is created when it is needed. 
                  But is not thread safe as multiple threads can initialize and create multiple instances at the same time.
                  Can use mutual exclusion, double locking protocols to prevent race conditions.
                  Is memory efficient.

*/ 


// Naive Lazy Singleton Class. Not thread safe !
class LazySingleton{

    static LazySingleton *instance ;
    LazySingleton(){

    }
    public:

    static LazySingleton* get_instance(){
        if (instance == nullptr){
            instance = new LazySingleton();
        }
        return instance;
    }
};


// Thread safe singleton class using mutex. When ultiple threads wants to create the instance only one gets the locks and proceeds and 
// create instance and that is returned for all future threads.

class ThreadSafeLazySingleton{

    static ThreadSafeLazySingleton *instance ;
    static std::mutex lock;
    ThreadSafeLazySingleton(){

    }
    public:

    static ThreadSafeLazySingleton* get_instance(){
        std::lock_guard<std::mutex> guard(lock);
        if (instance == nullptr){
            instance = new ThreadSafeLazySingleton();
        }
        return instance;
    }
};

// Above approach is Correct approach but has more overhead. Every thread acquires lock even when the instance is created.
//  While teh lock is required only for 1st instance that will create the objetc. So, use double locking.
class DoubleCheckLazySingleton{

    static DoubleCheckLazySingleton *instance ;
    static std::mutex lock;
    DoubleCheckLazySingleton(){

    }
    public:

    static DoubleCheckLazySingleton* get_instance(){
        if (instance == nullptr){
            std::lock_guard<std::mutex> guard(lock);
            if (instance==nullptr)
            instance = new DoubleCheckLazySingleton();
        }
        return instance;
    }
};

// Use Meyer's Initialization (For CPP) : Have static Local variable that is initialized lazily.
// CPP 11 insured that this is thread safe, lazily allocated and does not require explicit locking or volatile keywords.

class Singleton{

    Singleton(){}
    public: 
        Singleton(const Singleton&) = delete;
        Singleton & operator =(const Singleton &) = delete;
        static Singleton &get_instance(){

            static Singleton instance; 
            /* If multiple threads try to initalize teh same static local variable concurrently, only one gets it initialize */
            // Compiler level synchronzation is done.
            return instance;

        }

};

int main(){

    return 0;
}