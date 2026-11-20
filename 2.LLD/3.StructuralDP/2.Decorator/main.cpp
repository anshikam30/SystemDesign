

// Used when we want to add additional behaviour to existing methods at runtime.
// This pattern allows us to add additional behaviour dynamically withotu modifying their underlying code.


// Problem : If we want the text to be bold, italic, underline  then at compile time we will have to define 2^3 = 8-1=7 concrete classes to base inteface of plain text.

// /If the formatting params increase then more number would have to be defined. Code Overhead and complexity. So, use decorator patter.


#include<iostream>
#include<string>


using namespace std;
// Component 
class TextView{

    public:
    virtual void render() = 0;
    virtual ~TextView()= default;

};


// Concrete Component: The underline behaviour followed by all concrete classes.
class PlainText: public TextView{
    string text;
    public:
    PlainText(string text) : text(move(text)) {}
        void render() override {
            cout << text ;
        }
};


// Decorator: ABstract class 
class TextDecorator: public TextView{

    
    public:
    TextView* inner;
        TextDecorator(TextView* inner) : inner(inner){}
};

// Concrete Decorators
class BoldDecorator: public TextDecorator{
    public:
        BoldDecorator(TextView *inner ): TextDecorator(inner){} 
        void render() override{
            cout<< "<b>";
            inner->render();
            cout<< "</b>";
        }
        

};
class ItalicDecorator: public TextDecorator{
    public:
        ItalicDecorator(TextView *inner ): TextDecorator(inner){} 
        void render() override{
            cout<< "<i>";
            inner->render();
            cout<< "</i>";
        }
         

};
class UnderlineDecorator: public TextDecorator{
    public:
        UnderlineDecorator(TextView *inner ): TextDecorator(inner){} 
        void render() override{
            cout<< "<u>";
            inner->render();
            cout<< "</u>";
        }
};


int main(){

    PlainText text("My name is Anshika Modi");

    cout << "------Plain Text -----\n";
    text.render();
    cout << endl;

    cout << "------Bold Text -----\n";
    BoldDecorator bold(&text);
    bold.render();
    cout << endl;

    cout << "------Italic+underline Text -----\n";
    ItalicDecorator italic(&text);
    UnderlineDecorator italicUnderline(&italic);
    italicUnderline.render();
    cout << endl;


    cout << "------Bold+Italic+Undeline Text -----\n";
    BoldDecorator boldItalicUnderline(&italicUnderline);
    boldItalicUnderline.render();
    cout << endl;


}