#ifndef COMMAND_HEADER
#define COMMAND_HEADER

/*
  This is a header file for a Command class containing several different values
  
  Created by Matthew G

  Last Worked On: 12/3/26
*/
// include necessary libraries


// main class definition
class Command{
public:
  // public variables and their default values
  int parameterType = -1;
  const char* name = nullptr;
  const char printName = nullptr;
  
  // public methods

  // constructor, creates class object when description and names passed to it
  Command(const char* name,int parameterType, const char* printName);
    
  // copy constructor (unnecessary), also creates the class object but with another class passed in
  Command(const Command& source);
  
  // overloaded assignment operator (unnecessary since using pointers), makes = operator behave properly
  Command& operator=(const Command& source);
  
  // destructor, deletes all class data stored in the heap
  ~Command();

  // returns what class type the command accepts
  int returnParameterType();
};

#endif
