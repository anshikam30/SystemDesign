

#include<iostream>
#include<vector>
#include<string>
#include<algorithm>

using namespace std;

// Make an organizational hierarchy: EMployee(Leaf) and Manager (composite) managing employees, both sharing an organizatonal component


class OrganizationalComponent{

    public:
        virtual int getSalary() = 0;
        virtual int getHeadCount()= 0;
        virtual void printHierarchy(string indent)= 0;
        virtual ~OrganizationalComponent() = default;
};

class Employee: public OrganizationalComponent{
    string name;
    string title;
    int salary;
    public:
        Employee(string name, string title , int salary): name(name), title(title), salary(salary){}
        int getSalary() override{
            return salary;
        }
        int getHeadCount() override{
            return 1;
        }
        void printHierarchy(string indent) override{
            cout << indent << "-" << name << "(" << title << ", $" << salary << ")" << endl; 
        }
};
class Manager: public OrganizationalComponent{
    string name;
    string title;
    int salary;
    vector<OrganizationalComponent*> members;
    public:
        Manager(string name, string title, int salary): name(name),title(title),salary(salary){}

        void addMember(OrganizationalComponent* mem){
            members.push_back(mem);
        }
        void removeMember(OrganizationalComponent* mem){
            members.erase(
                remove(members.begin(), members.end(), mem), members.end()
            );
        }
        int getSalary() override{
            int sal = salary;
            for(OrganizationalComponent *mem: members){
                sal+= mem->getSalary();
            };
            return sal;
        }
        int getHeadCount() override{
            int cnt = 1;
            for(OrganizationalComponent *mem: members){
                cnt+= mem->getHeadCount();
            };
            return cnt;
        }
        void printHierarchy(string indent) override{
            cout << indent << "+ " << name << " (" << title << ", $" << salary << ")" << endl;
            for(OrganizationalComponent *mem: members){
                 mem->printHierarchy(indent + " ");
            };
        }
};

int main(){

    Employee e1("Anshika", "Engineer", 1000);
    Employee e2("Aayush", "Lead Engineer", 10000);

    Manager manager("Maneesh", "Staff Engineer", 50000);
    manager.addMember(&e1);
    manager.addMember(&e2);

    manager.printHierarchy("");

    
    manager.getHeadCount();
    manager.getSalary();
    return 0;
}
