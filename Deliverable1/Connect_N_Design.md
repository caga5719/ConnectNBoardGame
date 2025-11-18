# Connect N Design Document

## Overview
This document describes the characteristics of a Connect N application that utilizes a QT user interface and a C++ backend. At the start of the game a player must select the number of rows and columns for the connect N board, and from then on they will be given 7 seconds to complete a turn. If the time for their turn runs out the opposing will receive that turn. The objective of this game is for each player (2 total) to connect a specified amount of disks of their respective color to in a row, vertically, or diagonally in at least 2 of 3 rounds. The players will be able to view leaderboards, configure attitional settings, utilize certain power ups, and quit the game (forefitting) at any time. 


****QT Classes, Methods, Implementations have not been planned out as I'm still experimenting to find the best approach to having an interacitve board with disk movement graphics. 

## High-Level Technical Details

## 1. Game

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Game(int num_of_disks_to_win)` | Game constructor that initializes a new game and create a board | Board::Board() |
| `bool loadPlayerCSV()` | Load current Leaderboard/player stats into score_map | none |
| `bool startGame()` | Uses existing or potentially creates players and hands off control to first player for their turn| Player::Player(), Game::LoadPlayerCSV(), Game::takeTurn(), StartDialog::StartDialog() |
| `bool takeTurn(Player* player)` | Hands control to player and updates statistics base on turn| Game::get_timer_turn_limit() |
| `bool endGame()` | End Game | none |
| `int get_num_disks() const` | Return the total number of disks used in the game by both players| none |
| `void set_num_disks(int num_disks)` | Set/Update the number of disks used by both players| |
| `int get_num_disks_to_win() const` | Return the number of Disks to win the game | none |
| `void set_num_disks_to_win(int num_disks_to_win)` | Set the number of Disks to win the game | none |
| `int get_timer_turn_limit() const` | Return the Turn Timer limit | none |
| `void set_timer_turn_limit(int timer_turn_limit)` | Set the Turn Timer Limit | none |
| `int get_current_round() const` |  Return the current round of the Game | none |
| `void set_current_round(int current_round)` | Set the current round of the Game | none |
| `const int get_MAX_ROUNDS() const` |  Return the Maximum # of rounds for the game | none |


**Data:**
- `int num_disks_` - Total number of disks required for the game
- `int num_disks_to_win_` - Number of disks required to win
- `vector<Player*> player_list_` - List of players in the game
- `int timer_turn_limit_` - Time limit for each turn
- `int player_turn_` - Current player's turn
- `int current_round_` - Current round number
- `int MAX_ROUNDS_` - Maximum number of rounds (will be set to 3)
- `map<Player*,int> score_` - Map of player scores
- `Board board_` - Game board object

---

## 2. Player  

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Player(std::string name, std::string color, int games_played, int games_won, double win_percentage)` | Player constructor that is called when a player need to be created or already exists in a DB (CSV)| none |
| `std::string get_name() const` | Retrieve the Player's name| none |
| `void set_name(std::string name)` | Set the Player's name | none |
| `std::string get_color() const` | Get the Player's color | none |
| `void set_color(std::string color)` | Set the Player's color | none |
| `int get_games_played() const` | Get the Player's # of games played | none |
| `void set_games_played(int games_played)` | Set the Player's # of games played | none |
| `int get_games_won() const` | Get the Player's # of games won | none |
| `void set_games_won(int games_won)` | Set the Player's # of games won | none |
| `double get_win_percentage() const` | Get the Player's win percentage | none |
| `void set_win_percentage(double win_percentage)` | Set the Player's win percentage | none |
| `bool get_clear_row_col_avail() const` | Get the Player's clear row/column of disks power up status | none |
| `void set_clear_row_col_avail(bool clear_row_col_avail)` | Set the Player's clear row/column of disks power up status  | none |
| `bool get_repl_opp_color_avail() const` | Get the Player's switch opponent color power up status  | none |
| `void set_repl_opp_color_avail(bool repl_opp_color_avail)` | Set the Player's switch opponent color power up status  | none |

**Data:**
- `string name_` - Player's chosen name
- `string color_` - Player's chosen color
- `int games_played_` - Games played
- `int games_won_` - Games won
- `double win_percentage_` - Player's win percentage
- `bool clear_row_col_avail_` - Status of Player's clear row or column of disks power up
- `bool repl_opp_color_avail_` - Status of Player's replace opponenet disk color power up
---

## 3. Board

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Board(int disksToWin)` | Board constructor that initializes the game board | none |
| `bool fillTileWithdisk(int x, int y)` | Fill specific Tile location on the boad while searching and rescurively updating all disks on a players path in relation to new disk location. | Disk::Disk(Player* player)|
| `bool clearRowOrCol(std::string axis, int index)` | Remove all Disks in a row or column on the board | none |
| `bool convertDiskColor(std::string color, int x, int y)` | Convert Disk of an opponent to current player's color | none |

**Data:**
- `Tile board_layout_[disksToWin+2][disksToWin+3]` - 2D array representing the board layout with tiles

---

## 4. Tile

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Tile()` | Tile constructor that initializes a new tile | none |
| `Tile* cloneTile(const Tile& tile, int x, int y)` | Prototype design to impelment tile cloning while only differing the location of the clone.  | none |
| `bool get_contains_disk() const` | Get disk containing status of tile | none |
| `void set_contains_disk(bool contains_disk)` | Set disk containing status of tile | none |
| `int get_board_x_coord() const` | Get x cooridinate of the Tile | none |
| `void set_board_x_coord(int board_x_coord)` | Set x cooridinate of the Tile | none |
| `int get_board_y_coord() const` | Get y cooridinate of the Tile | none |
| `void set_board_y_coord(int board_y_coord)` | Set y cooridinate of the Tile | none |

**Data:**
- `bool contains_disk_` - Whether the tile contains a disk
- `Disk* disk_` - Pointer to the disk on this tile (nullptr if empty)
- `int board_x_coord_` - X coordinate of the tile on the board
- `int board_y_coord_` - Y coordinate of the tile on the board

---

## 5. Disk

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `Disk(Player* player)` | disk constructor that initializes a new disk/disk | none |
| `std::string get_color_std() const` | Return color of the disk | none |
| `void set_color_std(std::string color)` | Update the color of the disk | none |
| `bool get_outer_horiz() const` | Return if disk is the outer most connected disk for a horizontal path and player | none |
| `void set_outer_horiz(bool outer_horiz)` | Set if disk is the outer most connected disk for a horizontal path and player | none |
| `bool get_outer_vertical() const` | Get if disk is the outer most connected disk for a given vertical path and player | none |
| `void set_outer_vertical(bool outer_vertical)` | Set if disk is the outer most connected disk for a given vertical path and player | none |
| `bool get_outer_diagonal() const` | Get if disk is the outer most connected disk for a given diagonal path and player | none |
| `void set_outer_diagonal(bool outer_diagonal)` | Set if disk is the outer most connected disk for a given diagonal path and player | none |
| `int get_horiz_path_count() const` | Get the total # of disks in the horizontal path of the current disk| none |
| `void update_horiz_path_count()` | Update/incrament the total # of disks in the horizontal path of the current disk | none |
| `int get_vertical_count() const` | Get the total # of disks in the vertical path of the current disk| none |
| `void update_vertical_count()` | Update/incrament the total # of disks in the vertical path of the current disk | none |
| `int get_diagonal_count() const` | Get the total # of disks in the diagonal path of the current disk| none |
| `void update_diagonal_count()` | Update/incrament the total # of disks in the diagonal path of the current disk | none |

**Data:**
- `string color_std_` - Color of the disk/disk
- `bool outer_horiz_` - Horizontal outer ring status
- `bool outer_vertical_` - Vertical outer ring status
- `bool outer_diagonal_` - Diagonal outer ring status
- `int outer_horiz_count_` - Count of horizontal outer ring connections
- `int outer_vertical_count_` - Count of vertical outer ring connections
- `int outer_diagonal_count_` - Count of diagonal outer ring connections

---

## 6. LeaderBoard (Dialog Box)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `LeaderBoard()` | LeaderBoard constructor that initializes the leaderboard | none |
| `bool updateLeaderBoard(vector<Player*> player_list_)` | Update the leaderboard CSV with updated players stats and organize by descending order of win percentage with the provided (updated) player list | none |
| `bool printLeaderBoard()` | Print the contents of the leaderboard CSV. | none |

**Data:**
- `File* leaderboard_` - CSV file containing leaderboard data

---

## 7. StartGame (Dialog Box)

| Method | What it does | Calls |
| :--- | :--- | :--- |
| `StartGame()` | Start Game Dialog constructor that initializes the Game Dialog | none |
| `int get_disk_count() const` | Return the user set amount of disks to win Connect N | none |

**Data:**
- `int winning_disk_count_` - Disk count to win Connect N set by the user.