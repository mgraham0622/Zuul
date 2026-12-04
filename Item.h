#ifndef ITEM_HEADER
#define ITEM_HEADER

/*
  This is a header file for a Item class containing several different values
  
  Created by Matthew G

  Last Worked On: 12/3/26
*/

// main class definition
class Item{
public:
  // public variables and their default values
  const char* description = nullptr;
  const char* name = nullptr;
  const char* printName = nullptr;
  
  // public methods

  // constructor, creates class object when description and names passed to it
  Item(const char* name,const char* description, const char* printName);
    
  // copy constructor (unnecessary), also creates the class object but with another class passed in
  Item(const Item& source);
  
  // overloaded assignment operator (unnecessary since using class object pointers), makes = operator behave properly
  Item& operator=(const Item& source);
  
  // destructor, deletes all class data stored in the heap
  ~Item();
};

#endif
