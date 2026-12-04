/*
  This is a header file for a Item class containing several different values
  
  Created by Matthew G

  Last Worked On: 12/3/26
*/
//Include header file
#include "Item.h"

//defines namespace
using namespace std;

//defines constructor, which creates a class object when description and names are passed to it
Item::Item(const char* name,const char* description, const char* printName){
  this->name = name;
  this->description = description;
  this->printName = printName;
}

//defines copy constructor (unnecessary), which also creates the class object but with another class passed in
Item::Item(const Item& source){
  this->name = source.name;
  this->description = source.description;
  this->printName = source.printName;
}

//defines overloaded assignment operator (unnecessary since using pointers), which makes = operator behave properly
Item& Item::operator=(const Item& source){
  if (this == &source){
    return *this;
  } else {
    this->name = source.name;
    this->description = source.description;
    this->printName = source.printName;
    return *this;
  }
}

//destructor, deletes all class data stored in the heap (unnecessary to define since class only has pointers)
Item::~Item(){}
