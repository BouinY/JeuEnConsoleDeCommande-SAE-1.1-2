#include <stdio.h>
#include "board.h"
#include <stdbool.h>

/**
 * \file main.c
 *
 * \brief This SAE graphical interface.
 *
 *
 * \author Bouin Yohan
 *
 */
 
 /**
 * \mainpage SAE 1.1
 * \section Goal of this SAE
 * Make a two player game.
 *
 * \subsection general Simple set of rules
 *
 * The game is played by two players.
 * It is played on a board made of _cells_, 
 * Base game board is a seven columns by eight lines square grid, 
 *
 * Each player has a single piece, his king  , that is initially placed on the middle cell of the bottom row or top row.
 * 
 * Players alternate turns first moving their king to an adjacent cell, then disabling an unoccupied cell from the board.
 * 
 * If the player's king as no mouvement available the player looses the game.
 *
 * \subsection variations Variations
 *  
 *  Two alternate versions of the game are proposed:
 *   
 *  * the first one, the hex variation, is simply played on a board of hexagonal cells
 *    organized along a diamond whose side is made of five cells.
 *    
 * 	* the second one, the ranged variation, is a version where each king is 
 *    allowed to kill a cell only if he could have reached it within at most 3 moves.
 *  
 * Both variations can be combined into a hex and ranged game.
 *
 * In hexagonal grids, here are the scheme that the column coordinates are defined :
 *
 * @verbatim
 
     / \ / \ / \
    | 0 | 1 | 2 | 
   / \ / \ / \ / \
  | 0 | 1 | 2 | 3 | 
 / \ / \ / \ / \ / \
| 0 | 1 | 2 | 3 | 4 |   
 \ / \ / \ / \ / \ /
  | 1 | 2 | 3 | 4 |   
   \ / \ / \ / \ /
    | 2 | 3 | 4 |   
     \ / \ / \ / 
       
 *@endverbatim
 *
 */

/**
 * @brief Show the given board for normal board.
 * @param board of the game.
 */

void show_board(struct board_s * board) {
	
	printf(" ");
	for (int j = 0; j < NB_COLS; j++) {
		printf("  %d ",j + 1);
	}
	printf(" \n ");
	
	for (int j = 0; j < NB_COLS; j++) {
		printf("+---");
	}
	printf("+\n");
		
	for (int i = 0; i < NB_LINES; i++) {
		
		printf("%d",i+1);
		for (int j = 0; j < NB_COLS; j++) {
				switch (get_content(board , i , j)) /*  */
				{
					case 0 :
						printf("|   ");
						break;
					case 1 :
						printf("| N ");
						break;
					case 2 :
						printf("| S ");
						break;
					case 3 :
						printf("| X ");
						break;
					}
		}
		printf("|\n ");
		
		for (int j = 0; j < NB_COLS; j++) {
			printf("+---");
		}
		printf("+\n");
	}
	
}

/**
 * @brief Show the given board for hexagonal board.
 * @param board of the game.
 */

void show_board_hex(struct board_s * board) {
	int size= HEX_SIDE;
	int row = 0;
	for(int i= HEX_SIDE-1;i>0;i--){	
		for(int j=0;j<i*2+1;j++) {
			printf(" ");
		}
		printf(" ");
		for(int j=0;j<size;j++) {
			printf("/ \\ ");
		}
		printf("\n");
		
		for(int j=0;j<i*2;j++) {
			printf(" ");
		}
		printf("%d|",row+1);
		for(int j=0;j<size;j++) {
			switch (get_content(board , row , j)) {
					case 0 :
						printf("   |");
						break;
					case 1 :
						printf(" N |");
						break;
					case 2 :
						printf(" S |");
						break;
					case 3 :
						printf(" X |");
						break;
			}
		}
		row++;
		printf("\n");
		size++;
	}
	
	for(int j=0;j<1;j++) {
		printf(" ");
	}
	printf(" ");
	for(int j=0;j<size;j++) {
		printf("/ \\ ");
	}
	printf("\n%d|",row+1);	
	for(int j=0;j<size;j++) {
		switch (get_content(board , row , j)) {
					case 0 :
						printf("   |");
						break;
					case 1 :
						printf(" N |");
						break;
					case 2 :
						printf(" S |");
						break;
					case 3 :
						printf(" X |");
						break;
		}
	}
	row++;
	printf("\n");
		
	for(int j=0;j<1;j++) {
		printf(" ");
	}
	printf(" ");
	for(int j=0;j<size;j++) {
		printf("\\ / ");
	}
	printf("\n");
	
	for(int i=1;i<HEX_SIDE;i++){
		size--;
		
			
		for(int j=0;j<i*2;j++) {
			printf(" ");
		}
		printf("%d|",row+1);
		for(int j=0;j<size;j++) {
			switch (get_content(board , row , j + i)) {
					case 0 :
						printf("   |");
						break;
					case 1 :
						printf(" N |");
						break;
					case 2 :
						printf(" S |");
						break;
					case 3 :
						printf(" X |");
						break;
			}
		}
		row++;
		printf("\n");
		
		for(int j=0;j<i*2+1;j++) {
			printf(" ");
		}
		printf(" ");
		for(int j=0;j<size;j++) {
			printf("\\ / ");
		}
		printf("\n");
	}

}

/**
 * @brief Show the winner of the game.
 * @param board of the game.
 * @param name of the 1st player.
 * @param name of the 2nd player.
 */

void show_winner(int winner,char name_north[], char name_south[]) {
	if (winner ==  1) {
		printf("The glorious victor of this amazing game is : %s \n",name_north);
	} else if (winner ==  2) {
		printf("The glorious victor of this amazing game is : %s \n", name_south);
	}
}

/**
 * @brief Show which player play this turn.
 * @param board of the game.
 * @param name of the 1st player.
 * @param name of the 2nd player.
 */

void show_turn(struct board_s * board,char name_north[], char name_south[]) {
	if (current_player(board) ==  1) {
		printf("Turn : %s, your N \n",name_north);
	} else if (current_player(board) ==  2) {
		printf("Turn : %s, your S \n",name_south);
	}
}

/**
 * @brief Verify if a mouvement is possible or not.
 * @param board of the game.
 * @param direction that will be tested.
 */

int check_available_direction(struct board_s * board, int values) {
	struct board_s * bis = copy_game(board); /* A copy is made to avoid damage on the main board*/
	int check;
	if (values > 5) { /* There is space in the choce of direction but not in the function, it is to offset the space */
		values--;
	}
	if (move_toward(bis , values - 1) == 0) { /* The mouvement is tested*/
			check = 0;
	} else {
			check = 1;
	}
	destroy_game(bis); /* Destroy the copy to gain memory */
	return check;
}

/**
 * @brief Show what direction can be choosed for normal board;
 * @param board of the game.
 */

void show_available_direction(struct board_s * board) {
	
	printf("+---+---+---+\n");
	for (int i = 2; i >= 0 ; i--) {
		for(int j = 1 ; j <= 3 ; j++) {
			printf("|");
			if (i*3 + j != 5) { /* Isolate the middle space */
				if(check_available_direction(board,i*3 + j) == 0) {
						printf(" %d ",i*3+j);
					} else {
						printf(" X ");
					}	
			}	else {
				printf(" * ");
			}
		}
		printf("|\n");
		printf("+---+---+---+\n");
	}
	
}

/**
 * @brief Show what direction can be choosed for hexagone;
 * @param board of the game.
 */

void show_available_direction_hex(struct board_s * board) {
	printf("   / \\ / \\ \n  ");
	for (int i = 2; i >= 0 ; i--) {
		if (i == 1) {
			printf(" / \\ / \\ / \\ \n");
		}
		
		for(int j = 1 ; j <= 3 ; j= j + 2) {
			printf("| ");
			if(check_available_direction(board,i*3 + j) == 0) {
					printf("%d ",i*3+j);
			} else {
				printf("X ");
			}
			if (i == 1 && j == 1) {
				printf("| * ");
			}	
		}
		
		printf("|\n");
		
		if (i == 1) {
			printf(" \\ / \\ / \\ / \n  ");
		}
		if ( i == 0) {
			printf("   \\ / \\ / \n");
		}
	}	
}
	
/**
 * @brief Make the player choose the direction they will go.
 * @param board of the game.
 * @param name of the 1st player.
 * @param name of the 2nd player.
 */

void direction_choice(struct board_s * board,char name_north[], char name_south[]){	
	show_turn(board,name_north,name_south);
	
	if (is_hex(board) == true) { /* Choose the good function depending on the form of the board*/
		show_available_direction_hex(board);
	} else {
		show_available_direction(board);
	}
	
	
	int choice = 0;
	int failcheck;
	
	while (true) {
		printf("Input your choice of direction : ");
		
		failcheck = scanf("%d", &choice);
		if (failcheck < 1) { /*Security to avoid crashing due to letter*/
			char dummy;
			scanf("%s",&dummy);
			printf("\n ERROR ! Invalid character.\n\n");
		} else {
		
			if (choice == 5) { /* The 5 is problematic so it is removed */
				choice -= 5;
			}
			
			if (choice > 5) { /* There is space in the choce of direction but not in the function, it is to offset the space */
				choice--;
			}
				
			if (move_toward(board , choice - 1) != 0) {
				printf("\n ERROR ! Please choose a possible value.\n\n");
			} else {
				break;
			}
		}
	}
}

/**
 * @brief Make the player choose the cell they disable.
 * @param board of the game.
 * @param name of the 1st player.
 * @param name of the 2nd player.
 */

void kill_cell_choice(struct board_s * board,char name_north[], char name_south[]){
	show_turn(board,name_north,name_south);
	printf("Choose a cell to disable.\n");
	
	int col = -1;
	int row = -1;
	int failcheck;
	
	while (true) {
		
		printf("Input the row : ");
		failcheck = scanf("%d", &row);
		if (failcheck < 1) { /*Security to avoid crashing due to letter*/
			char dummy;
			scanf("%s",&dummy);
			printf("\n ERROR ! Invalid character.\n\n");
		} else {
			
			printf("Input the collum : ");
			failcheck = scanf("%d", &col);
			if (failcheck < 1) { /*Security to avoid crashing due to letter*/
				char dummy;
				scanf("%s",&dummy);
				printf("\n ERROR ! Invalid character.\n\n");
			} else {
				
				if (kill_cell(board, row - 1, col - 1) != 0) {
					
					if (uses_range(board) == true) { 
						printf("\n ERROR ! This cell either doesn't exist, is occupied or too far.\n\n");
					} else {
						printf("\n ERROR ! This cell either doesn't exist or is occupied.\n\n");
					}
					
				} else {
					break;
				}
			}
		}
	}
}

/**
 * @brief Make the game start and play.
 * @param board of the game.
 * @param name of the 1st player.
 * @param name of the 2nd player.
 * @return the winner of the game.
 */
 
int game(struct board_s * board,char name_north[], char name_south[]){
	while (get_winner(board) == 0) { /*Run till there is a winner*/
		if (is_hex(board) == true) { /*Choose the function depending on the form of the board*/
			show_board_hex(board);
		} else {
			show_board(board);
		}
		direction_choice(board, name_north, name_south);
		
		if (is_hex(board) == true) { /*Choose the function depending on the form of the board*/
			show_board_hex(board);
		} else {
			show_board(board);
		}
		
		kill_cell_choice(board, name_north, name_south);
	}
	return get_winner(board);
}

/**
 * @brief Make the player choose their name or not.
 * @param where the will be writen the name of the 1st player.
 * @param where the will be writen the name of the 2nd player.
 */

void ask_name(char name_north[], char name_south[]) {
	int failcheck;
	int choice = 0;
	
	while (choice != 1 && choice != 2) {
		printf("Do you want to change name ?[1=Y/2=N] : ");
		failcheck = scanf("%d", &choice);
		if (failcheck < 1) { /*Security to avoid crashing due to letter*/
			char dummy;
			scanf("%s",&dummy);
			printf("\n ERROR ! Invalid character.\n\n");
		} else if (choice == 1 ) {
				printf("Please input your name 1st player : ");
				scanf("%31[\n]", name_north); /*Allow ANY character and limit name under 31 character*/
				scanf("%31[^\n]", name_north); /*Catch what is typed at the former line*/
				printf("Please input your name 2nd player : ");
				scanf("%31[\n]", name_south); /*Allow ANY character and limit name under 31 character*/
				scanf("%31[^\n]", name_south); /*Catch what is typed at the former line*/
		}
	}
}

/**
 * @brief Input the parameter of the game.
 * @return the board of the game with the rule.
 */
 
struct board_s * boot() {	
	int failcheck;
	int choice = 0;
	bool is_hex;
	bool use_range;
	
	while (choice != 1 && choice != 2) {
		printf("Activate hexagonal board ?[1=Y/2=N] : ");
		failcheck = scanf("%d", &choice);
		if (failcheck < 1) { /*Security to avoid crashing due to letter*/
			char dummy;
			scanf("%s",&dummy);
			printf("\n ERROR ! Invalid character.\n\n");
		} else if (choice == 1 ) {
			is_hex = 1;
		}
	}
	
	choice = 0;
	
	while (choice != 1 && choice != 2) {
		printf("Activate rule of range ?[1=Y/2=N] : ");
		failcheck = scanf("%d", &choice);
		if (failcheck < 1) { /*Security to avoid crashing due to letter*/
			char dummy;
			scanf("%s",&dummy);
			printf("\n ERROR ! Invalid character.\n\n");
		} else if (choice == 1 ) {
			use_range = 1;
		}
	}
	
	
	return new_special_game(is_hex,use_range);
}

int main(){
	struct board_s * board;
	char name_north[32] = "NORTH";
	char name_south[32] = "SOUTH";
	ask_name(name_north,name_south);
	board = boot();
	show_winner(game(board,name_north,name_south),name_north,name_south);
	destroy_game(board);
	return 0;
}
