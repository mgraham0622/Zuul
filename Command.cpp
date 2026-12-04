
/*
  C++ file for Command class, defines what the class methods do
  
  Created by Matthew G

  Last Worked On: 12/3/26
*/
//Include header file
#include "Command.h"
  
//defines namespace
using namespace std;

//define public methods

//defines constructor, which creates a class object when description and name, and second parameter type are passed to it
Command::Command(const char* name,int parameterType, const char* printName){
  this->name = name;
  this->parameterType = parameterType;
  this->printName = printName;
}

    
//defines copy constructor (unnecessary), which also creates the class object but with another class passed in
Command::Command(const Command& source){
  this->name = source.name;
  this->parameterType = source.parameterType;
  this->printName = source.printName;
}

//defines overloaded assignment operator (unnecessary since using pointers), which makes = operator behave properly
Command& Command::operator=(const Command& source){
  if (this == &source){
    return *this;
  } else {
    this->name = source.name;
    this->parameterType = source.parameterType;
    this->printName = source.printName;
    return *this;
  }
}

//destructor, deletes all class data stored in the heap (unnecessary to define since class only has pointers and ints)
Command::~Command(){}

// returns what class type the command accepts
int Command::returnParameterType(){
  return parameterType;
}
