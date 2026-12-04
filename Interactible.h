#ifndef INTERACTIBLE_HEADER
#define INTERACTIBLE_HEADER

/*
  This is a header file for a Interactible class containing several different values

  Created by Matthew G

  Last Worked On: 12/3/26
*/

// main class definition
class Interactible{
public:
  // public variables and their default values
  const char* description = nullptr;
  const char* name = nullptr;
  const char* printName = nullptr;

  // public methods

  // constructor, creates class object when description and names passed to it
  Interactible(const char* name,const char* description, const char* printName);

  // copy constructor (unnecessary), also creates the class object but with another class passed in
  Interactible(const Interactible& source);

  // overloaded assignment operator (unnecessary since using class object pointers), makes = operator behave properly
  Interactible& operator=(const Interactible& source);

  // destructor, deletes all class data stored in the heap
  ~Interactible();
};

#endif
