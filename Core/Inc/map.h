#ifndef MAP_H
#define MAP_H
#include "main.h"
#include <stdint.h>

#define ITEM_DISRUPTER (1<<0)
#define ITEM_PHONE     (1<<1)
#define ITEM_BADGE     (1<<2)
#define ITEM_GUN       (1<<3)
#define ITEM_ROCK      (1<<4)
#define ITEM_HANDS     (1<<5)



typedef struct Player Player;

typedef struct{
	char* name;
	int8_t id;
	void (*function)(int8_t roomid, Player *p);
}Item;

struct Player{
	char name[20];
	Item* inventory[6];
	int8_t currentroomid;
	int8_t dangerstate;
	int8_t isAlive;
	int8_t difficulty;
	int8_t endCode;
	int8_t puzzleStep;
};

typedef struct{
	char* description;
	char* inspection;
	int8_t north, east, south, west;
	uint8_t iMask;
	uint8_t hasPuzzle;
}Room;

extern const char malePortrait[];
extern const char femalePortrait[];
extern const char endScreen[];

//prototype for gathering input from user
char get_input(void);

//prototypes for item functions
void bombLogic(int8_t id, Player *p);
void handsLogic(int8_t id, Player *p);
void badgeLogic(int8_t id, Player *p);
void gunLogic(int8_t id, Player *p);
void rockLogic(int8_t id, Player *p);
void phoneLogic(int8_t id, Player *p);

//player interaction prototypes
void use(Item i, int8_t id, Player *p);
void inventory(Player *p);
void move(Player *p, char direction);
void exploration(char input, Player *p);
void display_map(int currentRoom);

//puzzle prototypes
void wires_puzzle(Player *p, char input);
void guard_dialogue(Player *p, char input);
void lobby_dialogue(Player *p, char input);

//all objects the player can interact with, global variables.
extern Room map[];
extern Item itemList[];
extern Player player;
extern uint8_t inPuzzle;

#endif
