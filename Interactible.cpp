/*
  This is a header file for a Interactible class containing several different values

  Created by Matthew G

  Last Worked On: 12/3/26
*/

//Include header file
#include "Interactible.h"

//defines namespace
using namespace std;

//defines constructor, which creates a class object when description and names are passed to it
Interactible::Interactible(const char* name,const char* description, const char* printName){
  this->name = name;
  this->description = description;
  this->printName = printName;
}

//defines copy constructor (unnecessary), which also creates the class object but with another class passed in
Interactible::Interactible(const Interactible& source){
  this->name = source.name;
  this->description = source.description;
  this->printName = source.printName;
}

//defines overloaded assignment operator (unnecessary since using pointers), which makes = operator behave properly
Interactible& Interactible::operator=(const Interactible& source){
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
Interactible::~Interactible(){}
