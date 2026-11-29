/*
  This is a text game where you try to escape a ship on a collision course
  
  Created By: Matthew Graham
  
  Last Worked On: 11/16/26
*/

#include <type_traits>
#include <cstring>
#include "Command.h"

template <typename object>;

bool isValid(const char* input,const vector<object*> &valid, object* &output){
  bool returnValue = false;
  if constexpr(is_same_v<object,char>){
    // check if char arrays is valid
    for (auto it = valid.begin(); it != valid.end(); it++){
      if(strcmp(*it,input) == 0){
	returnValue = true;
	output = *it;
      }
    }
  } else {
    for (auto it = valid.begin(); it != valid.end(); it++){
      if(strcmp((*it)->name,input) == 0){
	returnValue = true;
	output = *it;
      }
    }
  }
  return returnValue;
}

// function to get two word commands
// take in 2 carrays and vector of command pointers commands
void getCommand(char first[81],char second[81], const vector<Command*> &commands, const vector<char*> &directions, const vector<Item*> &items, const vector<Interaction*> &interactions){
  bool noCommand = true;
  char prompt[24] = "What do you want to do?";
  char what[7] = " What?";
  char invalid[25] = " is not a valid command.";
  Command* command = nullptr;
  while(noCommand){
    cout << prompt << endl;
    cin >> first;
    cin >> ws;
    if ((cin.peek() != EOF) and first isValid(first,commands,command)){
      cin >> second;
      // check what 
    }
  }
}
  // use cin << twice, check first tho
    // cin >> first;
    // cin >> ws;
   // command* commandtype = nullptr
    //if (cin.peek() != EOF and first isvalid(first,commands,commandtype))
      // cin >> second
      // if second isvalid()
          // return 
    // else :
      // if first is valid command
          // cout << first << " what?"
      // else:
          // cout << first << is not a valid command
    

// set up all rooms and their dialogue before main loop

// define valid commands

// main loop
  //update commands based on room

  // list exits

  // list items

  // list inspectables

  // get commands

  // define what each command does
