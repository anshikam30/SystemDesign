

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

class ShippingCostInterface{
    public:
    
};