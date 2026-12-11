


// It is a behavioural Design Pattern that lets you define a family of algorithms, encapsulates eachone in its own classes and make them interchangebale at runtime.


// Instead of embedding multiple algos inside a single class with conditional logic, extract eag algo to its own strategy class.


/*


PROBLEM: Shipping Cost Calculation: Various ways to calculate cost of shipping accordingto business rule:


1. Flate Rate: Fixed weight regardless of distance and weight.


2. Weight-Based: COst increases with weight.


3. Distance Based: Diff cost for diff delievery zones.


4. Express Delievery: Premium Pricing for faster service.


5. Third Party APIs: Rates differ for dynamic carrier service.


*/


// Naive method:


#include <iostream>


#include <string>


#include <exception>



class ShippingCostCalculatorNaive{


    public:


        double calculateCost(const Order &order, const string &strategyType){


            double cost = 0.0;


            if(strategyType=="FLAT_RATE"){


                cout << "Calculating with Flat Rate strategy." << endl;


                cost = 10.0;


            }


            else if(strategyType=="WEIGHT_BASED"){


                cout << "Calculating with Weight Based strategy." << endl;


                cost = order.getTotalWeight() * 2.5;


            }


            else if(strategyType=="DISTANCE_BASED"){


                cout << "Calculating with Distance Based strategy." << endl;


                if (order.getDestinationZone() == "ZoneA") {


                    cost = 5.0;


                } else if (order.getDestinationZone() == "ZoneB") {


                    cost = 12.0;


                } else {


                    cost = 20.0; // fallback


                }


            }


             else if(strategyType=="THIRD_PARTY_API"){


                cout << "Calculating with Third-Party API strategy." << endl;


                 cost = 7.5 + (order.getOrderValue() * 0.02);


            }


            else {


                throw invalid_argument("Unknown shipping strategy: " + strategyType);


            }


            cout << "Calculated Shipping Cost: $" << cost << endl;


            return cost;


        }


};


void eCommAppV1(){


    ShippingCostCalculatorNaive naiveCalc;


    Order order1;


    cout << "--- Order 1 ---" << endl;


    naiveCalc.calculateCost(order1, "FLAT_RATE");


    naiveCalc.calculateCost(order1, "WEIGHT_BASED");


    naiveCalc.calculateCost(order1, "DISTANCE_BASED");


    naiveCalc.calculateCost(order1, "THIRD_PARTY_API");


    


}


int main(){


    cout << "=== Naive Approach ===" << endl;


    ecommerceAppV1();


    return 0;


}


// This approach violates OCP, leads to code duplication, if else is not a good design practice, low cohesion.


// SO use startegy pattern, encapsulates algorithms and runtime interchangability.


// Strategy Interface


class ShippingStrategy{            


    public:


         virtual double calcCost(const Order &order) = 0;


         virtual ~ShippingStrategy() = default;


};



// Concrete Strategies


class FlatRateShipping : public ShippingStrategy{


    double rate;


    public:
    
        FlatRateShipping(double rate): rate(rate){}


        double calcCost(Order order) override {


            cout << "Calculating cost with Flat rate Shipping Strategy." << endl;


            return rate;


        }


};


class WeightBasedShipping : public ShippingStrategy{


    double ratePerKg;


    public:


        WeightBasedShipping(double ratePerKg) : ratePerKg(ratePerKg){}


        double calcCost(const Order &order) override {


             cout << "Calculating cost with Weight-Based Shipping Strategy." << endl;


            return order.getTotalWeight()*ratePerKg;


        }


};


class DistBasedShipping : public ShippingStrategy{


    double ratePerKg;


    public:


        DistBasedShipping(double ratePerKg) : ratePerKg(ratePerKg){}


        double calcCost(Order order) override {


            cout << "Calculating cost with Distance-Based Shipping Strategy." << endl;


            if (order.getDestinationZone() =='ZoneA') return ratePerKg*5.0;


            else if (order.getDestinationZone() =='ZoneB') return ratePerKg*7.0;


            else return ratePerKg*10.0;


        }


};


class ThirdPartyShipping : public ShippingStrategy{


    double baseFee;


    double percentageFee;


    public:


    ThirdPartyShipping(double baseFee, double percentageFee) : baseFee(baseFee), percentageFee(percentageFee) {}


        double calcCost(const Order &order) override {


            cout<< "Calculating Shipping Cost with Third-Party App" << endl;


            return baseFee + (order.getOrderValue()*percentageFee);


        }


};


// Context Class


class ShippingCostService{


    ShippingStrategy *pStrategy;


    public:


        ShippingCostService(ShippingStrategy *s) : pStrategy(s) {}


        void setStrategy(ShippingStrategy *s){


            cout<< "Shipping Cost Service : Strategy Changed" << endl;


            pStrategy = s;


        }


        double calculateShippingCost(const Order &order){


            if (pStrategy == nullptr ){


                throw invalid_argument ("Invalid SHipping Strategy");


            }


            double cost = pStrategy->calcCost(order);


            cout <<"ShippingCostService: Final Cost Calculated is: " << cost << endl;


            return cost;


        }


};


// Client Code


int  main(){


    Order order1;


    FlatRateShipping fR(3.0);


    DistBasedShipping dB(5.0);


    WeightBasedShipping wB(2.5);


    ThirdPartyShipping tP(7.5,0.02);



    ShippingCostService cS(&fR);


    cout<< "------Order 1: Using Flat Rate Shipping Strategy (initial) -----" <<  endl;


    cS.calculateShippingCost(order1);


    cout<< "------Order 1: Strategy Chnaged to Distance Based Shipping Strategy--------" <<  endl;


    cS.setStrategy(&dB);


    cS.calculateShippingCost(order1);


    cout<< "------Order 1: Strategy Chnaged to Weight Based Shipping Strategy--------" <<  endl;


    cS.setStrategy(&wB);


    cS.calculateShippingCost(order1);


    cout<< "------Order 1: Strategy Chnaged to Third Party Based Shipping Strategy--------" <<  endl;


    cS.setStrategy(&tP);


    cS.calculateShippingCost(order1);



    return 0;


}

