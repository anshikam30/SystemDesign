
#include <iostream>

// 1. Single Responsibility Principle : A class should have a single responsibility.

// Bad design
class File{
    public:
    void save();
    void sendEmail();
    void generate();

};

// Good Design
class FileSaver{};
class FileMailer{};
class FileGenerator{};


// 2. Open Closed Principle : A class should be opened for Extension but closed for modification.

// Bad Design
class TaxCalculator{

    public:
    long long amountAfterTax(long long amount, std::string region )  {

        if (region == "India")
        return (amount + 0.18*(amount));

        else if (region=="US")
        return (amount + 0.20*(amount));

        else return 0.0;
        // If any more regions have to be added we will have to modify the code and maybe add changes ot other part of code.
    }

};

// Good Design
class TaxCalculator{

    public:
    virtual long long amountAfterTax(long long amount) = 0;
    virtual ~TaxCalculator() = default;
};

class IndianTax : public TaxCalculator{

    public:
    long long amountAfterTax(long long amount) override {

        return (amount + 0.18*(amount));
    }

};
class USTax : public TaxCalculator{

    public:
    long long amountAfterTax(long long amount) override {

        return (amount + 0.20*(amount));
    }

};

// 3. Liskov Substitution Principle : Subclasses should be able to substitute the base classes without modifying the correctness of program.

int main(){

    // TaxCalculator amnt = new TaxCalculator(); /*Valid  but not correct since we can't instatiate an interface as it just provides a blue print.*/

    IndianTax* amnt2 = new IndianTax(); /* Valid*/

    TaxCalculator* amnt3 = new IndianTax(); /* should be possible without affecting the correctness of program.*/
}

// 4. Interface Segregation Principle : Do not force interfaces to implement the method subclasses won't use. Instead break the logic to multiple interfaces. 

// Bad Design
class Machine{

    public:
    virtual void print() = 0;
    virtual void fax() = 0;
    virtual void scan()= 0;
    virtual ~Machine() = default;
};

class SimplePrinter: public Machine{

    public :
    void print() override{
        std::cout<<"Simple Printer"<< std::endl;
    }
    // Unnecessary implementing these fucntions;
    void scan() override{
        std::cout<<"Not Supported"<< std::endl;
    }
    void fax() override{
        std::cout<<"Not supported"<< std::endl;
    }
}

// Good Design

class Print{
    public:
    virtual void print() = 0;
    virtual ~Print() = default;
};
class Scan{
    public:
    virtual void scan() = 0;
    virtual ~Scan() = default;
};
class Fax{
    public:
    virtual void fax() = 0;
    virtual ~Fax() = default;
};

class SimplePrinter: public Print{
    public:
    void print() override{
        std::cout<<"Simple Printer"<< std::endl;
    }
};
class ScanningPrinter: public Print, public Scan{
    public:
    void print() override{
        std::cout<<" Printer"<< std::endl;
    }
    void scan() override{
        std::cout<<" Scanner"<< std::endl;
    }
};


/*
5. Dependency Inversion Principle : Higher level modules should not depend on lower level modules, both should depend on abstractions.
*/

// Bad Design

class MySQLDatabase{

    public:
    void save(){
        std::cout<<"Saving to SQL DB"<<std::endl;
    }

};

class UserService{

    MySQLDatabase sqldb; /* tightly coupled , whta if we want to use another database?*/
    public:
    void create_user(){
        sqldb.save();
    }
}


// GoodDesign

class Database {

    public:
    virtual void save() = 0;
    virtual ~Database() = default;

};
class MySQLDatabase: public Database{

    public:
    void save() override{
        std::cout<<"Saving to SQL DB"<<std::endl;
    }

};
class MongoDB{

    public:
    void save() override{
        std::cout<<"Saving to Mongo DB"<<std::endl;
    }

};

class UserService{

    Database db; /* loosely coupled now */
    public:
    UserService(Database db): db(db){}
    void create_user(){
        db.save();
    }
}