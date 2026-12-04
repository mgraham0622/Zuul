
/*
  C++ file for Command class, defines what the class methods do
  
  Created by Matthew G

  Last Worked On: 12/3/26
*/
// include necessary libraries

  
//define public methods

//defines constructor, which creates a class object when description and names are passed to it
Room::Command(const char* name,int parameterType, const char* printName){
  this->name = name;
  this->parameterType = parameterType;
  this->printName = printName;
}

    
//defines copy constructor (unnecessary), which also creates the class object but with another class passed in
Room::Command(const Command& source){
  this->name = source.name;
  this->parameterType = source.parameterType;
  this->printName = source.printName;
}

//defines overloaded assignment operator (unnecessary since using pointers), which makes = operator behave properly
Command& Room::operator=(const Command& source){
  if (this == &source){
    return *this;
  } else {
    this->name = name;
    this->parameterType = parameterType;
    this->printName = printName;
  }
}

//destructor, deletes all class data stored in the heap (unnecessary to define since class only has pointers and ints)
Room::~Command(){}

// returns what class type the command accepts
Room::returnParameterType(){
  return parameterTypel
}

#endif
