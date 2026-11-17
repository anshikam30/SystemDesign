
#include "main.h"
#include <iostream>
Integer::Integer(){
    ptr = new int(0);
}
Integer::Integer(int value){
    ptr = new int(value);
}

Integer::Integer(const Integer &p){
    ptr = new int(*p.ptr);
}

int Integer::get_value(){
    return *ptr;
}

void Integer::set_value(int value){
    *ptr = value;
}
Integer Integer::operator +(const Integer &a) const{
    // One argument is passed by this pointer.

    Integer temp  ;
    *temp.ptr = *a.ptr + *ptr;
    return temp;
}
Integer Integer::operator -(const Integer &a) const{
    // One argument is passed by this pointer.

    Integer temp  ;
    *temp.ptr = *ptr - *a.ptr;
    return temp;
}
Integer Integer::operator *(const Integer &a) const{
    // One argument is passed by this pointer.

    Integer temp  ;
    *temp.ptr = *a.ptr * *ptr;
    return temp;
}
Integer Integer::operator /(const Integer &a) const{
    // One argument is passed by this pointer.

    Integer temp  ;
    *temp.ptr = *ptr / *a.ptr;
    return temp;
}

Integer::~Integer(){
    delete ptr;
}

void CreateInteger(){
    Integer *obj = new Integer();
    obj->set_value(29);
    std::cout<<obj->get_value()<<std::endl;
}
int main()
    {
    Integer a(1), b(4);
    Integer sum = a+b;
    // What it does under the hood is : calls a.operator+(b)
    Integer diff = b-a;
    Integer mult = b*a;
    Integer div= b/a;
    
    std::cout<<sum.get_value()<< std::endl;
    std::cout<<diff.get_value()<< std::endl;
    std::cout<<mult.get_value()<< std::endl;
    std::cout<<div.get_value()<< std::endl;
    return 0;
    }
