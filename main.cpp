/*
  This is a text game where you try to escape a ship on a collision course
  
  Created By: Matthew Graham
  
  Last Worked On: 12/3/26

  Walkthrough/instructions in README
*/

// include required libraries
#include <type_traits>
#include <cstring>
#include <cctype>
#include <vector>
#include <map>
#include <iostream>
#include <algorithm>

// include custom classes
#include "Room.h"
#include "Item.h"
#include "Command.h"
#include "Interactible.h"

using namespace std;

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

//function to check if an input name corresponds to a name of a class object or char* in a list of valid objects, and returns if it is or not and the actual object if it is
//template allows different class types to be input
template <typename object>
bool isValid(const char* input,const vector<object*> &valid, object* &output){
  bool returnValue = false;
  // check if type is char*
  if constexpr(is_same_v<object,char>){
    // check if char* is valid
    for (auto it = valid.begin(); it != valid.end(); it++){
      if(strcmp(*it,input) == 0){
	returnValue = true;
	output = *it;
      }
    }
  } else {
    // check if class object is valid
    for (auto it = valid.begin(); it != valid.end(); it++){
      if(strcmp((*it)->name,input) == 0){
	returnValue = true;
	output = *it;
      }
    }
  }
  // return true/false
  return returnValue;
}
// function to check if an class object or char* is in a vector
// template allows different class types to be input
template <typename object>
bool vectorContains(const object* input,const vector<object*> &container){
  bool returnValue = false;
  // check if type is char array/pointer
  if constexpr(is_same_v<object,char>){
    // compare char pointers for equality
    for (auto it = container.begin(); it != container.end(); it++){
      if(strcmp(*it,input) == 0){
        returnValue = true;
      }
    }
    // otherwise check if input points to the same thing as something in container
  } else {
    for (auto it = container.begin(); it != container.end(); it++){
      if((*it) == input){
        returnValue = true;
      }
    }
  }
  // return true/false
  return returnValue;
}

// function to get two word commands
// take in pointer for each return type and vectors of valid options
void getCommand(Command* &command, char* &direction, Item* &item, Interactible* &interactible, Item* &inventoryItem, const vector<Command*> &commands, const vector<char*> &directions, const vector<Item*> &items, const vector<Interactible*> &interactibles, const vector<Item*> &inventory){
  // sets up variables
  bool noCommand = true;
  bool whitespaceCleared = false;
  char invalid[34] = " is not a valid command/parameter";
  char first[81];
  char second[81];
  char ch1;

  //loops until function gets a valid command
  while(noCommand){
    
    command = nullptr;
    direction = nullptr;
    item = nullptr;
    interactible = nullptr;
    inventoryItem = nullptr;
    
    whitespaceCleared = false;
    
    // cin gets the first word, check if first word is a valid command
    cout << "What do you want to do?" << endl;
    cin >> first;
    strip(first);
    
    // clears any whitespace before a potential second word
    while(!whitespaceCleared){
      ch1 = cin.peek();
      if(ch1 == ' ' or ch1 == '\t'){
        cin.get();
      } else {
        whitespaceCleared = true;
      }
    }
    
    // checks if there is a second word and takes it in if so, then resets command line
    if ((cin.peek() != '\n') and (isValid(first,commands,command))){
      cin >> second;
      strip(second);
      cin.ignore(99999,'\n');
      // checks what type of 2nd word the valid command needs, assigns second word accordingly
      // 0 is nothing, 1 is normal char (direction), 2 is item, 3 is interaction, 4 is inventory item
      switch (command->returnParameterType()){
	// command needs no second word, does returns just the command
      case 0:
	noCommand = false;
	break;
	// second word is a direction, checks if valid, returns both command and direction if is
      case 1:
	if (isValid(second, directions, direction)){
	  noCommand = false;
	} else {
	  cout << second << invalid << endl;
	}
	break;
	// second word is an item, checks if valid, returns both command and item if is
      case 2:
	if (isValid(second, items, item)){
	  noCommand = false;
	} else {
	  cout << second << invalid << endl;
	}
	break;
	// second word is an interactible, checks if valid, returns both command and interactible if is
      case 3:
	if (isValid(second, interactibles, interactible)){
	  noCommand = false;
	} else {
	  cout << second << invalid << endl;
	}
	break;
	// second word is an inventory item, checks if valid, returns both command and item if is
      case 4:
	if (isValid(second, inventory, inventoryItem)){
	  noCommand = false;
	}else{
	  cout << second << invalid << endl;
	}
	break;
      }
      // if there is no second word, checks for a one word command and retuns it if there is one
    } else if (isValid(first,commands,command)){
      if (command->returnParameterType() == 0){
	noCommand = false;
      } else {
	cout << first << " what?" << endl;
      }
      cin.ignore(99999,'\n');
      // if command is invalid, clear buffer if there is a second word and print invalid message
    } else if (cin.peek() != '\n'){
      cout << first << invalid << endl;
      cin.ignore(99999,'\n');
    } else {
      cout << first << invalid << endl;
    }
  }
}

int main(){
  // sets up variables used for the main program logic
  vector<char*> validExits = {};
  vector<Item*> playerInventory = {};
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
  
  bool frag1 = false;
  bool frag2 = false;
  bool frag3 = false;
  bool frag4 = false;
  
  // Create class objects on heap
  
  // define commands and add vectors of command pointers to rooms (thank god i can use string literals)
  Command* sleep = new Command("SLEEP",0, "Sleep");
  Command* cut = new Command("CUT",0, "Cut");
  Command* help = new Command("HELP",0, "Help");
  Command* quit = new Command("QUIT",0, "Quit");
  Command* inventory = new Command("INVENTORY",0, "Inventory");
  Command* unlock = new Command("UNLOCK",0, "Unlock");
  Command* go = new Command("GO",1, "Go");
  Command* grab = new Command("GRAB",2, "Grab");
  Command* inspect = new Command("INSPECT",3, "Inspect");
  Command* drop = new Command("DROP",4, "Drop");
  
  // create items
  Item* winch = new Item("WINCH","a heavy winch that can be used to wind rope","winch");
  Item* knife = new Item("KNIFE","a well-sharpened, serrated knife","knife");
  Item* wrench = new Item("WRENCH","a sturdy red wrench for unscrewing bolts","wrench");
  Item* keyring = new Item("KEYRING","a keyring with a chefs hat keychain", "keyring");
  Item* keycard = new Item("KEYCARD","a small black keycard", "keycard");
  Item* crowbar = new Item("CROWBAR","a solid metal crowbar", "crowbar");
  Item* code_fragment1 = new Item("NOTE","a note that has a piece of a code","note");
  Item* code_fragment2 = new Item("RECIPE","a recipe that has a part of a code scribbled on the back","recipe");
  Item* code_fragment3 = new Item("DRAWING","a drawing of a boat with a code written on top","drawing");
  Item* code_fragment4 = new Item("FLARE","a flare with a part of a code written on the side","flare");
  Item* captains_key = new Item("KEY","a small key that says \"captains quarters\"","key");
  
  // set up all rooms and their dialogue before main loop
  Room* fwd_deck = new Room("on the forward deck of a ship");
  Room* prt_deck = new Room("on the port deck of a ship");
  Room* upper_hall = new Room("in a hall on the upper part of a ship");        
  Room* navigation = new Room("in a room filled with maps, there is a flashing screen in the center");        
  Room* captains_office = new Room("in a room with a desk, it appears to be the captains office");
  Room* control_room = new Room("in a room with a bunch of screens and dials, there is a steering wheel and a keypad in the center\nYou can attempt to unlock the controls");        
  Room* sbd_deck = new Room("on the starboard deck of a ship, there is a lifeboat hanging over the side");        
  Room* lifeboat = new Room("in a lifeboat on the starboard side of the ship, there is a rope holding it up" "\nYou can attempt to cut the rope"); 
  Room* rear_deck = new Room("on the aft deck of a ship");        
  Room* lower_hall1 = new Room("in a long hall in the belly of a ship");        
  Room* mechanic_room = new Room("in a messy room with tools strewn about");
  Room* engine_access = new Room("in a small closet with a ladder leading down");
  Room* engine_room = new Room("in a cramped room with roaring engines");
  Room* freezer = new Room("in a cold room with meat hanging from the ceiling");
  Room* cargo_hold = new Room("in a large space with boxes lining the walls");        
  Room* lower_hall2 = new Room("in a long hall in the belly of a ship");
  Room* crew_room = new Room("in the room of someone who crewed the ship, there is a familiar and comfortable looking bed in the corner");
  Room* mess_hall = new Room("in a large room with many tables");        
  Room* kitchen = new Room("in a well-lit kitchen");        
  Room* pantry = new Room("in a fully-stocked pantry");        
  Room* lower_hall3 = new Room("in a long hall in the belly of a ship");        
  Room* chef_room = new Room("in a room with recipes pinned to the walls");
  Room* captains_quarters = new Room("in a tidy room with a captains hat on the bed");        
  Room* bathroom = new Room("in a small bathroom with things tossed everywhere");
  Room* engine_hallway = new Room("in a branching hallway. you hear a faint hum from the portside branch, and the creaking of wood from the starboard branch");
  
  char fwd[8] = "FORWARD";
  char aft[4] = "AFT";
  char prt[5] = "PORT";
  char sbd[10] = "STARBOARD";
  char up[3] = "UP";
  char dwn[5] = "DOWN";
  
  captains_office->exits = {{sbd,navigation}};
  fwd_deck->exits = {{prt,prt_deck},{sbd,sbd_deck}};
  prt_deck->exits = {{up,upper_hall},{aft,rear_deck},{fwd,fwd_deck}};
  upper_hall->exits = {{fwd,control_room},{aft,navigation},{dwn,prt_deck}};
  navigation->exits = {{fwd,upper_hall},{prt,captains_office}};
  control_room->exits = {{aft,upper_hall}};
  sbd_deck->exits = {{aft,rear_deck},{fwd,fwd_deck},{sbd,lifeboat}};
  lifeboat->exits = {{prt,sbd_deck}};
  rear_deck->exits = {{prt,prt_deck},{sbd,sbd_deck},{dwn,lower_hall1}};
  lower_hall1->exits = {{fwd,lower_hall2},{up,rear_deck},{sbd,mechanic_room},{prt,engine_access}};
  mechanic_room->exits = {{prt,lower_hall1}};
  engine_access->exits = {{sbd,lower_hall1},{dwn,engine_room}};
  engine_room->exits = {{fwd,engine_hallway},{up,engine_access}};
  engine_hallway->exits = {{prt,freezer},{sbd,cargo_hold},{aft,engine_room}};
  freezer->exits = {{aft,engine_hallway}};
  cargo_hold->exits = {{aft,engine_hallway}};
  lower_hall2->exits = {{fwd,lower_hall3},{aft,lower_hall1},{prt,mess_hall},{sbd,crew_room}};
  crew_room->exits = {{prt,lower_hall2}};
  mess_hall->exits = {{sbd,lower_hall2}};
  lower_hall3->exits = {{aft,lower_hall2},{prt,kitchen},{sbd,chef_room},{fwd,captains_quarters}};
  kitchen->exits = {{fwd,pantry},{sbd,lower_hall3}};
  pantry->exits = {{aft,kitchen}};
  chef_room->exits = {{prt,lower_hall3}};
  captains_quarters->exits = {{aft,lower_hall3},{sbd,bathroom}};
  bathroom->exits = {{prt,captains_quarters}};

  // sets up interactibles (only one in this game)
  Interactible* screen = new Interactible("SCREEN","you see that the screen says: \n**Collision Imminent, T-8 Hours**", "Screen");
  navigation->addInteractible(screen);

  // set up each room's command* vector
  fwd_deck->commands = {help,inventory,quit,go,grab,drop};
  prt_deck->commands = {help,inventory,quit,go,grab,drop};
  upper_hall->commands = {help,inventory,quit,go,grab,drop};
  navigation->commands = {help,inventory,quit,go,grab,drop,inspect};
  captains_office->commands = {help,inventory,quit,go,grab,drop};
  control_room->commands = {help,inventory,quit,go,grab,drop,unlock};
  sbd_deck->commands = {help,inventory,quit,go,grab,drop};
  lifeboat->commands = {help,inventory,quit,go,grab,drop,cut};
  rear_deck->commands = {help,inventory,quit,go,grab,drop};
  lower_hall1->commands = {help,inventory,quit,go,grab,drop};
  mechanic_room->commands = {help,inventory,quit,go,grab,drop};
  engine_access->commands = {help,inventory,quit,go,grab,drop};
  engine_room->commands = {help,inventory,quit,go,grab,drop};
  freezer->commands = {help,inventory,quit,go,grab,drop};
  cargo_hold->commands = {help,inventory,quit,go,grab,drop};
  lower_hall2->commands = {help,inventory,quit,go,grab,drop};
  crew_room->commands = {help,inventory,quit,go,grab,drop,sleep};
  mess_hall->commands = {help,inventory,quit,go,grab,drop};
  kitchen->commands = {help,inventory,quit,go,grab,drop};
  pantry->commands = {help,inventory,quit,go,grab,drop};
  lower_hall3->commands = {help,inventory,quit,go,grab,drop};
  chef_room->commands = {help,inventory,quit,go,grab,drop};
  captains_quarters->commands = {help,inventory,quit,go,grab,drop};
  bathroom->commands = {help,inventory,quit,go,grab,drop};
  engine_hallway->commands = {help,inventory,quit,go,grab,drop};

  // add items to each room to start
  captains_office->addItem(captains_key);
  cargo_hold->addItem(winch);
  kitchen->addItem(knife);
  mechanic_room->addItem(wrench);
  pantry->addItem(keyring);
  mess_hall->addItem(keycard);
  freezer->addItem(crowbar);
  bathroom->addItem(code_fragment1);
  chef_room->addItem(code_fragment2);
  crew_room->addItem(code_fragment3);
  lifeboat->addItem(code_fragment4);
  
  // Lock certain rooms so they require certain items
  captains_quarters->lock(captains_key,"it seems this room needs a key to open","you unlock the captains room");
  lifeboat->lock(winch, "the boat is too far down to reach, it is suspended by thick rope","you use the winch to bring up the lifeboat");
  cargo_hold->lock(knife,"the doors are tied with a thick string", "you cut through the string and open the doors");
  engine_access->lock(wrench,"the door is bolted shut","you unscrew the bolts on the door");
  chef_room->lock(keyring, "the door is locked, it appears to be the cooks room","you unlock and open the door");
  mechanic_room->lock(keycard, "the door is locked, the keyhole appears to have been replaced with a card reader", "you swipe the keycard and open the door");
  kitchen->lock(crowbar, "the doors appear to be boarded up from the outside","you pry off the boards from the doors and open them");

  // print intro blurb
  currentRoom = fwd_deck;
  cout << "Welcome to Trouble on the High Seas!" << endl;
  cout << "You find yourself on an abandoned ship with no memory," << endl;
  cout << "find a way to get to land." << endl;
  cout << "Type 'help' if you need help." << endl;
  cout << endl;

  // main loop
  while (running){

    // reset command and second words
    commandPtr = nullptr;
    inventoryItemPtr = nullptr;
    itemPtr = nullptr;
    interactiblePtr = nullptr;
    exitPtr = nullptr;
      
    //update exits
    validExits = {};
    for (auto it = (currentRoom->exits).begin(); it != (currentRoom->exits).end(); it++){
      validExits.push_back(it->first);
    }
    //update commands/interactibles/items based on room
    validCommands = currentRoom->commands;
    validInteractibles = currentRoom->interactibles;
    validItems = currentRoom->items;
    
    cout << "You are " << currentRoom->description << endl;
    
    // list exits
    cout << "Exit(s): ";
    for (auto it = validExits.begin(); it != validExits.end(); it++){
      cout << *it;
      if(next(it) != validExits.end()){
	cout << ", ";
      }
    }
    cout << endl;
    // list items
    if (validItems.size() != 0){
      cout << "Item(s): ";
      for (auto it = validItems.begin(); it != validItems.end(); it++){
	cout << (*it)->printName;
	if(next(it) != validItems.end()){
	  cout << ", ";
	}
      }
      cout << endl;
    }
    // list inspectables
    if (validInteractibles.size() != 0){
      cout << "You feel like taking a closer look at the: ";
      for (auto it = validInteractibles.begin(); it != validInteractibles.end(); it++){
        cout << (*it)->printName;
        if(next(it) != validInteractibles.end()){
          cout << ", ";
        }
      }
      cout << endl;
    }
    cout << endl;

    // get commands
    getCommand(commandPtr,exitPtr,itemPtr,interactiblePtr,inventoryItemPtr,validCommands,validExits,validItems,validInteractibles,playerInventory);
    cout << endl;
    // define what each command does
    switch(commandPtr->returnParameterType()){
    //One Word Commands:
    case 0:
      //sleep - checks for certain room (triggers bad ending)
      if(commandPtr == sleep){
	if (currentRoom == crew_room){
	  cout << "--------------------------------------" << endl;
	  cout <<"you drift to sleep in the familiar bed" << endl;
	  cout <<"..." << endl;
	  cout <<"the next thing you know, you are awoken by a violent crash." << endl;
	  cout <<"..." << endl;
	  cout <<"the ship fills with water, leaving you to a slow, cold death." << endl;
	  cout <<"..." << endl;
	  cout <<"(Bad Ending)" << endl;
	  cout << "--------------------------------------" << endl;

	  running = false;
	}
	//cut - checks for certain room and item (triggers neutral ending)
      }else if(commandPtr == cut){
	if (currentRoom == lifeboat){
	  if (vectorContains(knife,playerInventory)){
	    cout << "--------------------------------------" << endl;
	    cout << "you saw through the rope and the lifeboat splashes into the water." << endl;
	    cout << "..." << endl;
	    cout << "a few hours later the boat disappears over the horizon." << endl;
	    cout << "..." << endl;
	    cout << "you look around you at the vast expanse of ocean and start rowing." << endl;
	    cout << "..." << endl;
	    cout << "(Neutral Ending)" << endl;
	    cout << "--------------------------------------" << endl;
	    
	    running = false;
	  } else {
	    cout << "You do not have anything to cut the rope with!" << endl;
	  }
	}
	//help - prints objective and valid commands
      }else if(commandPtr == help){
	cout << "you are alone on a ship" << endl;
	cout << "find a way off of it." << endl;
        cout << endl;
        cout << "Your command words are:" << endl;

	for (auto it = validCommands.begin(); it != validCommands.end(); it++){
	  cout << (*it)->printName << endl;
	}
	cout << endl;
	//quit - ends game
      }else if(commandPtr == quit){
	cout << "--------------------------------------" << endl;
	cout << "Goodbye!" << endl;
	cout << "--------------------------------------" << endl;
	
	running = false;
	//inventory - prints inventory items
      }else if(commandPtr == inventory){
	cout << "There Are " << playerInventory.size() << " items in your inventory."<< endl;
	for (auto it = playerInventory.begin(); it != playerInventory.end(); it++){
          cout << (*it)->printName << ": " << (*it)->description << endl;
        }
	//unlock - checks for certain room and 4 items (triggers good ending)
      }else if(commandPtr == unlock){
	if (currentRoom == control_room){
	  frag1 = vectorContains(code_fragment1,playerInventory);
	  frag2 = vectorContains(code_fragment2,playerInventory);
	  frag3 = vectorContains(code_fragment3,playerInventory);
	  frag4 = vectorContains(code_fragment4,playerInventory);
	  
	  if (frag1 and frag2 and frag3 and frag4){
	    cout << "--------------------------------------" << endl;
	    cout << "you unlock the controls by piecing together the code you gathered."<< endl;
	    cout << "..."<< endl;
	    cout << "you steer the ship away from the collision course it was on and towards the land on the map."<< endl;
	    cout << "..."<< endl;
	    cout << "several hours later, you arrive at the shore."<< endl;
	    cout << "..."<< endl;
	    cout << "(Good Ending)"<< endl;
	    cout << "--------------------------------------"<< endl;
	    
	    running = false;
	  } else if (frag1 or frag2 or frag3 or frag4) {
	    cout << "You need a full code to unlock this!" << endl;
	    cout << endl;
	  } else {
	    cout << "You need a code to unlock the controls" << endl;
	    cout << endl;
	  }
	  
	  frag1 = false;
	  frag2 = false;
	  frag3 = false;
	  frag4 = false;
	}
      }
      break;
      // 2 word commands:
    case 1:
      // go - takes direction - checks if room is unlocked, (if it is check for key and try to unlock/enter), moves into room. also prints lock and unlock messages if it is locked depending on if you have the key or not
      if(commandPtr == go){
	if (currentRoom->exits.at(exitPtr)->locked){
	  if(vectorContains(currentRoom->exits.at(exitPtr)->key,playerInventory)){
	    cout << currentRoom->exits.at(exitPtr)->unlockMessage << endl;
	    currentRoom->exits.at(exitPtr)->locked = false;
	    currentRoom = currentRoom->exits.at(exitPtr);
	    cout << endl;
	  } else {
	    cout << currentRoom->exits.at(exitPtr)->lockMessage << endl;
	    cout << endl;
	  }
	} else {
	  currentRoom = currentRoom->exits.at(exitPtr);
	}
      }
      break;
    case 2:
      // grab - takes room item, turns to inventory item
      if(commandPtr == grab){
	cout << "You grab the " << itemPtr->printName << endl;
	playerInventory.push_back(itemPtr);
	currentRoom->items.erase(remove(currentRoom->items.begin(), currentRoom->items.end(),itemPtr),currentRoom->items.end());
	cout << endl;
      }
      break;
    case 3:
      // inspect - takes interactible
      if(commandPtr == inspect){
	cout << interactiblePtr->description << endl;
	cout << endl;
      }
      break;
    case 4:
      // drop - takes inventory item, leaves as room item
      if (commandPtr == drop){
	cout << "You drop the " << inventoryItemPtr->printName << endl;
        currentRoom->items.push_back(inventoryItemPtr);
        playerInventory.erase(remove(playerInventory.begin(), playerInventory.end(),inventoryItemPtr),playerInventory.end());
	cout << endl;
      }
      break;
    }
  }
  // deletes class objects (not really necessary since program is ending anyway)
  delete sleep;
  delete cut; 
  delete help;
  delete quit;
  delete inventory;
  delete unlock;
  delete go;
  delete grab;
  delete inspect;
  delete drop;
  delete winch;
  delete knife;
  delete wrench;
  delete keyring;
  delete keycard;
  delete crowbar;
  delete code_fragment1;
  delete code_fragment2;
  delete code_fragment3;
  delete code_fragment4;
  delete captains_key;
  delete fwd_deck;
  delete prt_deck;
  delete upper_hall;
  delete navigation;
  delete captains_office;
  delete control_room;
  delete sbd_deck;
  delete lifeboat;
  delete rear_deck;
  delete lower_hall1;
  delete mechanic_room;
  delete engine_access;
  delete engine_room;
  delete freezer;
  delete cargo_hold;
  delete lower_hall2;
  delete crew_room;
  delete mess_hall;
  delete kitchen;
  delete pantry;
  delete lower_hall3;
  delete chef_room;
  delete captains_quarters;
  delete bathroom;
  delete engine_hallway;
  delete screen;
}

