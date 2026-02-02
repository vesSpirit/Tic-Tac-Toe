#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cstring>

using namespace std;

// ==================== GLOBAL CONSTANTS ====================
const int MAX_PLAYERS = 100;
const int NAME_LENGTH = 50;

// ==================== PLAYER RECORD STRUCTURE ====================
struct PlayerRecord {
    char name[NAME_LENGTH];
    int gamesPlayed;
    int wins;
    int losses;
    int draws;
};

// ==================== GLOBAL VARIABLES ====================
PlayerRecord players[MAX_PLAYERS];
int playerCount = 0;

// ==================== FUNCTION PROTOTYPES ====================
void clearScreen();
void displayMainMenu();
void playGame();
void addPlayerRecord();
void viewPlayerRecords();
void searchPlayerRecord();
void initializeBoard(char board[3][3]);
void displayBoard(char board[3][3]);
bool makeMove(char board[3][3], int position, char symbol);
bool checkWin(char board[3][3], char symbol);
bool checkDraw(char board[3][3]);
int getComputerMove(char board[3][3], int difficulty);
void updatePlayerStats(char playerName[], bool won, bool draw);
int findPlayer(char playerName[]);
void delay();
int findWinningMove(char board[3][3], char symbol);
int findBlockingMove(char board[3][3], char symbol);
int findBestMove(char board[3][3]);
void ensurePlayerExists(char playerName[]);

// ==================== MAIN FUNCTION ====================
int main() {
    srand(time(0)); // Seed random number generator for computer moves
    
    int choice;
    bool running = true;
    
    while (running) {
        displayMainMenu();
        cout << "Enter your choice: ";
        cin >> choice;
        
        // Clear input buffer
        cin.ignore(1000, '\n');
        
        switch (choice) {
            case 1:
                playGame();
                break;
            case 2:
                addPlayerRecord();
                break;
            case 3:
                viewPlayerRecords();
                break;
            case 4:
                searchPlayerRecord();
                break;
            case 5:
                cout << "\nThank you for playing! Goodbye!\n";
                running = false;
                break;
            default:
                cout << "\nInvalid choice! Please enter a number between 1 and 5.\n";
                cout << "Press Enter to continue...";
                cin.get();
        }
    }
    
    return 0;
}

// ==================== CLEAR SCREEN ====================
void clearScreen() {
    // Works on Windows
    #ifdef _WIN32
        system("CLS");
    #else
        // Works on Unix/Linux/Mac
        system("clear");
    #endif
}

// ==================== DISPLAY MAIN MENU ====================
void displayMainMenu() {
    clearScreen();
    cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
    cout << "      TIC-TAC-TOE GAME MENU\n";
    cout << "oooooooooooooooooooooooooooooooooooooooo\n";
    cout << "[1]. [Play Game]\n";
    cout << "[2]. [Add Player Record]\n";
    cout << "[3]. [View Player Records]\n";
    cout << "[4]. [Search Player Record]\n";
    cout << "[5]. [Exit]\n";
    cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
}

// ==================== DELAY FUNCTION ====================
void delay() {
    for (int i = 0; i < 300000000; i++);
}

// ==================== ENSURE PLAYER EXISTS ====================
void ensurePlayerExists(char playerName[]) {
    if (strcmp(playerName, "Computer") == 0) {
        return;
    }
    
    if (findPlayer(playerName) == -1) {
        if (playerCount < MAX_PLAYERS) {
            strcpy(players[playerCount].name, playerName);
            players[playerCount].gamesPlayed = 0;
            players[playerCount].wins = 0;
            players[playerCount].losses = 0;
            players[playerCount].draws = 0;
            playerCount++;
        }
    }
}

// ==================== PLAY GAME ====================
void playGame() {
    clearScreen();
    char board[3][3];
    int gameMode;
    int difficulty = 1;
    char player1Name[NAME_LENGTH];
    char player2Name[NAME_LENGTH];
    bool isPlayerVsPlayer;
    
    // Select game mode
    cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
    cout << "         SELECT GAME MODE\n";
    cout << "oooooooooooooooooooooooooooooooooooooooo\n";
    cout << "[1]. [Player vs Player]\n";
    cout << "[2]. [Player vs Machine]\n";
    cout << "Enter your choice: ";
    cin >> gameMode;
    cin.ignore(1000, '\n');
    
    if (gameMode != 1 && gameMode != 2) {
        cout << "Invalid game mode! Returning to menu...\n";
        cout << "Press Enter to continue...";
        cin.get();
        return;
    }
    
    isPlayerVsPlayer = (gameMode == 1);
    
    // Select difficulty if playing against machine
    if (!isPlayerVsPlayer) {
        cout << "\nxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
        cout << "        SELECT DIFFICULTY\n";
        cout << "oooooooooooooooooooooooooooooooooooooooo\n";
        cout << "[1]. [Easy]\n";
        cout << "[2]. [Medium]\n";
        cout << "[3]. [Hard]\n";
        cout << "Enter your choice: ";
        cin >> difficulty;
        cin.ignore(1000, '\n');
        
        if (difficulty < 1 || difficulty > 3) {
            cout << "Invalid difficulty! Setting to Easy...\n";
            difficulty = 1;
            cout << "Press Enter to continue...";
            cin.get();
        }
    }
    
    // Get player names
    cout << "\nEnter Player 1 name (X): ";
    cin.getline(player1Name, NAME_LENGTH);
    ensurePlayerExists(player1Name);
    
    if (isPlayerVsPlayer) {
        cout << "Enter Player 2 name (O): ";
        cin.getline(player2Name, NAME_LENGTH);
        ensurePlayerExists(player2Name);
    } else {
        strcpy(player2Name, "Computer");
    }
    
    // Initialize the board
    initializeBoard(board);
    
    char currentSymbol = 'X';
    char currentPlayerName[NAME_LENGTH];
    bool gameOver = false;
    int lastMachineMove = 0;
    
    // Main game loop
    while (!gameOver) {
        clearScreen();
        
        // Display current player
        if (currentSymbol == 'X') {
            strcpy(currentPlayerName, player1Name);
        } else {
            strcpy(currentPlayerName, player2Name);
        }
        
        cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
        cout << "         TIC-TAC-TOE GAME\n";
        cout << "oooooooooooooooooooooooooooooooooooooooo\n";
        
        if (lastMachineMove > 0) {
            cout << "Machine's last move: Position " << lastMachineMove << "\n\n";
        }
        
        displayBoard(board);
        cout << "\nCurrent Turn: " << currentPlayerName << " (" << currentSymbol << ")\n";
        
        int position;
        bool validMove = false;
        
        // Get move based on player type
        if (currentSymbol == 'O' && !isPlayerVsPlayer) {
            // Computer's turn
            cout << "\nMachine is thinking...\n";
            delay();
            position = getComputerMove(board, difficulty);
            lastMachineMove = position;
            validMove = makeMove(board, position, currentSymbol);
        } else {
            // Human player's turn
            cout << "\nEnter position (1-9): ";
            cin >> position;
            cin.ignore(1000, '\n');
            
            validMove = makeMove(board, position, currentSymbol);
            
            if (!validMove) {
                cout << "Invalid move! Position already taken or out of range.\n";
                cout << "Press Enter to continue...";
                cin.get();
                continue;
            }
        }
        
        // Check for win
        if (checkWin(board, currentSymbol)) {
            clearScreen();
            cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
            cout << "         GAME OVER!\n";
            cout << "oooooooooooooooooooooooooooooooooooooooo\n";
            displayBoard(board);
            cout << "\n" << currentPlayerName << " (" << currentSymbol << ") WINS!\n";
            cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
            
            // Update stats
            updatePlayerStats(currentPlayerName, true, false);
            if (currentSymbol == 'X') {
                updatePlayerStats(player2Name, false, false);
            } else {
                updatePlayerStats(player1Name, false, false);
            }
            
            gameOver = true;
        } 
        // Check for draw
        else if (checkDraw(board)) {
            clearScreen();
            cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
            cout << "         GAME OVER!\n";
            cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
            displayBoard(board);
            cout << "\nIt's a DRAW!\n";
            cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
            
            // Update stats for draw
            updatePlayerStats(player1Name, false, true);
            updatePlayerStats(player2Name, false, true);
            
            gameOver = true;
        }
        // Switch player
        else {
            currentSymbol = (currentSymbol == 'X') ? 'O' : 'X';
        }
    }
    
    cout << "Press Enter to return to menu...";
    cin.get();
}

// ==================== INITIALIZE BOARD ====================
void initializeBoard(char board[3][3]) {
    char num = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = num++;
        }
    }
}

// ==================== DISPLAY BOARD ====================
void displayBoard(char board[3][3]) {
    cout << "\n";
    
    for (int i = 0; i < 3; i++) {
        // Line 1 of cell
        cout << "                ";
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 'X') {
                cout << "  X   X  ";
            } else if (board[i][j] == 'O') {
                cout << "  OOOOO  ";
            } else {
                cout << "    " << board[i][j] << "    ";
            }
            if (j < 2) cout << "|";
        }
        cout << "\n";
        
        // Line 2 of cell
        cout << "                ";
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 'X') {
                cout << "   X X   ";
            } else if (board[i][j] == 'O') {
                cout << " O     O ";
            } else {
                cout << "         ";
            }
            if (j < 2) cout << "|";
        }
        cout << "\n";
        
        // Line 3 of cell
        cout << "                ";
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 'X') {
                cout << "    X    ";
            } else if (board[i][j] == 'O') {
                cout << " O     O ";
            } else {
                cout << "         ";
            }
            if (j < 2) cout << "|";
        }
        cout << "\n";
        
        // Line 4 of cell
        cout << "                ";
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 'X') {
                cout << "   X X   ";
            } else if (board[i][j] == 'O') {
                cout << " O     O ";
            } else {
                cout << "         ";
            }
            if (j < 2) cout << "|";
        }
        cout << "\n";
        
        // Line 5 of cell
        cout << "                ";
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 'X') {
                cout << "  X   X  ";
            } else if (board[i][j] == 'O') {
                cout << "  OOOOO  ";
            } else {
                cout << "         ";
            }
            if (j < 2) cout << "|";
        }
        cout << "\n";
        
        // Separator line
        if (i < 2) {
            cout << "                ";
            cout << "_________|_________|_________\n";
        }
    }
    
    cout << "\n";
}

// ==================== MAKE MOVE ====================
bool makeMove(char board[3][3], int position, char symbol) {
    // Validate position range
    if (position < 1 || position > 9) {
        return false;
    }
    
    // Calculate row and column
    int row = (position - 1) / 3;
    int col = (position - 1) % 3;
    
    // Check if position is already taken
    if (board[row][col] == 'X' || board[row][col] == 'O') {
        return false;
    }
    
    // Make the move
    board[row][col] = symbol;
    return true;
}

// ==================== CHECK WIN ====================
bool checkWin(char board[3][3], char symbol) {
    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
            return true;
        }
    }
    
    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol) {
            return true;
        }
    }
    
    // Check diagonals
    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
        return true;
    }
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
        return true;
    }
    
    return false;
}

// ==================== CHECK DRAW ====================
bool checkDraw(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            // If any cell is not X or O, game is not a draw yet
            if (board[i][j] != 'X' && board[i][j] != 'O') {
                return false;
            }
        }
    }
    return true;
}

// ==================== FIND WINNING MOVE ====================
int findWinningMove(char board[3][3], char symbol) {
    for (int pos = 1; pos <= 9; pos++) {
        int row = (pos - 1) / 3;
        int col = (pos - 1) % 3;
        
        if (board[row][col] != 'X' && board[row][col] != 'O') {
            char temp = board[row][col];
            board[row][col] = symbol;
            
            if (checkWin(board, symbol)) {
                board[row][col] = temp;
                return pos;
            }
            
            board[row][col] = temp;
        }
    }
    return -1;
}

// ==================== FIND BLOCKING MOVE ====================
int findBlockingMove(char board[3][3], char symbol) {
    char opponentSymbol = (symbol == 'X') ? 'O' : 'X';
    return findWinningMove(board, opponentSymbol);
}

// ==================== FIND BEST MOVE ====================
int findBestMove(char board[3][3]) {
    // Prefer center
    if (board[1][1] != 'X' && board[1][1] != 'O') {
        return 5;
    }
    
    // Prefer corners
    int corners[4] = {1, 3, 7, 9};
    for (int i = 0; i < 4; i++) {
        int pos = corners[i];
        int row = (pos - 1) / 3;
        int col = (pos - 1) % 3;
        if (board[row][col] != 'X' && board[row][col] != 'O') {
            return pos;
        }
    }
    
    // Take any available position
    for (int pos = 1; pos <= 9; pos++) {
        int row = (pos - 1) / 3;
        int col = (pos - 1) % 3;
        if (board[row][col] != 'X' && board[row][col] != 'O') {
            return pos;
        }
    }
    
    return 1;
}

// ==================== GET COMPUTER MOVE ====================
int getComputerMove(char board[3][3], int difficulty) {
    if (difficulty == 1) {
        // Easy: Random move
        int validMoves[9];
        int validCount = 0;
        
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != 'X' && board[i][j] != 'O') {
                    validMoves[validCount++] = (i * 3) + j + 1;
                }
            }
        }
        
        if (validCount > 0) {
            int randomIndex = rand() % validCount;
            return validMoves[randomIndex];
        }
    } 
    else if (difficulty == 2) {
        // Medium: Block player, otherwise random
        int blockMove = findBlockingMove(board, 'O');
        if (blockMove != -1) {
            return blockMove;
        }
        
        // Random move
        int validMoves[9];
        int validCount = 0;
        
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] != 'X' && board[i][j] != 'O') {
                    validMoves[validCount++] = (i * 3) + j + 1;
                }
            }
        }
        
        if (validCount > 0) {
            int randomIndex = rand() % validCount;
            return validMoves[randomIndex];
        }
    } 
    else if (difficulty == 3) {
        // Hard: Win if possible, block if needed, otherwise best move
        int winMove = findWinningMove(board, 'O');
        if (winMove != -1) {
            return winMove;
        }
        
        int blockMove = findBlockingMove(board, 'O');
        if (blockMove != -1) {
            return blockMove;
        }
        
        return findBestMove(board);
    }
    
    return 1;
}

// ==================== ADD PLAYER RECORD ====================
void addPlayerRecord() {
    clearScreen();
    cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
    cout << "       ADD PLAYER RECORD\n";
    cout << "oooooooooooooooooooooooooooooooooooooooo\n";
    
    if (playerCount >= MAX_PLAYERS) {
        cout << "Player database is full! Cannot add more players.\n";
        cout << "Press Enter to continue...";
        cin.get();
        return;
    }
    
    char name[NAME_LENGTH];
    cout << "Enter player name: ";
    cin.getline(name, NAME_LENGTH);
    
    // Check if player already exists
    if (findPlayer(name) != -1) {
        cout << "\nPlayer already exists in database!\n";
        cout << "Press Enter to continue...";
        cin.get();
        return;
    }
    
    // Add new player
    strcpy(players[playerCount].name, name);
    players[playerCount].gamesPlayed = 0;
    players[playerCount].wins = 0;
    players[playerCount].losses = 0;
    players[playerCount].draws = 0;
    playerCount++;
    
    cout << "\nPlayer record added successfully!\n";
    cout << "Press Enter to continue...";
    cin.get();
}

// ==================== VIEW PLAYER RECORDS ====================
void viewPlayerRecords() {
    clearScreen();
    cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
    cout << "       PLAYER RECORDS\n";
    cout << "oooooooooooooooooooooooooooooooooooooooo\n";
    
    if (playerCount == 0) {
        cout << "No player records found.\n";
    } else {
        cout << "\n";
        for (int i = 0; i < playerCount; i++) {
            cout << "Player: " << players[i].name << "\n";
            cout << "  Games Played: " << players[i].gamesPlayed << "\n";
            cout << "  Wins: " << players[i].wins << "\n";
            cout << "  Losses: " << players[i].losses << "\n";
            cout << "  Draws: " << players[i].draws << "\n";
            cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
        }
    }
    
    cout << "\nPress Enter to continue...";
    cin.get();
}

// ==================== SEARCH PLAYER RECORD ====================
void searchPlayerRecord() {
    clearScreen();
    cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
    cout << "       SEARCH PLAYER RECORD\n";
    cout << "oooooooooooooooooooooooooooooooooooooooo\n";
    
    char searchName[NAME_LENGTH];
    cout << "Enter player name to search: ";
    cin.getline(searchName, NAME_LENGTH);
    
    int index = findPlayer(searchName);
    
    if (index == -1) {
        cout << "\nPlayer not found in database.\n";
    } else {
        cout << "\nxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
        cout << "Player Found!\n";
        cout << "oooooooooooooooooooooooooooooooooooooooo\n";
        cout << "Player: " << players[index].name << "\n";
        cout << "Games Played: " << players[index].gamesPlayed << "\n";
        cout << "Wins: " << players[index].wins << "\n";
        cout << "Losses: " << players[index].losses << "\n";
        cout << "Draws: " << players[index].draws << "\n";
        cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx\n";
    }
    
    cout << "\nPress Enter to continue...";
    cin.get();
}

// ==================== FIND PLAYER ====================
int findPlayer(char playerName[]) {
    for (int i = 0; i < playerCount; i++) {
        if (strcmp(players[i].name, playerName) == 0) {
            return i;
        }
    }
    return -1; // Player not found
}

// ==================== UPDATE PLAYER STATS ====================
void updatePlayerStats(char playerName[], bool won, bool draw) {
    // Skip computer player stats
    if (strcmp(playerName, "Computer") == 0) {
        return;
    }
    
    int index = findPlayer(playerName);
    
    // If player doesn't exist, create new record
    if (index == -1) {
        if (playerCount < MAX_PLAYERS) {
            strcpy(players[playerCount].name, playerName);
            players[playerCount].gamesPlayed = 1;
            if (draw) {
                players[playerCount].wins = 0;
                players[playerCount].losses = 0;
                players[playerCount].draws = 1;
            } else {
                players[playerCount].wins = won ? 1 : 0;
                players[playerCount].losses = won ? 0 : 1;
                players[playerCount].draws = 0;
            }
            playerCount++;
        }
    } else {
        // Update existing player
        players[index].gamesPlayed++;
        if (draw) {
            players[index].draws++;
        } else if (won) {
            players[index].wins++;
        } else {
            players[index].losses++;
        }
    }
}