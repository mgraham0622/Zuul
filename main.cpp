/*
  This is a text game where you try to escape a ship on a collision course
  
  Created By: Matthew Graham
  
  Last Worked On: 11/16/26
*/

#include <type_traits>
#include <cstring>
#include <cctype>
#include "Command.h"
#include <vector>
#include <map>
#include <iostream>

using namespace std;

ios::sync_with_stdio(false);

// function to remove whitespace/punctuation from a carray and make it uppercase
void strip(char (&input)[81]){
  // establishes variables used
  char temp[81] = "";
  int length;
  char ch1;

  // gets length of the input carray
  length = strlen(input);

  // goes through and capitalizes alphanumeric characters and adds them to output 
  for(int i = 0; i<length; i++){
    ch1 = input[i];
    if(isalnum(ch1)){
      ch1 = toupper(ch1);
      strncat(temp,&ch1,1);
    }
  }
  // sets input to the output
  strcpy(input,temp);
}

template <typename object>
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
template <typename object>
bool vectorContains(const object* input,const vector<object*> &container){
  bool returnValue = false;
  if constexpr(is_same_v<object,char>){
    // check if type is char array/pointer
    for (auto it = container.begin(); it != container.end(); it++){
      if(strcmp(*it,input) == 0){
        returnValue = true;
      }
    }
  } else {
    for (auto it = container.begin(); it != container.end(); it++){
      if((*it) == input){
        returnValue = true;
      }
    }
  }
  return returnValue;
}

// function to get two word commands
// take in 2 carrays and vector of command pointers commands
void getCommand(Command* &command, char* &direction, Item* &item, Interaction* &interaction, Item* &inventoryItem, const vector<Command*> &commands, const vector<char*> &directions, const vector<Item*> &items, const vector<Interaction*> &interactions, const vector<Item*> &inventory){
  bool noCommand = true;
  bool whitespaceCleared = false;
  char prompt[24] = "What do you want to do?";
  char what[7] = " What?";
  char invalid[34] = " is not a valid command/parameter";
  char first[81];
  char second[81];
  char ch1;
  while(noCommand){
    
    command = nullptr;
    direction = nullptr;
    item = nullptr;
    interaction = nullptr;
    inventoryItem = nullptr;

    whitespaceCleared = false;
    
    cout << prompt << endl;
    cin >> first;
    strip(first);

    while(!whitespaceCleared){
      if(cin.rdbuf()->in_avail() != 0){
	ch1 = cin.peek();
	if(isspace(ch1)){
	  cin.get();
	} else {
	  whitespaceCleared = true;
	}
      } else {
	whitespaceCleared = true;
      }
    }
    
    if ((cin.rdbuf()->in_avail() != 0) and (isValid(first,commands,command))){
      cin >> second;
      strip(second);
      cin.ignore(99999,'\n');
      // 0 is nothing, 1 is normal char (direction), 2 is item, 3 is interaction, 4 is inventory item
      switch (command->returnParameterType()){
      case 0:
	noCommand = false;
	break;
      case 1:
	if (isValid(second, directions, direction)){
	  noCommand = false;
	} else {
	  cout << second << invalid << endl;
	}
	break;
      case 2:
	if (isValid(second, items, item)){
	  noCommand = false;
	} else {
	  cout << second << invalid << endl;
	}
	break;
      case 3:
	if (isValid(second, interactions, interaction)){
	  noCommand = false;
	} else {
	  cout << second << invalid << endl;
	}
	break;
      case 4:
	if (isValid(second, inventory, inventoryItem)){
	  noCommand = false;
	}else{
	  cout << second << invalid << endl;
	}
	break;
      }
    } else if (isValid(first,commands,command)){
      if (command->returnParameterType() == 0){
	noCommand = false;
      } else {
	cout << first << what << endl;
      }
    } else if (cin.rdbuf()->in_avail() != 0){
      cout << first << invalid << endl;
      cin.ignore(99999,'\n');
    } else {
      cout << first << invalid << endl;
    }
  }
}

int main(){
  vector<char*> validExits = {};
  vector<Item*> inventory = {};
  vector<Item*> validItems = {};
  vector<Interactible*> validInteractibles = {};
  vector<Command*> validCommands = {};
  // set to starting room after room definitions
  Room* currentRoom = nullptr;
  bool running = true;
  Command* commandPtr = nullptr;
  Item* inventoryItemPtr = nullptr;
  Item* itemPtr = nullptr;
  Interactible* interactiblePtr = nullptr;
  char* exitPtr = nullptr;

  char youAre[9] = "You are ";
  char exitsList[10] = "Exit(s): ";
  char spacer[3] = ", ";
  char itemList[10] = "Item(s): ";
  char interactibleList[44] = "You feel like taking a closer look at the: ";

// define commands and add vectors of command pointers to rooms
  char command1Name[10] = "SLEEP";
  char command2Name[10] = "CUT";
  char command3Name[10] = "HELP";
  char command4Name[10] = "QUIT";
  char command5Name[10] = "INVENTORY";
  char command6Name[10] = "UNLOCK";
  char command7Name[10] = "GO";
  char command8Name[10] = "GRAB";
  char command9Name[10] = "INSPECT";
  char command10Name[10] = "DROP";

  Command* sleep = new Command(command1Name,0);
  Command* cut = new Command(command2Name,0);
  Command* help = new Command(command3Name,0);
  Command* quit = new Command(command4Name,0);
  Command* inventory = new Command(command5Name,0);
  Command* unlock = new Command(command6Name,0);
  Command* go = new Command(command7Name,1);
  Command* grab = new Command(command8Name,2);
  Command* inspect = new Command(command9Name,3);
  Command* drop = new Command(command10Name,4);

// set up all rooms and their dialogue before main loop

// each room has item* vector and command* vector

// main loop
  while running{
    //update exits
    validExits = {};
    for (auto it = (currentRoom->exits).begin(); it != (currentRoom->exits).end(); it++){
      validExits.push_back(it->first);
    }
    //update commands/interactibles/items based on room
    validCommands = currentRoom->commands;
    validInteractibles = currentRoom->interactibles;
    validItems = currentRoom->items;
    
    cout << youAre << currentRoom->Description;
    
    // list exits
    cout << exitsList;
    for (auto it = validExits.begin(); it != validExits.end(); it++){
      cout << *it;
      if(it != validExits.end()){
	cout << spacer;
      }
    }
    cout << endl;
    // list items
    if (validItems.size() != 0){
      cout << itemList;
      for (auto it = validItems.begin(); it != validItems.end(); it++){
	cout << *it;
	if(it != validItems.end()){
	  cout << spacer;
	}
      }
      cout << endl;
    }
    // list inspectables
    if (validInteractibles.size() != 0){
      cout << interactibleList;
      for (auto it = validInteractibles.begin(); it != validInteractibles.end(); it++){
        cout << *it;
        if(it != validInteractibles.end()){
          cout << spacer;
        }
      }
      cout << endl;
    }

    // get commands
    getCommand(commandPtr,exitPtr,itemPtr,interactiblePtr,inventoryItemPtr,validCommands,validExits,validItems,validInteractibles,inventory);
    // define what each command does
    switch(commandPtr->returnParameterType()){
    //One Word Commands:
    case 0:
    //sleep - checks for certain room (triggers bad ending)
    //cut - checks for certain room and item (triggers good ending)
    //help - prints objective and valid commands
    //quit - ends game
    //inventory - prints inventory items
    //unlock - checks for certain room and 4 items (triggers neutral ending)
      break;
    // 2 word commands:
    case 1:
    // go - takes direction - checks if room is unlocked, (if it is check for key and try to unlock/enter), moves into room
      break;
    case 2:
    // grab - takes room item, turns to inventory item
      break;
    case 3:
    // inspect - takes inspectable
      break;
    case 4:
    // drop - takes inventory item, leaves as room item
      break;
    }
  }
}
// Room class needs:
/*
  constructor(char* description)
  public .description char*
  public .locked boolean flag
  public .lockMessage char*
  public .key Item*
  public .hasInspectable boolean flag
  public .hasItem boolean flag
  public .items item vector
  public .exits map (char* key, Room* value)
  public .interactibles Interactible* vector
  public .commands Command vector
  .addItem(Item* item) method
  .addInspectable(Imspectable* inspectable) method
  .addExit(char* key, Room* value) method
  .addCommand(Command* command) method
  .lock(Item* key,char* lockMessage) method
*/
// Item class needs:
/*
  constructor(char* name, char* description)
  public .name (char*)
  public .description (char*)
*/
// Command class needs;
/*
  constructor(char* name, int parameterType)
  public .name (char*) (all caps)
  .returnParameterType() method
*/
// Interactible class needs:
/*
  constructor(char* name, char* description)
  public .description (char*)
  public .name (char*)
*/
