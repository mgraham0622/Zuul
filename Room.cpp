/*
  C++ file for Room class, defines what the class methods do.

  Created by Matthew G

  Last worked on: 11/13/26
 */

// imports necessary libraries
#include "Media.h"

// defines namespace
using namespace std;

// constructor, creates class object when description passed to it
Room::Room(const char* description){
  this->description = description
}

// copy constructor (unnecessary), also creates the class object but with another class passed in
Room::Room(const Room& source){
  this->description = source.description;
  this->locked = source.locked;
  this->lockMessage = source.lockMessage;
  this->unlockMessage = source.unlockMessage;
  this->key = source.key;
  this->hasInteractible = source.hasInteractible;
  this->items = source.items;
  this->exits = source.exits;
  this->interactibles = source.interactibles;
  this->commands = source.commands;
}

// overloaded assignment operator (unnecessary since using class pointers), makes = operator behave properly
Room& Room::operator=(const Room& source){
  if (this == &source){
    return *this;
  } else {
    this->description = source.description;
    this->locked = source.locked;
    this->lockMessage = source.lockMessage;
    this->unlockMessage = source.unlockMessage;
    this->key = source.key;
    this->hasInteractible = source.hasInteractible;
    this->items = source.items;
    this->exits = source.exits;
    this->interactibles = source.interactibles;
    this->commands = source.commands;
  }
}

// destructor, deletes all class data stored in the heap (automaticalle generated, dosent even really need defining since all the room class stores is pointers, vectors, and standard variable types (no actual arrays)
Room::~Room(){}

// functions to add things to room

// defines function to lock a room
Room::lock(Item* key, const char* lockMessage, const char* unlockMessage){
  this->locked = true;
  this->key = key;
  this->lockMessage = lockMessage;
  this->unlockMessage = unlockMessage;
}

// defines function to add an item to a room
Room::addItem(Item* item){
  this->hasItem = true;
  this->items.push_back(item);
  cout << "You drop the " << item << endl;
}

// defines function to add an interactible to a room
Room::addInteractible(Interactible* interactible){
  this->hasInteractibles = true;
  this->interactibles.push_back(interactible);
}
