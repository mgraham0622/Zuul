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

  bool frag1 = false;
  bool frag2 = false;
  bool frag3 = false;
  bool frag4 = false;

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

  Command* sleep = new Command(command1Name,0, "Sleep");
  Command* cut = new Command(command2Name,0, "Cut");
  Command* help = new Command(command3Name,0, "Help");
  Command* quit = new Command(command4Name,0, "Quit");
  Command* inventory = new Command(command5Name,0, "Inventory");
  Command* unlock = new Command(command6Name,0, "Unlock");
  Command* go = new Command(command7Name,1, "Go");
  Command* grab = new Command(command8Name,2, "Grab");
  Command* inspect = new Command(command9Name,3, "Inspect");
  Command* drop = new Command(command10Name,4, "Drop");
// create items
  winch = new Item("WINCH","a heavy winch that can be used to wind rope","winch");
  knife = new Item("KNIFE","a well-sharpened, serrated knife","knife");
  wrench = new Item("WRENCH","a sturdy red wrench for unscrewing bolts","wrench");
  keyring = new Item("KEYRING","a keyring with a chefs hat keychain", "keyring");
  keycard = new Item("KEYCARD","a small black keycard", "keycard");
  crowbar = new Item("CROWBAR","a solid metal crowbar", "crowbar");
  code_fragment1 = new Item("NOTE","a note that has a piece of a code","note");
  code_fragment2 = new Item("RECIPE","a recipe that has a part of a code scribbled on the back","recipe");
  code_fragment3 = new Item("DRAWING","a drawing of a boat with a code written on top","drawing");
  code_fragment4 = new Item("FLARE","a flare with a part of a code written on the side","flare");
	    
// set up all rooms and their dialogue before main loop
  fwd_deck = new Room("on the forward deck of a ship");
  prt_deck = new Room("on the port deck of a ship");
  upper_hall = new Room("in a hall on the upper part of a ship");        
  navigation = new Room("in a room filled with maps, there is a flashing screen in the center");        
  captains_office = new Room("in a room with a desk, it appears to be the captains office");
  control_room = new Room("in a room with a bunch of screens and dials, there is a steering wheel and a keypad in the center\nYou can attempt to unlock the controls");        
  sbd_deck = new Room("on the starboard deck of a ship, there is a lifeboat hanging over the side");        
  lifeboat = new Room("in a lifeboat on the starboard side of the ship, there is a rope holding it up" "\nYou can attempt to cut the rope");        
  rear_deck = new Room("on the aft deck of a ship");        
  lower_hall1 = new Room("in a long hall in the belly of a ship");        
  mechanic_room = new Room("in a messy room with tools strewn about");
  engine_access = new Room("in a small closet with a ladder leading down");
  engine_room = new Room("in a cramped room with roaring engines");
  freezer = new Room("in a cold room with meat hanging from the ceiling");
  cargo_hold = new Room("in a large space with boxes lining the walls");        
  lower_hall2 = new Room("in a long hall in the belly of a ship");
  crew_room = new Room("in the room of someone who crewed the ship, there is a familiar and comfortable looking bed in the corner");
  mess_hall = new Room("in a large room with many tables");        
  kitchen = new Room("in a well-lit kitchen");        
  pantry = new Room("in a fully-stocked pantry");        
  lower_hall3 = new Room("in a long hall in the belly of a ship");        
  chef_room = new Room("in a room with recipes pinned to the walls");
  captains_quarters = new Room("in a tidy room with a captains hat on the bed");        
  bathroom = new Room("in a small bathroom with things tossed everywhere");
  engine_hallway = new Room("in a branching hallway. you hear a faint hum from the portside branch, and the creaking of wood from the starboard branch")

  char fwd[8] = "FORWARD";
  char aft[4] = "AFT";
  char prt[5] = "PORT";
  char sbd[10] = "STARBOARD";
  char up[3] = "UP";
  char dwn[5] = "DOWN";
  
  captains_office->exits = {{sbd,navigation}};
  fwd_deck->exits = {{prt,prt_deck},{sbd,sbd_deck}};
  prt_deck->exits = {{up,upper_hall},{aft,rear_deck},{fwd,fwd_deck}};
  upper_hall->exits = {{fwd,control_room},{aft,navigation},{down,prt_deck}};
  navigation->exits = {{fwd,upper_hall},{prt,captains_office}};
  control_room->exits = {{aft,upper_hall}};
  sbd_deck->exits = {{aft,rear_deck},{fwd,fwd_deck},{sbd,lifeboat}};
  lifeboat->exits = {{prt,sbd_deck}};
  rear_deck->exits = {{prt,prt_deck},{sbd,sbd_deck},{dwn,lower_hall1}};
  lower_hall1->exits = {{fwd,lower_hall2},{up,rear_deck},{sbd,mechanic_room},{prt,engine_access}};
  mechanic_room->exits = {{prt,lower_hall1}};
  engine_access->exits = {{sbd,lower_hall1},{dwn,engine_room}};
  engine_room->exits = {{fwd,engine_hallway},{up,engine_access}};
  engine_hallway->exits = {{prt,freezer},{sbd,cargo_hold},{aft,engine_room}}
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
  
  screen = new Interactible("SCREEN","you see that the screen says: \n**Collision Imminent, T-8 Hours**", "Screen");
  navigation->hasInteractible = true;
  navigation->interactibles = {screen};

// set up each room's command* vector
  fwd_deck->commands = {help,inventory,quit,go,inventory,grab,drop};
  prt_deck->commands = {help,inventory,quit,go,inventory,grab,drop};
  upper_hall->commands = {help,inventory,quit,go,inventory,grab,drop};
  navigation->commands = {help,inventory,quit,go,inventory,grab,drop,inspect};
  captains_office->commands = {help,inventory,quit,go,inventory,grab,drop};
  control_room->commands = {help,inventory,quit,go,inventory,grab,drop,unlock};
  sbd_deck->commands = {help,inventory,quit,go,inventory,grab,drop};
  lifeboat->commands = {help,inventory,quit,go,inventory,grab,drop,cut};
  rear_deck->commands = {help,inventory,quit,go,inventory,grab,drop};
  lower_hall1->commands = {help,inventory,quit,go,inventory,grab,drop};
  mechanic_room->commands = {help,inventory,quit,go,inventory,grab,drop};
  engine_access->commands = {help,inventory,quit,go,inventory,grab,drop};
  engine_room->commands = {help,inventory,quit,go,inventory,grab,drop};
  freezer->commands = {help,inventory,quit,go,inventory,grab,drop};
  cargo_hold->commands = {help,inventory,quit,go,inventory,grab,drop};
  lower_hall2->commands = {help,inventory,quit,go,inventory,grab,drop};
  crew_room->commands = {help,inventory,quit,go,inventory,grab,drop,sleep};
  mess_hall->commands = {help,inventory,quit,go,inventory,grab,drop};
  kitchen->commands = {help,inventory,quit,go,inventory,grab,drop};
  pantry->commands = {help,inventory,quit,go,inventory,grab,drop};
  lower_hall3->commands = {help,inventory,quit,go,inventory,grab,drop};
  chef_room->commands = {help,inventory,quit,go,inventory,grab,drop};
  captains_quarters->commands = {help,inventory,quit,go,inventory,grab,drop};
  bathroom->commands = {help,inventory,quit,go,inventory,grab,drop};
  engine_hallway->commands = {help,inventory,quit,go,inventory,grab,drop};

// add items to each room to start
  
  
  currentRoom = fwd_deck;
  cout << "Welcome to Trouble on the High Seas!" << endl;
  cout << "You find yourself on an abandoned ship with no memory," << endl;
  cout << "find a way to get to land." << endl;
  cout << "Type 'help' if you need help." << endl;
  cout << endl;
  
// main loop
  while running{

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
	cout << (*it)->printName;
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
        cout << (*it)->printName;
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
      if(commandPtr == sleep){
	if (currentRoom == crew_room){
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
    //cut - checks for certain room and item (triggers good ending)
      }else if(commandPtr == cut){
	if (vectorContains(knife,inventory)){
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
    //help - prints objective and valid commands
      }else if(commandPtr == help){
	cout << "you are alone on a ship" << endl;
	cout << "find a way off of it." << endl;
        cout <<  << endl;
        cout << "Your command words are:" << endl;

	for (auto it = validCommands.begin(); it != validCommands.end(); it++){
	  cout << (*it)->printName << endl;
	}
    //quit - ends game
      }else if(commandPtr == quit){

	cout << "Goodbye!" << endl;
	cout << "--------------------------------------" << endl;
	
	running = false;
    //inventory - prints inventory items
      }else if(commandPtr == inventory){
	cout << "There Are " << inventory.size() << " items in your inventory."<< endl;
	for (auto it = inventory.begin(); it != inventory.end(); it++){
          cout << (*it)->printName << ": " << (*it)->description << endl;
        }
    //unlock - checks for certain room and 4 items (triggers neutral ending)
      }else if(commandPtr == unlock){
	frag1 = vectorContains(code_fragment1,inventory);
	frag2 = vectorContains(code_fragment2,inventory);
	frag3 = vectorContains(code_fragment3,inventory);
	frag4 = vectorContains(code_fragment4,inventory);

	if (frag1 and frag2 and frag3 and frag4){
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
	} else {
	  cout << "You need a code to unlock the controls" << endl;
	}
	
	frag1 = false;
	frag2 = false;
	frag3 = false;
	frag4 = false;
      }
      break;
    // 2 word commands:
    case 1:
    // go - takes direction - checks if room is unlocked, (if it is check for key and try to unlock/enter), moves into room
      if(commandPtr == go){
	
      }
      break;
    case 2:
    // grab - takes room item, turns to inventory item
      if(commandPtr == grab){
	cout << "You grab the " << itemPtr->printName << endl;
	inventory.push_back(itemPtr);
	currentRoom->items.erase(remove(currentRoom->items.begin(), currentRoom->items.end(),itemPtr),currentRoom->items.end());
      }
      break;
    case 3:
    // inspect - takes interactible
      if(commandPtr == inspect){
	cout << interactiblePtr->description << endl;
      }
      break;
    case 4:
    // drop - takes inventory item, leaves as room item
      if (commandPtr == drop){
	cout << "You drop the " << inventoryItemPtr->printName << endl;
        currentRoom->items.push_back(inventoryItemPtr);
        inventory.erase(remove(inventory.begin(), inventory.end(),inventoryItemPtr),inventory.end());
      }
      break;
    }
  }
}
// Room class needs:
/*
  constructor(const char* description)
  public .description const char*
  public .locked boolean flag
  public .lockMessage const char*
  public .unLockMessage const char*
  public .key Item*
  public .hasIteractible boolean flag
  public .hasItem boolean flag
  public .items item vector
  public .exits map (char* key, Room* value)
  public .interactibles Interactible* vector
  public .commands Command vector
  .addItem(Item* item) method
  .lock(Item* key, const char* lockMessage, const chat* unLockMessahe) method
*/
// Item class needs:
/*
  constructor(const char* name,const char* description,const char* printName)
  public .name (const char*)
  public .description (const char*)
  public .printName(const char*)
*/
// Command class needs;
/*
  constructor(const char* name, int parameterType, const char* printName)
  public .name (const char*) (all caps)
  .returnParameterType() method
  public .printName (const char*)
*/
// Interactible class needs:
/*
  constructor(const char* name,const char* description, const char* printName)
  public .description (const char*)
  public .name (const char*)
  public .printName (const char*)
*/
