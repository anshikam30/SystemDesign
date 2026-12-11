

#include <iostream>
#include <string>

using namespace std;

/* This pattern focuses on sharing common parts of object state across various objetcs
 to reduce memory usage and boost perfromance.

 useful when we want to create multiple similar objects but most of their data is common or repeated. So, storing
 all of them separately would lead to high memory consumption. 

 */

/*
Problem : Rendering Characters: To render character on screen, every char and puctuations needs to be aligned 
with various formatting details like font color, size, style, etc. and also their x,y coordinates.
*/

// Naive approach would be to create a separate full object for each character bunding all data together.

class CharacterGlyph{

    int x, y, font_size;
    string font_style, font_color;
    char symbol;

    public:
        CharacterGlyph(char symbol, int x, int y, int font_size, string font_style, string font_color):
            symbol(symbol), x(x), y(y), font_color(font_color), font_size(font_size), font_style(font_style)  {}

        void draw(){

            cout<< "Drawing '" << symbol << "' in " << font_style << ", size " << font_size << ", color " << font_color <<
            " at (" << x << "," << y << ")" << endl;
        }

};

// Doing the above approach by creating each object for every character for a large document will lead to a very
// high memory usage and performance bottleneck. Poor Scalability and no state separation. Duplicacy of code.

// Use FLYWEIGHT PATTERN! : Has Intrinsic state that is shared and immutable stored inside flyweight. 
// Extrinsic state is context dependent and uniques, stored outside flyweight

// SHare formatting properties as intrinsic state at instance level. and coordinates as extrinsic property.
// Divide each char into these two.


// FLyweight interface:
class CharFlyweight{

    public:
        virtual ~CharFlyweight() {}
        virtual void draw(int x ,int y) = 0;  /*Takes extrinsic args as params*/

};

class CharGlyph : public CharFlyweight{
    int font_size;
    string font_style, font_color;
    char symbol;

    public:
        CharGlyph(char symbol, int font_size, const string &font_style, const string &font_color):
            symbol(symbol), font_color(font_color), font_size(font_size), font_style(font_style)  {}
        void draw(int x, int y) override{

            cout<< "Drawing '" << symbol << "' in " << font_style << ", size " << font_size << ", color " << font_color <<
            " at (" << x << "," << y << ")" << endl;

        }

};

// Flyweight FActory

class CharFlyweightFactory {

    map<string, CharFlyweight*> flyweight_map;
    public: 
        
}




int main(){

    return 0;
}