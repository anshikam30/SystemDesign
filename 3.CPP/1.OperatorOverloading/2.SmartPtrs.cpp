

#include "main.h"
#include <iostream>
#include "1.BAsics.cpp"

void CreateInteger(){
    Integer *obj = new Integer();
    obj->set_value(29);
    std::cout<<obj->get_value()<<std::endl;
}
int main(){

    CreateInteger();

    return  0;
}