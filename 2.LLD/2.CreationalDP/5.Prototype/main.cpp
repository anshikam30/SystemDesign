

// Used when copying of the object and resources is complicated and we need to frequently copy the current objects state.
// Define .cloneable() or copy() in the class to copy the object easily. Let The object clone itself. [Deep Copy]


// Problem: Spawning Enemies in a Game

/*

Enemies appear frequently in the shooting game (copy them).
Basic Enemy:  Low health, slow speed. Used in early levels.
ArmoredEnemy:  High health, medium speed. Harder to defeat, appears later.
FlyingEnemy: Medium health, fast speed. Harder to hit, used for surprise attacks.

They require frequent creation of enemies (hundreds), why create from scratch when we can copy the existing ones? 
*/

#include <iostream>
#include <string>
#include <vector>
using namespace std;
class EnemyPrototype{

    public:
    virtual EnemyPrototype* clone() const =0;
    virtual ~EnemyPrototype() = default;


};
class Enemy : public EnemyPrototype{

    private:
    string type;
    int health;
    double speed ;
    bool armored;
    string weapon;
    vector<string> inventory;

    public:
    Enemy(string type,int health, double speed,bool armored, string weapon, vector<string> inventory)
            : type(move(type)), health(health), speed(speed), armored(armored), weapon(move(weapon)), inventory(move(inventory)){}

    Enemy* clone() const override {
        return new Enemy(type, health, speed, armored, weapon, inventory);
    } /*Shallow Clone*/
    // If any field is reference based, then use move operation (do deep cloning.)

    void setHealth(int health){
        this->health = health;
    }
    void addItem(const string &item){
        inventory.push_back(item);
    }
    void printStats() {
       cout << type << " [Health: " << health 
            << ", Speed: " << speed 
            << ", Armored: " << (armored ? "true" : "false")
            << ", Weapon: " << weapon 
            << ", Inventory: [";
        for (size_t i = 0; i < inventory.size(); i++) {
            if (i > 0) cout << ", ";
            cout << inventory[i];
        }
           cout << "]]" << endl;
   }
    
};

int main(){

    return 0;
}