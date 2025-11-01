# HW 4: Game Night!

## Overview

You will design and implement a fully playable game using C++ and Qt. You will choose one of the following two options:

* **Connect-N**: Build a modified version of Connect-Four with extended rules.
* **Creative Option:** Design your own original board game of comparable scope and complexity.

Both options emphasize object-oriented programming, inheritance, GUI design, and Qt features like signals, slots, timers, dialogs and file handling.

* [Objectives](#objectives)
* [Instructions](#instructions)
	* [Connect-N](#connect)
	* [Create Your Own Board Game](#creative)
* [Design and Prototype (Deliverable 1)](#deliverable_1)
* [Working Game (Deliverable 2)](#deliverable_2)
* [Recommendations](#recommendations)
* [Style and Comments](#style-and-comments)
* [Grading Rubric](#rubric)

---


## Objectives:
* Design and build an interactive Qt GUI application.
* Apply inheritance to structure reusable game components.
* Use signals and slots to communicate between objects in Qt.
* Manage timed interactions using QTimer.
* Create both modal and modeless dialogs for user input and interactions.
* Implement file handling to store player statistics, using resources like CSV files for persistent storage.

---

## Instructions<a name="instructions"></a>
You’ll create a functional game that incorporates object-oriented design principles, dynamic board initialization, turn-based gameplay, time-limited actions, and persistent player data stored in CSV format. Option 1 focuses on building an extended Connect-Four game with power-ups, while Option 2 lets you implement a custom game of your choice within similar structural guidelines. Both options require the use of a GUI for interaction, multiplayer functionality, timer mechanics, dialogs, and a leaderboard that tracks player statistics across sessions.


## Option 1: Connect-N <a name="connect"></a>

You will build a GUI-based game inspired by Connect-Four, but generalized for a variable board size and connect length (N). The game will include inheritance, power-ups, a timer, and a leaderboard.

You will implement an interactive, GUI-based version of Connect-Four with extended functionality and dynamic features



### GameBoard
The game is played on a 2D rectangular field. To connect N disks, the board should have N + 2 rows and N + 3 columns. Each cell holds a single disk, and empty spaces are clearly visible. The board should be rendered using `QGraphicsScene` and `QGraphicsItem`.

#### Number of Disks
At the start of the game, your application should display a dialog that allows the user to choose the number of disks required to connect for a win. Users can select a minimum of 4 disks and a maximum of 10 disks. The application should prevent selection outside of this range.

#### Board initialization
Once the number of disks is chosen, the board is loaded into the main window. The board layout should be generated dynamically based on the number of disks to be connected. For example, if the user chooses to connect 5 disks, the board will have 7 rows and 8 columns. The board should visually represent empty spaces ready to receive disks, providing a clear and interactive interface for gameplay.

A version of the board is shown below, but it doesn’t include all the required elements. Make sure to read through all the rules to cover everything that's needed.

![Board](UI.png)

### Start Game
The user begins the game by clicking the Start button. Players alternate turns in a round-robin fashion. Each player has 7 seconds to complete their turn. If the timer runs out, the turn is automatically skipped. The UI must display a countdown timer that updates every second. You may use a label, progress bar, or any other medium to show the remaining time and indicate skipped turns.

### Player Turns
The UI must clearly indicate the current player, using color coding to link each player to their disks. During their turn, a player can:
* Place a disk in a column. The disk should animate as it falls into the first empty space. While the disk is moving, all other actions are disabled.
* Clear an entire row or column of disks. Each of these actions can only be used once per round.
* Convert one opponent disk to their color. This action can only be used once per entire game.

A player may use multiple special actions in one turn, but once an action reaches its limit, it should be disabled for remaining turns in that round or game. A player can choose to end the round, which automatically grants a win to their opponent, or quit the game. If a player quits, the one with the most wins is declared the winner; if no rounds were won, the game ends in a draw.

### Visualizing Disk Movement
When a player places a disk, it should animate down each cell until it reaches an empty space. During the animation, all other actions must be disabled. When the disk lands, the turn ends, and the next player’s turn begins. If this move completes a winning line, the round ends immediately. 

### End Round/Game
The game consists of three rounds and ends when a player wins at least two rounds. A round ends if:
* A player connects N disks vertically, horizontally, or diagonally.
* Both players are unable to connect N disks (draw).
* A player chooses to end the round (counts as a loss for that player).

If two rounds are drawn, the game continues until one player has won two rounds.

### Leaderboard
The leaderboard tracks each player’s name, number of games played, games won, and win percentage. This data should be stored in a CSV file and persist across sessions. The leaderboard should be displayed in descending order of win percentage. If there are more than 10 players, show the top 10 while retaining all historical data. The leaderboard must be viewable in a separate window or widget accessible via a “View Leaderboard” button.

---

## Option 2: Create Your Own Board Game <a name="creative"></a>

This game can be a game of your own design, a near-replica of an existing game, or loosely based on an existing game. The game should be of comparable scope and complexity to Connect-N, with turn-based multiplayer and GUI visualization.

### Choosing a Game
To keep the focus on Qt GUI development and object-oriented design, certain types of games are not allowed:
* Card-based games like Poker, Blackjack, UNO, etc.
* Chess, Checkers, or other games with heavy, complex rules

Recommended types of games include: tile or grid-based placement, territory control or resource-collection games.

### Playable GUI Board
Your game should visually represent the game state using QGraphicsScene and QGraphicsItems for all interactive components, such as tokens, tiles, or player pieces. The board should clearly indicate available moves, player positions, or other relevant elements depending on your game design. Animations or visual feedback are encouraged to make interactions clear and engaging.

### Turn-Based Multiplayer
The game must support at least two players taking alternating or sequential turns. The UI should indicate clearly whose turn it is, and the game should prevent players from making moves out of turn. Player actions should be handled smoothly, including interactions with the board and any special abilities or actions specific to your game.

### Timer Mechanic
Each turn or game phase should be time-limited using QTimer. Players must complete their actions within the allotted time, and the UI should display a countdown timer or visual indicator. If the time runs out, the game should automatically skip the player’s turn or take an appropriate action defined by your rules.

### Inheritance
You must use inheritance to structure reusable components in your game. For example, you might create base classes such as Piece, Tile, or Player, and extend them for different behaviors or types. This demonstrates your understanding of object-oriented design and allows for cleaner, more maintainable code.

### Leaderboard
Your game should include a leaderboard that tracks player statistics such as name, games played, games won, and win percentage. This data should be stored in a CSV file and persist across sessions. The leaderboard should be displayed in descending order of win percentage. If there are more than 10 players, show the top 10 while retaining all historical data. The leaderboard must be viewable in a separate window or widget accessible via a “View Leaderboard” button.

### Dialogs
Your game must include at least one modal dialog that takes user input. This could be for things like selecting game settings, choosing player names, or user actions like restarting or quitting the game.

### Start, Play, and End States
The game should initialize cleanly, transition smoothly between states, and end with a clear win or loss outcome. Players should be able to start the game, take turns according to your rules, and finish with a defined result. Include visual feedback for starting a turn, ending a turn, and winning or losing, so the gameplay is intuitive and engaging.


**Note:** implement a design pattern like Prototype, Flyweight, or Factory, which can help structure and simplify your game’s implementation. 

---

## Design and Prototype (Deliverable 1) <a name="deliverable_1"></a>

The first deliverable focuses on the design and prototype testing for this homework. Think through all the required classes, methods, and other essential components that will be part of your game.

Your submission for this deliverable must include the following:
1. A **design document (PDF)** that contains:
	- A short description of game’s concept, theme, rules, and winning conditions if you chose option 2.
    - The planned Qt GUI layout illustrating the game board, player indicators, timers, and interactive elements.
    - The **interfaces** of your classes, including the methods they will implement, as well as the methods they will call or use.
	- The **data members** of your classes.
	- Pseudocode outlining the general flow of your game.
2. A **prototype document (PDF)** that contains:
	- Low-fidelity prototypes and user feedback from at least one person. Get input on at least two distinct tasks (e.g., "make a turn," "trade a resource," etc).
	- Use the materials from the pretotyping lecture as guidelines for creating your prototype and conducting your user testing.
    - Be specific when you write down the feedback: what elements/interactions should be changed? Was there something about the design that the person interacting with your prototype appreciated?

---


## Working Game (Deliverable 2) <a name="deliverable_2"></a>

Implement your game based on the design and user feedback from deliverable 1. Once you have finished implementing your game, create a demo video (5 - 7 minutes), showing how it works. The video should walk through the main features, highlight key components, and give a clear view of how players interact with the game.

Thorough testing is important to make sure everything works correctly once all classes and methods are integrated. You must test the game thoroughly to verify that all classes, methods, and interactions work as expected. Pay special attention to edge cases, especially when multiple components interact.

---

## Recommendations <a name="recommendations"></a>

1.  Items that do not inherit QObject or include the Q_OBJECT macro cannot emit signals, nor have slots.
2.  QGraphicsScene has an ItemAt function that you can use to tell what item was clicked in your scene. The QGraphicsItem must implement *both* the `shape()` and the `boundingRect()` methods correctly to be properly detected by `ItemAt()`.To do this, you will need to subclass QGraphicsScene so that you can override whatever event methods (such as `mousePressEvent`) that are necessary.
3.  Take a look at the [QTimer](http://doc.qt.io/qt-6.8/qtimer.html) documentation. You may choose to use QTimer, or you may use one of the alternatives; our game doesn’t require single-shot timers or signals (from the timer).
4.  Use [QDebug](http://doc.qt.io/qt-6.8/qdebug.html). The easiest way to use this class is to import it and direct whatever you want to print to `qDebug()`. (e.g. `qDebug() << “click”;`) QDebug handles correctly routing the output to the console so that you don’t end up with the weird behavior that can happen with cout, such as the console not updating until after you exit the application.
5.  Feel free to use any parts of the plot project as inspiration.
6.  We highly recommend using only QGraphicsScenes and QGraphicsItems to visualize your board and disks. We do not recommend using QTables or QGraphs. You may use QPixMap to give your game a better visual appearance but indulge in it only after completing a basic implementation of the game.

---

## Style and Comments <a name="style-and-comments"></a>

* All files and functions must include comments.
  - Your main file comment in test.cpp should include your name and clear instructions on how to run your program.
  - Function comments should describe how to use the function.
  - Use inline comments to clarify any complex or non-obvious sections of logic.
* Use meaningful variable names and make sure your code is easily readable.
* Refer to the style guide in the Course Resources page on Canvas.
* Do not write redundant code - you should use loops, conditionals, and helper functions to avoid copy+pasting code. If you notice repeated code, pause and redesign your implementation.

---


## Grading Rubric <a name="rubric"></a>

| **Criteria**                | **Description**                              | **Points** |
| --------------------------- | -------------------------------------------- | ---------- |
| Deliverable 1 | Class hierarchy, GUI plan, and user feedback clearly presented.  | 20  |
| GUI Design | Functional, responsive, and clear interface using Qt.  | 25  |
| Game Logic & Inheritance | A functional game with all required features and inheritance used appropriatley. | 35 |
| Dialog | A modal dialog capturing user input. | 5| 
| Timer | Correct implementation using QTimer or equivalent. | 15  |
| Leaderboard and CSVs | Persistent data tracking and display in GUI.  | 15  |
| Presentation | 5–7 minute demo showing gameplay and architecture.  | 30  |
| Style and Comments | Proper use of consistent coding style, good commenting practices, and clear function/file comments. | 5  |
| Extra Credit | Variable depending on quality and efficiency of implementation. | 20 |  

--- 

