#ifndef ROOM_HEADER
#define ROOM_HEADER

/*
  This is a header file for a Room class containing several different variables
  
  Created by Matthew G

  Last Worked On: 12/3/26
*/

// imports libraries needed
#include <map>
#include <vector>

// forward class declarations so it dosent throw an error
class Item;
class Interactible;
class Command;

// main class definition
class Room{
public:
  // public variables and their default values
  const char* description = nullptr;
  bool locked = false;
  const char* lockMessage = nullptr;
  const char* unlockMessage = nullptr;
  Item* key = nullptr;
  bool hasInteractible = false;
  std::vector<Item*> items = {};
  std::map<char*, Room*> exits= {};
  std::vector<Interactible*> interactibles = {};
  std::vector<Command*> commands = {};
  
  // public methods

  // constructor, creates class object when description passed to it
  Room(const char* description); 
  
  // copy constructor (unnecessary), also creates the class object but with another class passed in
  Room(const Room& source);
  
  // overloaded assignment operator (unnecessary since using class object pointers), makes = operator behave properly
  Room& operator=(const Room& source);
  
  // destructor, deletes all class data stored in the heap
  ~Room();

  // functions to add things to room

  // function to lock a room
  void lock(Item* key, const char* lockMessage, const char* unlockMessage);

  //function to add an item to a room
  void addItem(Item* item);

  //function to add an interactible to a room
  void addInteractible(Interactible* interactible);
  
};

#endif
