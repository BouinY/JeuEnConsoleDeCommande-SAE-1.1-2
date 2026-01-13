#define KING_RANGE 3
#define NB_PLAYERS 2
#define MAX_DIMENSION 9
#define HEX_SIDE 5
#define NB_LINES 8
#define NB_COLS 7

#include <stdbool.h>
#include <stdlib.h>


/**
 * \file main.c
 *
 * \brief This SAE game wihout the graphical interface
 *
 *
 * \author Bouin Yohan
 *
 */
 
 /**
 * \mainpage SAE 1.2
 * \section Goal of this SAE
 * Make the second part (the base) of the two player game.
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
 * @brief Structure that holds the game.
 *
 * The size is based on the hexagon size even if the hexagon variant is not used
 */	
struct board_s {int game_board[HEX_SIDE*2-1][HEX_SIDE*2-1]; /**< board of the game */
	int	player_turn; /**< which player turn / Should only be 1 or 2*/
	bool i_hex;	/**< is hex variant */
	bool u_range; /**< uses range rule */
	};

/**
 * @brief Pointer to the structure that holds the game.
 */	
typedef struct board_s * board;

/**
 * @brief Game board number of columns.
 *
 * Column indices are given from 0 to NB_COLS - 1.
 */
#define NB_COLS 7

/**
 * @brief Game board number of lines.
 *
 * Line indices are given from 0 to NB_LINES - 1.
 */
#define NB_LINES 8

/**
 * @brief Game board sides for hexagonal boards.
 */
#define HEX_SIDE 5

/**
 * @brief Maximum dimension for all grids.
 *
 * All indices used in any rule set are ensured to be less than ::MAX_DIMENSION - 1
 * Therefore, ::MAX_DIMENSION must be no less than ::NB_COLS, ::NB_LINES and
 * 2 * ::HEX_SIDE - 1
 */
#define MAX_DIMENSION 9

/**
 * @brief number of players in the game.
 */
#define NB_PLAYERS 2

/**
 * @brief number of steps within which the king should be able 
 * to reach the target when using the ranged rule.
 */
#define KING_RANGE 3


/**
 * @brief the different types of cells.
 *
 * This set includes references to a 'none' type, which may be used on empty cells.
 */
enum cell_e {
  EMPTY, /**< no pieces */
  NORTH_KING, /**< _north_'s king*/
  SOUTH_KING, /**< _south_'s king*/
  KILLED, /**< once the cell has been killed */
};

/** simplified name */
typedef enum cell_e cell;

/**
 * @brief return codes for functions when they fail.
 *
 * * OK means the function ran smoothly
 * * ::OUT means coordinates where not on the grid
 * * ::BUSY means some cell that needed to be empty is actually occupied
 * * ::RULES means the move does not respect the rules.
 */
enum return_code {
  OK, /**< things went smoothly */
  OUT, /**< coordinates where not on the board or point to a killed cell */
  BUSY, /**< some cell that needed to be empty is actually occupied */
  RULES, /**< an action that does not respect the rules*/
};

/**
 * @brief the different players for further reference.
 * ::NO_PLAYER is used when informing that a cell is empty.
 */
enum players_e {
  NO_PLAYER, /**< None of the two players*/
  NORTH, /**< the first player, north*/
  SOUTH /**< the second player, south*/
};

/** simplified type name for the player */
typedef enum players_e player;

/**
 * @brief the directions that can be used for moving pieces.
 *
 * On a square grid, the relative positions are :
 * @verbatim
 *  ---------------
 *  | NW | N | NE |
 *  ---------------
 *  |  W | * |  E |
 *  ---------------
 *  | SW | S | SE |
 *  --------------- @endverbatim 

 *  On an hexagonal grid, they are:
 * @verbatim
 *     / \ / \
 *    | NW| NE|
 *   / \ / \ / \
 *  | w | * | E |  
 *   \ / \ / \ /
 *    | SW| SE|
 *     \ / \ / @endverbatim
 *
 **/

enum direction_e {
  SW, /**< towards increasing line numbers and decreasing column number**/
  S, /**< towards increasinstorage size of ‘temp’ isn’t knowng line numbers **/
  SE, /**< towards increasing line numbers and increasing column number**/
  W, /**< towards decreasing column numbers **/
  E, /**< towards increasing column numbers **/
  NW, /**< towards decreasing line numbers and decreasing column number**/
  N, /**< towards decreasing line numbers **/
  NE, /**< towards decreasing line numbers and increasing column number**/
};

/** simplified type name for the direction **/
typedef enum direction_e direction;

/**@{
 * @name Inner Function of board.c
 */

/**
 * @brief Initialize the board for a rectangle board.
 * @param game board that will be initialized.
 */
void create_rectangle_board(int game_board[HEX_SIDE*2-1][HEX_SIDE*2-1]) {
	for (int i = 0 ; i < HEX_SIDE*2-1; i++) {
		for (int j = 0 ; j < HEX_SIDE*2-1 ; j++) {
				game_board[i][j] = 3;
		}
	}
	
	for (int i = 0 ; i < NB_LINES ; i++) {
		for (int j = 0 ; j < NB_COLS ; j++) {
				game_board[i][j] = 0;
		}
	}
	
	game_board[0][NB_COLS / 2] = 1;
	game_board[NB_LINES - 1][NB_COLS / 2] = 2;
}

/**
 * @brief Initialize the board for a hexagon board.
 * @param game board that will be initialized.
 */
void create_hexagon_board(int game_board[HEX_SIDE*2-1][HEX_SIDE*2-1]) {
	for (int i = 0 ; i < HEX_SIDE*2-1 ; i++) {
		for (int j = 0 ; j < HEX_SIDE*2-1 ; j++) {
				game_board[i][j] = 3;
		}
	}
	
	for (int i = 0 ; i < HEX_SIDE ; i++) {
		for (int j = 0 ; j < HEX_SIDE + i ; j++) {
				game_board[i][j] = 0;
		}
	}
	for (int i = HEX_SIDE; i < HEX_SIDE*2 - 1 ; i++) {
		for (int j = 2; j <  HEX_SIDE*2 - (i - HEX_SIDE)  ; j++) {
				game_board[i][j + i - HEX_SIDE-1] = 0;
		}
	}
	
	game_board[0][HEX_SIDE/2] = 1;
	game_board[HEX_SIDE*2-2][HEX_SIDE*2-2-HEX_SIDE/2] = 2;
}



/**@{
 * @name Game creation/deletion functionalities.
 */

/**
 * @brief Defines a new empty board for starting a game.
 *
 * The first player is always ::NORTH
 * This makes a regular game, that is a game on a square grid with no range rule.
 * @return the newly created board
 */
board new_game(){
	board new_board = malloc(sizeof(struct board_s));	
	new_board->i_hex = false;
	new_board->u_range = false;
	new_board->player_turn = 1;
	create_rectangle_board(new_board->game_board);
	return new_board;
}

/**
 * @brief Defines a new empty board for starting a game with special rules.
 *
 * The first player is always ::NORTH
 * This makes a regular game, that is a game on a square grid with no range rule.
 * @param is_hex specifies whether the game should be played on an hexagonal grid
 * @param use_range specifies whether the rule should use the range special rule for killing
 * @return the newly created board
 */	
board new_special_game(bool is_hex, bool use_range) {
	board new_board = malloc(sizeof(struct board_s));
	new_board->i_hex = is_hex;
	new_board->u_range = use_range;
	new_board->player_turn = 1;
	if (new_board->i_hex == true) {
		create_hexagon_board(new_board->game_board);
	} else {
		create_rectangle_board(new_board->game_board);
	}
	return new_board;
}	

/**
 * @brief Makes a deep copy of the game.
 * @param original_game the game to copy.
 * @return a new copy fully independent of the original game.
 */	
board copy_game(board original_game){
	board new_board = malloc(sizeof(struct board_s));
	*new_board = *original_game;
	return new_board;
}


/**
 * @brief Delete the game and frees all associated memory.
 * @param game the game to destroy.
 */
void destroy_game(board game){
	free(game);
};

/**@}*/
	
/**@{
 * \name Accessing game data functionalities.
 */

/**
 * @brief states whether the game uses a hexagonal board
 *
 * @param game the game to consider
 * @return whether the game uses a hexagonal board.
 */	
bool is_hex(board game) {
	return game->i_hex;
}

/**
 * @brief states whether the game uses the ranged killing rule.
 *
 * @param game the game to consider
 * @return whether the game uses the ranged killing rule.
 */
bool uses_range(board game){
	return game->u_range;
}

/**
 * @brief return the player whose turn it is to play.
 *
 * Current player is ::NORTH at the beginning of the game.
 * This function allows to check whose turn it is to play,
 * including during the setting up of the game.
 *
 * @param game the game to consider
 * @return the current player in the game
 */	
player current_player(board game){
	return game->player_turn;
}

/**
 * @brief returns the content of the indicated place.
 *
 * If the request is misplaced, this function returns ::KILLED
 *
 * @param game the game from which to collect information
 * @param line the line number
 * @param column the column number
 * @return the player who has a piece on that place
 */	
cell get_content(board game, int line, int column) {
	if ( game->game_board[line][column] == 0 ) {
		return EMPTY ;
	} else if ( game->game_board[line][column] == 1 ) {
		return NORTH_KING ;
	} else if ( game->game_board[line][column] == 2 ) {
		return SOUTH_KING ;
	} else {
	return KILLED;
	}
}

/**
 * @brief Checks whether the game has a winner already
 *
 * A player wins when his opponent must move but has no neighboring cell available.
 *
 * @param game the game to test.
 * @return the winning player or ::NO_PLAYER if no player is winning.
 */
player get_winner(board game) {
	int loca_line = 0;
	int loca_column = 0;
	for (int i = 0 ; i < HEX_SIDE*2-1 ; i++) {
		for (int j = 0 ; j < HEX_SIDE*2-1 ; j++) {
			if (game->game_board[i][j] == game->player_turn) {
				loca_line = i;
				loca_column = j;
			}
		}
	}
	
	for (int i = -1; i < 2; i++) {
		for (int j = - 1 ; j < 2 ; j++) {
			if(game->i_hex == 1 && ( (j == 1 && i == -1) || (j == -1 && i == 1)) ) {
					/*Remove the 2 problematic case by stoping them */
			} else {
				if (loca_line + i  >= 0 && loca_line + i  <= HEX_SIDE*2-1 && loca_column + j >= 0 && loca_column + j <= HEX_SIDE*2-1) {
					if(get_content(game, loca_line + i, loca_column + j) == EMPTY ) {
						return NO_PLAYER;
					}
				}
			} 
		}
	}
	if (game->player_turn == 1) {
		return SOUTH_KING;
	} else
	return NORTH_KING;
}	

/**@}*/

/**@{
 * @name Inner Function of board.c
 */

/**
 * @brief look if you can kills a cell from the board, at the given line and column.
 *
 * The following ::return_code are used, in this priority order:
 * * ::RULES if he cannot
 * * ::OK if the removal is possible. 
 *
 * If the removal is successful, then the turn of the other player starts.
 * 
 * @param game the game where moves the piece
 * @param line the line number of the cell to killn1 et m1

 * @param column the column number of the cell to kill
 * @return a return code, ::OK if everything went smoothly
 */
enum return_code trace_the_path(board game, int line, int column){
	int loca_line = 0;
	int loca_column = 0;
	for (int i = 0 ; i < HEX_SIDE*2-1 ; i++) {
		for (int j = 0 ; j < HEX_SIDE*2-1 ; j++) {
			if (game->game_board[i][j] == game->player_turn) {
				loca_line = i;
				loca_column = j;
			}
		}
	}
	
	if (game->i_hex == false) {
		//First loop start	
		for (int i = -1; i < 2; i++) {
			for (int j = - 1 ; j < 2 ; j++) {
				if(line == loca_line + i && column ==  loca_column + j) {
					return OK;
				} else if(get_content(game, loca_line + i, loca_column + j) == EMPTY ) {
				//Second loop start	
					for (int k = -1; k < 2; k++) {
						for (int l = - 1 ; l < 2 ; l++) {	
							if(line == loca_line + i + k && column ==  loca_column + j + l) {
								return OK;
							} else if(get_content(game, loca_line + i + k, loca_column + j + l) == EMPTY ) {
							//Third loop start

								for (int n = -1; n < 2; n++) {
									for (int m = - 1 ; m < 2 ; m++) {
										if(line == loca_line + i + k + n && column ==  loca_column + j + l + m) {
											return OK;
										}
									}
								}
							//Third loop end	
							}						
						}
					}
				//Second loop end
				}	
			}
		} 
		//First loop end
	}
	if (game->i_hex == true) {
		//First loop start	
		for (int i = -1; i < 2; i++) {
			for (int j = - 1 ; j < 2 ; j++) {
				if( (j == 1 && i == -1) || (j == -1 && i == 1)) {
					/*Remove the 2 problematic case by stoping them */
				} else {
					if(line == loca_line + i && column ==  loca_column + j) {
						return OK;
					} else if(get_content(game, loca_line + i, loca_column + j) == EMPTY ) {
					//Second loop start	
						for (int k = -1; k < 2; k++) {
							for (int l = - 1 ; l < 2 ; l++) {
								if( (l == 1 && k == -1) || (l == -1 && k == 1)) {
									/*Remove the 2 problematic case by stoping them */
								} else {
									if(line == loca_line + i + k && column ==  loca_column + j + l) {
										return OK;
									} else if(get_content(game, loca_line + i + k, loca_column + j + l) == EMPTY ) {
									//Third loop start	
										for (int n = -1; n < 2; n++) {
											for (int m = - 1 ; m < 2 ; m++) {
												if( (m == 1 && n == -1) || (m == -1 && n == 1)) {
													/*Remove the 2 problematic case by stoping them */
												} else {	
													if(line == loca_line + i + k + n && column ==  loca_column + j + l + m) {
														return OK;
													}
												}
											}
										}
									//Third loop end	
									}
								}						
							}
						}
						//Second loop end
					}
				}	
			}
		} 
		//First loop end
	}

	
	return RULES;
}

/**@}*/

/**@{
 * \name Playing functionalities
 *
 */

/**
 * @brief moves the current player's king one step in the given direction
 *
 * The following ::return_code are used, in this priority order:
 * * ::RULES if the direction required is not a valid direction 
 *    or if the current player has moved already and is supposed to kill a cell
 * * ::OUT if the move would bring the piece out of the board or to a killed cell
 * * ::BUSY if the target cell is occupied by the opponent's king.
 * * ::OK if the move is successful. 
 * 
 * If the move is successful, then the second part of the player's turn starts, 
 * namely he should kill a cell from the board.
 * 
 * @param game the game where to move the piece
 * @param direction the direction where to move the piece
 * @return a return code, ::OK if everything went smoothly
 */	
enum return_code move_toward(board game, direction direction){
	int target_line = 0 ;
	int target_col = 0 ;
	int base_line = 0 ;
	int base_col = 0 ;
	for (int i = 0 ; i < HEX_SIDE*2-1 ; i++) {
		for (int j = 0 ; j < HEX_SIDE*2-1 ; j++) {
			if (game->game_board[i][j] == game->player_turn) {
				target_line = i;
				target_col = j;
				base_line = i;
				base_col = j;
			}
		}
	}
	if (game->i_hex == false) {
		if ( direction == S) {
			target_line += 1 ;
		}
		if ( direction == SW) {
			target_line += 1 ;
			target_col -= 1;
		}
		if ( direction == SE) {
			target_line += 1 ;
			target_col += 1;
		}
		if ( direction == E) {
			target_col += 1;
		}
		if ( direction == W) {
			target_col -= 1;
		}
		if ( direction == NW) {
			target_line -= 1 ;
			target_col -= 1;
		}
		if ( direction == NE) {
			target_line -= 1 ;
			target_col += 1;
		}
		if ( direction == N) {
			target_line -= 1 ;
		}
	}
	if (game->i_hex == true) {
		if ( direction == SE) {
			target_line += 1 ;
			target_col += 1;
		}
		if ( direction == SW) {
			target_line += 1 ;
		}
		if ( direction == E) {
			target_col += 1;
		}
		if ( direction == W) {
			target_col -= 1;
		}
		if ( direction == NW) {
			target_line -= 1 ;
			target_col -= 1;
		}
		if ( direction == NE) {
			target_line -= 1;
		}
		if ( direction == N) {
			return RULES ;
		}
		if ( direction == S) {
			return RULES ;
		}
	}
	
	if (target_line < 0 || target_line >= HEX_SIDE*2-1 || target_col < 0 || target_col >= HEX_SIDE*2-1) {
		return OUT;
	} else if (get_content(game, target_line, target_col) == NORTH_KING || get_content(game, target_line, target_col) == SOUTH_KING) {
		return BUSY;
	} else if (get_content(game, target_line, target_col) == EMPTY ) {
		game->game_board[base_line][base_col] = 0;
		game->game_board[target_line][target_col] = game->player_turn;		
		return OK;
	}
	return OUT;
}

/**
 * @brief kills a cell from the board, at the given line and column.
 *
 * The following ::return_code are used, in this priority order:
 * * ::RULES if the current player has to move before removing a cell 
 * * ::OUT if the cell is out of the board or killed already
 * * ::BUSY if the target cell is occupied by some player's king.
 * * ::RULES if the range rule is used and the player's king could no go to the target within three extra moves
 * * ::OK if the removal is successful. 
 *
 * If the removal is successful, then the turn of the other player starts.
 * 
 * @param game the game where to move the piece
 * @param line the line number of the cell to kill
 * @param column the column number of the cell to kill
 * @return a return code, ::OK if everything went smoothly
 */
enum return_code kill_cell(board game, int line, int column) {
	
	if (line < 0 || line >= HEX_SIDE*2-1 || column < 0 || column >= HEX_SIDE*2-1) {
		return OUT;
	} else if (get_content(game, line, column) == NORTH_KING || get_content(game, line, column) == SOUTH_KING) {
		return BUSY;
	} else if (get_content(game, line, column) == EMPTY ) {
		
		if (game->u_range == true) {
			if (trace_the_path(game , line , column) == RULES) {
				return RULES;
			}
		}
		
		game->game_board[line][column] = 3;
		
		if ( game->player_turn == 1) {
			game->player_turn = 2;
		} else {
			game->player_turn = 1;
		}
		
		return OK;
	} 
	return OUT;
}
	
/**@}*/	


