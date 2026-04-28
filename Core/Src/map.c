#include <stdint.h>
#include <stdio.h>
#include "map.h"
#include <stddef.h>

Room map[] = {
		[0] = {
				.description = "\r\nYou are outside the front entrance to the facility.\n",
				.inspection = "\r\nYou see a small area outside a laser fence to the south and a path around the side of the building to the north. \r\nThe main doors to the facility lie right in front of you, to the east.\n",
				.north = 1,
				.east = 3,
				.south = 2,
				.west = -1,
				.iMask = ITEM_PHONE,
				.hasPuzzle = 0
		},
		[1] = {
				.description = "\r\nYou're around the north side of the facility.\n",
				.inspection = "\r\nYou notice a door to the east that reads: \nEMPLOYEES ONLY, NO TRESPASSING\r\nBeside the door there's a small panel thats been left open with a few colorful wires inside.\n",
				.north = -1,
				.east = -1,
				.south = 0,
				.west = -1,
				.iMask = ITEM_PHONE | ITEM_HANDS,
				.hasPuzzle = 1
		},
		[2] = {
				.description = "\r\nYou've walked to the southern side of the facility.\n",
				.inspection = "\r\nYou see a small outcropping of rocks next to a tree. One of the rocks looks small enough to pick up. \r\nA laser fence surrounds an inner portion of the facility. One of the pylons appears to be a bit flaky.\n",
				.north = 0,
				.east = -1,
				.south = -1,
				.west = -1,
				.iMask = ITEM_PHONE | ITEM_HANDS | ITEM_ROCK,
				.hasPuzzle = 0
		},
		[3] = {
				.description = "\r\nYou've enter the main lobby, a statue-like hologram of a Zevlorian and Human shaking hands is being transmitted in the center.\n",
				.inspection = "\r\nYou see a worker at a desk monitoring people as they swipe in to work. Above them a sign reads:\r\nTOWARDS A BRIGHTER FUTURE, TOGETHER AS ONE\n",
				.north = -1,
				.east = -1, //make this open from lobby dialogue
				.south = -1,
				.west = 0,
				.iMask = ITEM_PHONE | ITEM_HANDS,
				.hasPuzzle = 2
		},
		[4] = {
				.description = "\r\nYou enter a room with elevators to the upper levels of the facility. \r\nThe room features Zevlorian and Human art on either side, employees are walking past you, headed into their next shift or clocking out.\n",
				.inspection = "\r\nThe art featured is bland and a bit distasteful, almost as if it's been put there as a joke. \r\nA sign towards the east reads:\r\nPORTAL CHAMBER THIS WAY\n",
				.north = -1,
				.east = 6,
				.south = -1,
				.west = 3,
				.iMask = ITEM_PHONE,
				.hasPuzzle = 0
		},
		[5] = {
				.description = "\r\nYou walk into a courtyard. There's a gate where trucks are coming in and out bringing mysterious canisters to the facility, \r\nlikely fuel for the portal.\n",
				.inspection = "\r\nTo the north there's a window with strangely thin glass. \r\nAt the eastern end of the window theres a door that leads into the hall with the window. \r\nTo the east of the courtyard there's a worker on a smoke break standing by a door marked EMPLOYEES ONLY.\r\n",
				.north = 6,
				.east = -1,
				.south = -1,
				.west = -1,
				.iMask = ITEM_PHONE | ITEM_ROCK,
				.hasPuzzle = 0

		},
		[6] = {
				.description = "\r\nYou enter a long hallway with mundane offices to the north and a window to the outside courtyard in the south.\n",
				.inspection = "\r\nTwo guards are standing by the doorway marked PORTAL. \r\nYou wont be able to get past without showing them ID, or a bit of deceit. \r\nYou notice that the window to the courtyard has exceptionally thin glass...\n",
				.north = -1,
				.east = -1, //make this open from guard dialogue
				.south = 5,
				.west = 4,
				.iMask = ITEM_PHONE | ITEM_GUN | ITEM_ROCK | ITEM_HANDS,
				.hasPuzzle = 3
		},
		[7] = {
				.description = "\r\nYou enter a dark room, lit only by low hanging overhead lights.\n",
				.inspection = "\r\nA door to the north is marked with a sign that reads:\r\nMAINTENANCE SECTOR\n\r\nThree large blast doors to the east seal the portal within. You're not getting in there.\n",
				.north = 1,
				.east = -1,
				.south = 8,
				.west = 6,
				.iMask = ITEM_PHONE,
				.hasPuzzle = 0
		},
		[8] = {
				.description =  "\r\nYou've entered the maintenance sector. All around you, workers move container after container of fuel for the portal.\n",
				.inspection = "\r\nYou spot the control room up on the east side of the room, it appears empty for the time being. \r\nIn the southern corner there's a stack of shipping containers with a gap small enough to fit through.\n",
				.north = 7,
				.east = 9,
				.south = 10,
				.west = -1,
				.iMask = ITEM_DISRUPTER | ITEM_PHONE,
				.hasPuzzle = 0
		},
		[9] = {
				.description = "\r\nYou entered the control room for the facility. \r\nAn array of buttons and switches is in front of you, with screens displaying the current diagnostic information regarding the portal.\n",
				.inspection = "\r\nDespite it being the most integral point in the facility, there's not a great place to hide the disrupter. \r\nSomeone's likely to pass by within the hour and spot anything you leave here.\n",
				.north = -1,
				.east = -1,
				.south = -1,
				.west = 8,
				.iMask = ITEM_DISRUPTER,
				.hasPuzzle = 0
		},
		[10] = {
				.description = "\r\nYou slip past the crates and find a dark little space with a cable running in the direction of the control center\n",
				.inspection = "\r\nOn further inspection you notice a spot to patch into the cable directly. \r\nIn a space like this, there's no chance someone's finding the disrupter before it goes off.\n",
				.north = -1,
				.east = -1,
				.south = -1,
				.west = 8,
				.iMask = ITEM_DISRUPTER,
				.hasPuzzle = 0
		}
};

Item itemList[] = {
		{"Disrupter", ITEM_DISRUPTER, bombLogic},
		{"Phone", ITEM_PHONE, phoneLogic},
		{"Badge", ITEM_BADGE, badgeLogic},
		{"Laser Pistol", ITEM_GUN, gunLogic},
		{"Rock", ITEM_ROCK, rockLogic},
		{"Hands", ITEM_HANDS, handsLogic}
};

void use(Item i, int8_t currentroomid, Player *p){
	if(map[currentroomid].iMask & i.id) {
		if (i.function != NULL){
			i.function(currentroomid, p);
		}
	}else{
		printf("\r\nThat item can't be used here.\n");
	}
}

void inventory(Player *p){
	printf("\r\nInventory:\n");
	for(int i = 0; i<6; i++){
		if(p->inventory[i] != NULL){
			printf("\r\n[%d] %s\n", i+1, p->inventory[i]->name);
		}else{
			printf("\r\n[%d] ???\n", i+1);
		}
	}
	printf("\r\nSelect an item to use (1-6)");
	printf("\r\n[q] Quit \n");

	char choice = get_input();
	if(choice >= '1' && choice <= '6'){
		int ind = choice - '1';

		if(p->inventory[ind] != NULL){
		    printf("\r\nYou used %s\n", p->inventory[ind]->name);
		    use(*(p->inventory[ind]), p->currentroomid, p);
		}else{
			printf("\r\nYou don't have that item.");
			printf(map[player.currentroomid].description);
		}

	}else if(choice == 'q'){
		printf("\n\r%s", map[p->currentroomid].description);
	}
}

void display_map(int currentRoom) {
    printf("\r\n--- FACILITY MAP ---\r\n");
    printf("Legend: [P]=You  [i]=Item Available\r\n\r\n");

    // Room 1: Outside Perimeter
    printf(" +---------------------------------------+\r\n");
    printf(" |              [   1   ]                |\r\n");
    printf(" |              [   %c   ]                |\r\n", (currentRoom == 1) ? 'P' : ' ');
    printf(" +----------------------|----------------+\r\n");
    printf("                        |\r\n");

    // Main Row: 0, 3, 4, 6, 7, Portal
    printf(" [0]   [3i] [4] [  6  ] [7] [Portal]\r\n");
    printf(" [%c] - [%c]-[%c]-[  %c  ]-[%c]-[  %c   ]\r\n",
            (currentRoom == 0) ? 'P' : ' ',
            (currentRoom == 3) ? 'P' : ' ',
            (currentRoom == 4) ? 'P' : ' ',
            (currentRoom == 6) ? 'P' : ' ',
            (currentRoom == 7) ? 'P' : ' ',
            (currentRoom == 11) ? 'P' : ' ');

    // The Courtyard (Room 5) and connection to Room 8
    printf("  |     |      [  5  ]      |\r\n");
    printf(" [2i]    +------[  %c  ]------[ 8 ]\r\n", (currentRoom == 5) ? 'P' : ' ');
    printf(" [%c]           Courtyard    | %c |\r\n",
            (currentRoom == 2) ? 'P' : ' ',
            (currentRoom == 8) ? 'P' : ' ');
    printf("                            [---]\r\n");

    // Rooms 9 and 10
    printf("                              |\r\n");
    printf("                          [ 9 ][10]\r\n");
    printf("                          [ %c ][ %c ]\r\n",
            (currentRoom == 9) ? 'P' : ' ',
            (currentRoom == 10) ? 'P' : ' ');

    printf("\r\n--------------------\r\n");
}

void move(Player *p, char direction){
	Room current = map[p->currentroomid];
	int8_t next = -1;

	switch(direction){
	case 'n': next = current.north; break;
	case 'e': next = current.east; break;
	case 's': next = current.south; break;
	case 'w': next = current.west; break;
	}

	if(next != -1){
		p->currentroomid = next;
		printf("%s\n", map[next].description);
	}else {
		printf("\r\nYou cannot go in that direction.\n");
	}
}

void exploration(char input, Player *p){
	switch(input){
		case 'n': case 'e': case 's': case 'w':
			move(&player, input);
			break;
		case 'i':
			printf("\n%s\n", map[player.currentroomid].inspection);
			if (p->currentroomid == 2){
				printf("\r\nYou picked up the rock.\n");
				p->inventory[4] = &itemList[4];
			}
			if (map[player.currentroomid].hasPuzzle > 0){
				inPuzzle = 1;
				if(map[player.currentroomid].hasPuzzle == 1){
					if(p->difficulty == 0){
					printf("\r\nIn the panel there are 3 wires, [r]ed, [y]ellow, and [b]lue, which do you pull first?\n");
					}else if(p->difficulty ==  1){
						printf("\r\nIn the panel there are 4 wires, [r]ed, [y]ellow, [b]lue, and [p]urple, which do you pull first?\n");
					}
				}else if(map[player.currentroomid].hasPuzzle == 2){
					printf("\r\nYou speak to the guard at the front desk:\n");
					printf("\r\nGood morning, just swipe your badge on the left over there.\n");
					printf("\r\n1. I left my badge at home today, any chance I can get a new one?\n");
					printf("\r\n2. I don't have a badge, I don't work here.\n");
				}else if(map[player.currentroomid].hasPuzzle == 3){
					if(p->dangerstate == 0){
						printf("\r\nYou speak to the two guards\n");
						printf("\r\nHey pal, got a badge on you?");
						printf("\r\n1. No, I don't have one, the guy at the front said I could just head back\n");
						printf("\r\n2. I don't have one, can I just get past?\n");
					}else if(p->dangerstate == 1){
						printf("\r\nDon't you move! I blow you're head off where you stand!\n");
						printf("\r\nYou're running low on options here, Try using an item.\n");
						inPuzzle = 0;
					}
				}
			}
			break;
		case 'h':
			printf("\r\nCommands:\r\n[n,e,s,w] Move in cardinal direction\r\n[i] Inspect Room, enter puzzle if applicable\r\n[u] Use Item Menu\r\n[q] Quit out of puzzle\r\n[m] Display map\n");
			break;
		case 'u':
			inventory(&player); break;
		case 'm':
		    display_map(p->currentroomid);
		    break;
	}
}

void rockLogic(int8_t id, Player *p){
	if(id == 2){
		printf("\r\nYou throw the rock at the fence and miss, it super heats and explodes sending rock shrapnel through your body.\n");
		p->isAlive = 0;
		p->endCode = 4;
	}else if(id == 5){
		printf("\r\nYou throw the rock through the window and see two security guards inside rush to see what happened.\n");
		map[6].east = 7;
		//set way from 6->7 open
	}else if(id == 6){
		printf("\r\nYou throw the rock through the window in front of everyone, and the guards immediately apprehend you.\n");
		p->isAlive = 0;
		p->endCode = 4;
	}
}

void phoneLogic(int8_t id, Player *p){
	if(id == 0){
		printf("\r\nYou receive a message as follows:\nWHAT ARE YOU DOING ON YOUR PHONE? GET THE HELL IN THERE.\n");
	}else if(id == 1 && p->difficulty == 0){
		printf("\r\nYou send a picture of the panel to Gemini pro and it says the following:\nDISCONNECT THE WIRES IN THE ORDER RED, BLUE, YELLOW\n");
	}else if(id == 1 && p->difficulty == 1){
		printf("\r\nYou send a picture of the panel to Gemini pro and it says the following:\nDISCONNECT THE WIRES IN THE ORDER RED, PURPLE, YELLOW, BLUE\n"); //this is supposed to be wrong
	}else if(id == 2){
		printf("\r\nYou quickly slide your phone into the fence and redirect the laser to the power supply for the fence, disabling it.\n");
		map[2].east = 5;
		map[5].west = 2;
		//set way from 2->5 and 5->2 open
	}else if(id == 6 && p->dangerstate == 1){
		printf("\r\nYou pull out your phone and open instagram reels to scroll for a moment and the guards, confused, open fire.\n");
		p->isAlive = 0;
	}else if(id == 8 && p->dangerstate ==1){
		printf("\r\nYou pull out your phone to check the weather, giving the guards enough time to catch up to you.\n");
		p->isAlive = 0;
	}else{
		printf("\r\nYou open the weather app on your phone in an attempt to not draw any attention to yourself\n");
	}
}

void bombLogic(int8_t id, Player *p){
	if(id == 8){
		printf("\r\nYou plant the disrupter in the middle of the sector with tens of on-lookers. With no time to spare you set it to go off in a few minutes.\n");
		p->isAlive = 0;
		p->endCode = 3;
	}else if(id == 9 && p->dangerstate == 0){
		printf("\r\nThere's no good place to hide the portal disrupter in the control room. You arm it in the back corner and set it to trigger in 30 minutes, giving you enough time to leave and not enough for an employee to notice.\n");
		p->isAlive = 0;
		p->endCode = 2;
	}else if(id == 9 && p->dangerstate == 1){
		printf("\r\nYou plant the disrupter in a panic. With little time remaining before guards arrive, you shoot the device.\n");
		p->isAlive = 0;
		p->endCode = 3;
	}else if(id == 10 && p->dangerstate == 0){
		printf("\r\nYou plant the disrupter, set to go off in a few days.\n");
		p->isAlive = 0;
		p->endCode = 1;
	}else if(id == 10 && p->dangerstate == 1){
		printf("\r\nYou plant the disrupter in a panic. With no time remaining before guards arrive, you shoot the device.\n");
		p->isAlive = 0;
		p->endCode = 3;
	}
}

void gunLogic(int8_t id, Player *p){
	if(id == 6){
		printf("\r\nYou shoot both guards before they have time to react.\n");
		map[6].east = 7;
		//make path from 6->7 open
	}
}

void badgeLogic(int8_t id, Player *p){
	if(id == 5){
		printf("\r\nYou scan the badge on the scanner for the door to the east and it opens with a welcoming chime.\n");
		map[5].east = 7;
		//make path from 5->7 open
	}
}

void handsLogic(int8_t id, Player *p){
	if(id == 2 && p->difficulty == 0){
		printf("\r\nYou kick the broken piece of the fence and it falls over with a satisfying thud.\n");
		map[2].east = 5;
		map[5].west = 2;

		//make path from 2->5 open
	}else if(id == 2 && p->difficulty == 1){
		printf("\r\nYou kick the broken piece of the fence and it creates an sudden flash of light that blinds you. \r\nAs you fall to the ground, alarms sound and guards rush to apprehend you.\n");
		p->isAlive = 0;
		p->endCode = 4;
	}else if(id == 3 && p->difficulty == 0){
		printf("\r\nYou knock out the security guard in a single hit to the jaw. \r\nHe falls to the ground and you take his badge and his laser pistol.\r\nYou have gained the BADGE and the LASER PISTOL");
		p->inventory[2] = &itemList[2];
		p->inventory[3] = &itemList[3];
		map[3].east = 4;
		p->dangerstate = 1;
		//add badge and laser pistol to inventory
	}else if(id == 3 && p->difficulty == 1){
		printf("\r\nYou attempt to fight the guard but he proves to be a worthy foe, taking you down.\n");
		p->isAlive = 0;
		p->endCode = 4;
	}else if(id == 6){
		printf("\r\nYou take on both guards at the same time and get taken down with ease.\n");
		p->isAlive = 0;
		p->endCode = 4;
	}
}

void wires_puzzle(Player *p, char input){
	if(map[1].east == 7){
		printf("\r\nThe door is open\n");
		inPuzzle = 0;
		return;
	}
	if(p->difficulty == 0 && p->puzzleStep == 0){
		if(input == 'r'){
			printf("\r\nThat appears to have worked, which next? [y]ellow, or [b]lue?\n");
			p->puzzleStep = 1;
		}else{
			printf("\r\nThe panel explodes with a flash of light and guards rush to apprehend you.\n");\
						p->isAlive = 0;
						p->endCode = 4;
						inPuzzle = 0;
		}



	}else if(p->difficulty == 0 && p->puzzleStep == 1){
		if(input == 'b'){
			printf("\r\nThat appears to have worked, which next? [y]ellow\n");
			p->puzzleStep = 2;
		}else{
			printf("\r\nThe panel explodes with a flash of light and guards rush to apprehend you.\n");\
						p->isAlive = 0;
						p->endCode = 4;
						inPuzzle = 0;
		 }
	}else if(p->difficulty == 0 && p->puzzleStep == 2){
		if(input == 'y'){
			printf("\r\nThe door opens with a welcoming chime.");
			map[1].east = 7;
			p->puzzleStep = 0;
			inPuzzle = 0;
		}
	}

	if(p->difficulty == 1 && p->puzzleStep == 0){
		printf("\r\nIn the panel there are 4 wires, [r]ed, [y]ellow, [b]lue, and [p]urple, which do you pull first?\n");
				if(input == 'p'){
					printf("\r\nThat appears to have worked, which next? [r]ed, [y]ellow, or [b]lue?\n");
					p->puzzleStep = 1;
				}else{
					printf("\r\nThe panel explodes with a flash of light and guards rush to apprehend you.\n");\
								p->isAlive = 0;
								p->endCode = 4;
								inPuzzle = 0;
				}
	}else if(p->difficulty == 1 && p->puzzleStep == 1){
		if(input == 'r'){
			printf("\r\nThat appears to have worked, which next? [y]ellow, or [b]lue?\n");
			p->puzzleStep = 2;
		}else{
			printf("\r\nThe panel explodes with a flash of light and guards rush to apprehend you.\n");\
						p->isAlive = 0;
						p->endCode = 4;
						inPuzzle = 0;
		}
	}else if(p->difficulty == 1 && p->puzzleStep == 2){
		if(input == 'b'){
			printf("\r\nThat appears to have worked, which next? [y]ellow\n");
			p->puzzleStep = 3;
		}else{
			printf("\r\nThe panel explodes with a flash of light and guards rush to apprehend you.\n");\
						p->isAlive = 0;
						p->endCode = 4;
						inPuzzle = 0;
		}
	}else if(p->difficulty == 1 && p->puzzleStep == 3){
		printf("\r\nThe door opens with a welcoming chime\n");
		map[1].east = 7;
		p->puzzleStep = 0;
		inPuzzle = 0;
	}
}


void lobby_dialogue(Player *p, char input){
	if(map[0].east == -1){
		printf("\r\nWhat did I tell you? Get out of here!\n");
		inPuzzle = 0;
		return;
	}else if(map[3].east == 4){
		printf("\r\nGo right on ahead\n");
		inPuzzle = 0;
		return;
	}
	if(p->puzzleStep == 0){
		if(input == '1'){
			printf("\r\nI can't make you a new one, but I'll swipe you through.\n");
			printf("\r\n1. Thanks\n");
			printf("\r\n2. *Say nothing*\n");
			p->puzzleStep = 1;
			map[3].east = 4;
		}else if(input == '2'){
			printf("\r\nYou can't be in here, you're gonna have to leave. \n");
			map[0].east = -1;
			inPuzzle = 0;
			p->puzzleStep = 0;
		}
	}else if(p->puzzleStep == 1){
		if(input == '1'){
			printf("\r\nNo problem, hey and if those guys down the hall give you trouble, tell 'em Orzino at the front OK'd you.");
			inPuzzle = 0;
			p->puzzleStep = 0;
		}else if(input == '2'){
			inPuzzle = 0;
			p->puzzleStep = 0;
		}
	}
}

void guard_dialogue(Player *p, char input){
	if(p->puzzleStep == 0 && p->dangerstate == 0){
		if(input == '1'){
			printf("\r\nOh yeah? What's his name then?");
			printf("\r\n1. Braxzi");
			printf("\r\n2. Orzino");
			printf("\r\n3. Yilnrag");
			p->puzzleStep = 1;
		}else if(input == '2'){
			printf("\r\nOf course not! How'd you even get back here? Get the hell out!");
			p->puzzleStep = 0;
			map[4].east = -1;
			inPuzzle = 0;
			p->puzzleStep = 0;
		}
	}else if(p->puzzleStep == 1 && p->dangerstate == 0){
		if(input == '1'){
			printf("\r\nThat's not even a real name! How do you even get back here? Get out!");
			map[4].east = -1;
			p->puzzleStep = 0;
			inPuzzle = 0;
		}else if(input == '2'){
			printf("\r\nAlright fine, head on through.");
			printf("\r\nThe path to the east is now open.");
			map[6].east = 7;
			p->puzzleStep = 0;
			inPuzzle = 0;
		}else if(input == '3'){
			printf("\r\nWho is that? Get outta here!");
			map[4].east = -1;
			p->puzzleStep = 0;
			inPuzzle = 0;

		}
	}
}

const char malePortrait[] = {
"==============+*#+++***#*#####%%%%%%%@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"========-----=+*=====+++++++++++***###%%@@@@@@@@@@@@@@@@@@@@\n\r"
"==-----------=+++++============++++++**#%@@@@@@@@@@@@@@@@@@@\n\r"
"-------------=++++++++=+++++++++++++++*##%@@@@@@@@@@@@@@@@@@\n\r"
"-------------=++++++++++++++++++++++++***#%%@@@@@@@@@@@@@@@@\n\r"
"-------------===================+++++++***#%%@@@@@@@@@@%%%@@\n\r"
"-------------==================+=+++++++****#%%%%%%%%%%%%%%@\n\r"
"-------==+++-===+=================+++++++*****###########%%@\n\r"
"---===++*#@@@@@%*++==+++==+++======++++++++****###########%@\n\r"
"==+++*##%@@@@@@@@@#++#@@@@@@@%@@@@#++++++++++**#%%%%%##%@##%\n\r"
"+*###%%%%@@%%@@@@@@**%@@@@@@@@@@@@@@*++*#%##**************#+\n\r"
"###%%%%%=+@@%@@@@@%==*@@@@@@@@@@@@@@%*+++++++++******#%#*#*+\n\r"
"%%%%%%+--=%%@@@@@%+==+#@@@@@@@@@@@@@*++++++++++****==+#**###\n\r"
"##%%#=====*%@@@@@+==+++%@@@@@@@@@@@%+++++++++*****+==*##*###\n\r"
"%%%*==+**#=-**##*==++++++#%@@@@%%#*+++++++********+=+*#####+\n\r"
"**+=+**##---=+++=-==+++++++++****++++++++*******##===+*#*#+-\n\r"
"+==+**#*-----++++=+++=++*++++++=+++++++*********%#====*#*+--\n\r"
"+=+**#+-------++***##%***++++++++++**++****+***#%%+===+#+---\n\r"
"***##=--------=+=***+++++===++++++++**********#%@%+=--=*@%=-\n\r"
"####=----------===+++=========++++++++++++++++*%%#+----=#@@+\n\r"
"#==-----------==++++++========++++++++++++==-----=======+%@%\n\r"
"---------------*%####%%##*++++++++++++++*==+===----==+==++%@\n\r"
"----------------+*********+++++++++++***=====+======+++++++#\n\r"
"-----------------*********++*+++**++****===**+======++++++**\n\r"
"-----------------=++++++++****++++****#+===+*==-=====+++++**\n\r"
"------------------=++++=+++++++*****#%%+=+++*=----===+++++**\n\r"
"-----======+++***#*++++++++++***##%%###+=*+++==---===++++***\n\r"
"%%%%%%%%%%%%%%%%%%%%#*******##%%########*##+=========++++**#\n\r"
"%%%%%%%%%%%%%%%%%%%%%%%%@@@@@@@@%##########*+==========++++#\n\r"
"%%%%%%%%%%%%%%%%%%%%%%@@@@%@@@@@@@@%###%@@@@+==++===--==+%%%\n\r"
"%%%%%%%%%%%%%%%%%%%%%@@@@%%%@@@@@@@@%@@@@@@@#++++===--+%%%%%\n\r"
"%%%%%%%%%%%%%%%%%%%%@@@@@%%%%@@@@@@@@@@@@@@@@%**+==-=#%%%%%%\n\r"
"%%%%%%%%%%%%%%%%%%@@@@@%%%%%%@%%%%%@%@@@@@@@@%#*+==#%%%%%%%%\n\r"
"%%%%%%%%%%%%%%%%%@@@@@%@%%%@@@%%%%%@@@@@@@@@@@@%*#%%%%%%%%%%\n\r"
"%%%%%%%%%%%%%%%%@@@@%%%%%%@@@@@%@%@@@@@@@@@@%%%%%%%%%%%%%%%%\n\r"
"%%%%%%%%%%%%%%%@@%@@%%%%%@@@%%%%%%%%%@@@@@%*#@%%%%%%%%%%%%%%\n\r"
"%%%%%%%%%%%%%%@@@@%%@@@%%%@%%%%%%%%@@@@@@@@@@%%%%%%%%%%%%%%%\n\r"
"%%%%%%%%%%%%@@@@@@@%%%@@@%%%%%%%%%@@@@@@%%%%%%%%%%%%%%%%%%%%\n\r"
"%%%%%%%%%%%@@@@@@%%%%%%%@@%%%%%%%%@@@@@%%%%%%%%%%%%%%%%%%%%%\n\r"
"%%%%%%%%%%@@@@@%%%%%%%%%%%%%%%%%%%@@@@@%%%@@%%%%%%%%%%%%%%%%\n\r"
"%%%%%%%%%@@@%@@@%%%%%%%%%%%%%%%%%%%@@@@%%%@@@@%%%%%%%%%%%%%%\n\r"
"%%%%%%%%@@@@@%@@%%%%%%%%%%%%%%%%%%@@@%%%@@@%%%@@%%%%###%%%%%\n\r"
"%%%%%%%@@@@@@@%@@@%%%%%%%%%%%%%%%@@@@@@@@@%%%%%%@@%%%%@@@%%%\n\r"
"%%%%%%@@@@@%%@@%%@@%%%%%%%%%%%%%%@@@@@@@@%%%%%%%%%@@@@@@@@@@\n\r"
"%%%%%@@@@@%%%%@@@%@@@%@%%%%%%%%%%@@@@@@@%%%%%%%%%%%@@@@@@@%%\n\r"
"%%%%@@@@@%%%%%%%@@%%@@@%%%%%%%%%%@@@@%@%%%%%%%%%%@@@@@@@@@@%\n\r"
"%%%@@@@@@%%%%%%%%@@@%@%%%%%%%%%%%@@@@@@%%%%%%%%%@@@@%@@@@@@@\n\r"
"%@@@@@@@%%%%%%%%%%@@@@%%%%%%%%%%%@@@@@%%%%%%%%%@@@@%@@@@@@@@\n\r"};

const char femalePortrait[] = {
"@@@@@@@@@@@@@@@%%%%%@@%@%%@@@@@@@@@@#=================++++++\n\r"
"@@@@@@@@@@@@@@@@@@@@%@%%**#@%#%@%@@@@#===================+++\n\r"
"@@@@@@@@@@@@@%%###*****++#%#*##+*#@%@%=====================+\n\r"
"%%#@@@@@@@@@@%###***++++++===++++*#%@%======================\n\r"
"#*%#@@@@@@@@%%###**+++++======++++**%+======================\n\r"
"**%@@@@@@@%%###****+++++======++++**+=======================\n\r"
"+*%@@@@@@%###*****+++========+++++**========================\n\r"
"**%#%%@@%#*******#**++**+===+++++**+========================\n\r"
"#*#%%%@%#****+++****+++**##**+++++*=========================\n\r"
"%*##%%%%##***++==+@@%*+*****+***#%%=========================\n\r"
"@@%##%%###***++===+**++#*++++*###+==========================\n\r"
"#@%%%######***++====++++====+##+#+==========================\n\r"
"@@%%########***++===========+**+============================\n\r"
"@@%%#########***++===++++++=++*====@%%======================\n\r"
"@@%%#########***++++++**++==+++==%@@@@*%#*==================\n\r"
"%@@%%########***++++==***%*+++====%@@@%@**==================\n\r"
"%#@%%%########***++++++++*#*+=====@@@%@@*@==================\n\r"
"####@%%%######******+++****+=====*@@@@@##*==================\n\r"
"#****%@@%######***++==+*##=======%@@@%@*%===================\n\r"
"*#**###@@@%####****##***+========@@@@@@*%===================\n\r"
"####*##%%@@@%#*******##=========#@@@@@#%*===================\n\r"
"%%%###**##%#=*%#**++**==========%@@@@@+%====================\n\r"
"%##*********+===*###*===========@@@@@@%%====================\n\r"
"##****++++++++*================#@@@%@@%%%===================\n\r"
"****++++====+++*===============@@@@@@%%%%@%#*===============\n\r"
"***+++=======+++*=============+@@@@@@@%%%***#+==============\n\r"
"**+++========+++#+============#@@@%@@@@*++++=*==============\n\r"
"++++========++++##===========*@@@@@@@%*+=+*=++=+============\n\r"
"+++=========+++*##+==========@@@@@@@@#+=++++%=#**+==========\n\r"
"++=========++++**##*========*@@@@@@@%*==+**%+%*+++==========\n\r"
"++=========+++***##%%*======@@@@@@@@%+==%@@#*#===++**+======\n\r"
"++========++++*#+*##%%%====+@@@@@@@@#+==%@**+=*#+++==+======\n\r"
"++========+++**#+++*#%%%#==@@@@@@@@@#+=+*#++=+++=*==++*=====\n\r"
"+++=======+++**#*++++#%%@@*@@@@@@@@@#*+##+==+++==#%+==++====\n\r"
"++++=====+++**+#*++++++#@@@@@@@@@@@@%#**#*+=++=++++==+%#+===\n\r"
"++++++++++++**+*#++++++++%@@@@@@@@@%%#****++++++++==+%#=++==\n\r"
"+++++++++++***+*#***********%@@%#@@@%%#****+=+++++=+%%#+====\n\r"
"++++++++++*+**********++++++*#@@%@#%%%#*****+++++=++%#======\n\r"
"++++++++++++**************+*+*#@@#=+%%##****+++++==+%#======\n\r"
"++++++++++++*********+***++****%@#++%@%#****+++++==*++======\n\r"
"++++++++++++**+*********++***++#%*==#%#****++++++++=========\n\r"
"+++++++++++*********+**+****+*+#%==%%##**+++++++++==========\n\r"
"++==+++++++********************#**##**#**+=+===++===========\n\r"
"++==++++++*******************##%#******+===+++++============\n\r"
"+==++++++***#**************#%#***++++++===++++==============\n\r"
"+++++++++**#########***##%%%#**+++++====++++================\n\r"
"++++++++***###########%%%%#**++++====++++*==================\n\r"
"+++++++************#%%%###**+++===++++**+===================\n\r"
"++++++****####%%%%%%###****++===++++*+*+====================\n\r"};

const char endScreen[] = {
"@@@@@@@@@@@@@@@@%%@@@@@@@@@@@@@@@%@#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@%@@@@%%#%@@@@@@%%%#%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@@%%%*#+#%@@@@%%%%%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@%%%%#*+*#@%@@%#%#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@%#%%#+=+#%%%%%%%%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@%#@@@@@@@#%#%**#*-==#%%%*%#%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@%%@@@@@@@%*+##*-=:==*#####%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@%%%%@%#%%%=-+-....+*#**#%%%%########%%@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@%#+*##%+=+*=:.....:==++++=:.......:+**++*#%@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@%*+*#+:==:..........-=-.........=********#+%@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@%+=-=-=:.........::-..-:+....*************#@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@%#+-:..:=-.........:::-.--...+*++*+=********#@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@%#=....-=-.........:..::--..=++=+***-+#*++**#+*%@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@=%%*+:.....:**:........:++*+++***=**+*****+*#***--@@@@@@@@@@@@\n\r"
"@@@@@@@@@@#+@#*+=:........:.......:-+++*++*****++**+=+=+#*==+#@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@%%*+=:.......:::-..:=+=-++*+**********==+**+#+*+*#%@@@@@@@@@@\n\r"
"@@@@@@@@@@%#*+*#**+=...::-----=++***+************+=*#######*++*%@@@@@@@@@\n\r"
"@@@@@@@@@@##%%@%#*+=.:*+--=**++*=+-+==+********##+=#+-+##+++**+#@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@##+*:.*++*+++*+**++++*++********###+---==+++=+*#%%@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@##**+.+=**+******************#####*=-======+==+*#%@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@%##***-***+**************########+=========+==+*#%@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@####*##-*##*******##*###########*----=====++*+**%%@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@#%#####****=#################*#%%+=++++++++****+#%@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@%#######=:--==#################%#*+++**********#@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@%######=::--::-*#######%%%%%%%%%%%*+##%%%*****#%@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@%#####=-++======-#%%%%%%%%%%%%%%%%%%%%%%%****%@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@%+%####%:++++++++**-#%%%%%%%%%%%%%+++++=*%***#@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@%%#####--++++++=++==-=%%%%%%%%%%%%%%%%%***%@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@@@%%#####--++==++====*%%%%%%%%%%%%%%%%#+#%@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@@@@%%####*:=*++====+*%%%%%%%%%%%%%%%%%#%%@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@@@@@@%%#=#==+*+++#%%%%%%%%+%%%%%%%%%%#%@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@@@@@@@@%%%#+***#%%%##%%%%%%%%%%%%%%%@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@@@@@@@@@@@%%%%%#######%%%%%%%%%%%%@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@%##%%%%%##%%@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"
"@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@\n\r"};
