#include <iostream>


#include <string>


#include <vector>


#include <algorithm>


using namespace std;


/*


This pattern lets us pass a single request along a chain of handlers, allowing each handle to


decide whether to pass the request to next handler or process it.


Useful when:


        1. A request must be handled by many of the possible handlers.


        2. You want to decouple the  request logic from handlers that process it.


Example: Handline HTTP request.


Each HTTP request coming from a web app has info about user, their role, how many requests they have 


made and some payload data. The request should pass through some steps:


- Authentication


- Authorization


- RateLimiting


- Data Validation


*/


// Naively: We can have if-else statement inside one class to implement the request logic 


class Request{


        public:


        string username;


        string role;


        int numReq;


        string payload;


        Request(string u, string r, int n, string d):


                        username(u),role(r),numReq(n),payload(d){}


                


};


class RequestHandler{


        bool authenticate(Request req){


                return !req.username.empty();


        }


        bool authorize(Request req){


                return req.role=="ADMIN";


        }


        bool rateLimit(Request req){


                return req.numReq<100;


        }


        bool validate(Request req){


                return !req.payload.empty();


        }


        public:


                void handle(Request req){


                        if(!authenticate(req)) {


                                cout<<"AUthentication failed!"<<endl;


                                return;


                        }


                        if(!authorize(req)) {


                                cout<<"Authorization failed!"<<endl;


                                return;


                        }


                        if(!rateLimit(req)) {


                                cout<<"Rate Limit Exceeded!"<<endl;


                                return;


                        }


                        if(!validate(req)) {


                                cout<<"Invalid Payload Data!"<<endl;


                                return;


                        }


                        cout<<"Request Passed All checks! Executing request!" << endl;


                }


};


// int main(){


//         Request req("Anshika", "ADMIN", 22, "Global Warming");


//         RequestHandler handler;


//         handler.handle(req);


//         return 0;


// }


// Problem with above approach: Violates OCP, poor separation of concerns.


// uSE COR Pattern! handle req and stop the chain OR pass it to next handler.


// Handler Abstract Class : Common interface for all the handlers in chain.


class Handler{


        protected:


        Handler * next;


        void forward(Request req){


                if(next!=nullptr)next->handle(req);


        }


        public:


        virtual void setNext(Handler* next) {


                this->next = next;


        }


        virtual void handle(Request req) =0;


        virtual ~Handler() = default;


};



// Concrete Handlers: Implements the individual handler, decides whether to process the request or pass it to next.



class AuthenticationHandler : public Handler{


        public:


        void handle(Request req) override{


                if(req.username.empty()) {


                        


                        cout<<"AuthenticationHandler: Authentication Failed!"<<endl;


                        return;


                }


                cout<<"AuthenticationHandler: Authentication successful!"<<endl;


                forward(req);


        }


};


class AuthorizationHandler : public Handler{


        public:


        void handle(Request req) override{


                if(req.role!="ADMIN") {


                        


                        cout<<"AuthorizationHandler: Authorization Failed!"<<endl;


                        return;


                }


                cout<<"AuthorizationHandler: Authorization successful!"<<endl;


                forward(req);


        }


};


class RateLimitHandler : public Handler{


        public:


        void handle(Request req) override{


                if(req.numReq>100) {


                        


                        cout<<"RateLimitHandler: Rate Limit Exceeded!"<<endl;


                        return;


                }


                cout<<"RateLimitHandler: Rate in Limit !"<<endl;


                forward(req);


        }


};


class DataValidationHandler : public Handler{


        public:


        void handle(Request req) override{


                if(req.payload.empty()) {


                        


                        cout<<"DataValidationHandler: Invalid Payload Data!"<<endl;


                        return;


                }


                cout<<"DataValidationHandler: Payload validated! !"<<endl;


                forward(req);


        }


};


class BusinessLogicHandler: public Handler{


        public:


        void handle(Request req) override{


                cout<< "BusinessLogicHandler: Processing Request..." << endl;


        }


};


// Client


int main(){


        Request req1("Anshika", "ADMIN", 22, "Global Warming");


        Request req2("Anshika", "ADMIN", 150, "Global Warming");


        Request req3("Anshika", "ADMIN", 22, "");


        Request req4("Anshika", "SWE", 20, "Global Warming");


        AuthenticationHandler authen;


        AuthorizationHandler author;


        RateLimitHandler ratel;


        DataValidationHandler valid;


        BusinessLogicHandler bus;


        authen.setNext(&author);


        author.setNext(&ratel);


        ratel.setNext(&valid);


        valid.setNext(&bus);


        authen.handle(req1);


        cout<< endl;


        authen.handle(req2);


        cout<<endl;


        authen.handle(req3);


        cout<<endl;


        authen.handle(req4);


        return 0;


}

