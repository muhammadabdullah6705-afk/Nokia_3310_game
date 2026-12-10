/*
 * Nokia 3310 Style Snake - CS-101 Semester Project
 *
 * Demonstrates:
 *   - Arrays (1D & 2D)
 *   - Functions & recursion
 *   - File handling
 *   - Pointers & references
 *   - Pass by value & pass by reference
 *   - if / switch / loops
 *
 * Controls: W A S D (arrows on Windows) | P = pause | X = quit to menu
 * Build:    g++ -std=c++17 -o snake snake.cpp
 */

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cstring>
#include <cctype>

#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#endif

using namespace std;

// =============================================================================
// Constants
// =============================================================================
const int BOARD_WIDTH = 20;
const int BOARD_HEIGHT = 15;
const int MAX_SNAKE_LENGTH = BOARD_WIDTH * BOARD_HEIGHT;
const int MAX_OBSTACLES = 12;
const int MAX_PLAYERS = 40;
const int MAX_NAME_LENGTH = 24;
const int POINTS_PER_FOOD = 10;
const int POINTS_PER_LEVEL = 50;
const int BASE_DELAY_MS = 150;
const int MIN_DELAY_MS = 55;
const char* PLAYERS_FILE = "players.txt";

enum Direction {
    DIR_STOP = 0,
    DIR_LEFT,
    DIR_RIGHT,
    DIR_UP,
    DIR_DOWN
};

enum MenuOption {
    MENU_PLAY = '1',
    MENU_HOW_TO = '2',
    MENU_LEADERBOARD = '3',
    MENU_CONCEPTS = '4',
    MENU_EXIT = '5'
};

// =============================================================================
// Data structures
// =============================================================================
struct Point {
    int x;
    int y;
};

struct PlayerRecord {
    char name[MAX_NAME_LENGTH];
    int highScore;
    int highestLevel;
};

struct GameSession {
    char board[BOARD_HEIGHT][BOARD_WIDTH];
    int snakeX[MAX_SNAKE_LENGTH];
    int snakeY[MAX_SNAKE_LENGTH];
    int snakeLength;
    Point food;
    Point obstacles[MAX_OBSTACLES];
    int obstacleCount;
    int score;
    int level;
    Direction direction;
    bool gameOver;
    bool quitToMenu;
    char playerName[MAX_NAME_LENGTH];
};

// =============================================================================
// Cross-platform helpers
// =============================================================================
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void sleepMs(int milliseconds) {
#ifdef _WIN32
    Sleep(milliseconds);
#else
    usleep(milliseconds * 1000);
#endif
}

#ifndef _WIN32
int kbhitNonBlock() {
    termios oldSettings;
    termios newSettings;
    int character;
    int oldFlags;

    tcgetattr(STDIN_FILENO, &oldSettings);
    newSettings = oldSettings;
    newSettings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    oldFlags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldFlags | O_NONBLOCK);

    character = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    fcntl(STDIN_FILENO, F_SETFL, oldFlags);

    if (character != EOF) {
        ungetc(character, stdin);
        return 1;
    }
    return 0;
}

int getchCompat() {
    termios oldSettings;
    termios newSettings;
    int character;

    tcgetattr(STDIN_FILENO, &oldSettings);
    newSettings = oldSettings;
    newSettings.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
    character = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    return character;
}
#endif

bool keyPressed() {
#ifdef _WIN32
    return _kbhit() != 0;
#else
    return kbhitNonBlock() != 0;
#endif
}

int readKey() {
#ifdef _WIN32
    return _getch();
#else
    return getchCompat();
#endif
}

void waitForKey() {
    cout << "  Press any key to continue...\n";
    readKey();
}

// =============================================================================
// Utility helpers (pointers, references, value)
// =============================================================================
void swapInt(int* first, int* second) {
    int temporary = *first;
    *first = *second;
    *second = temporary;
}

void swapPlayerRecords(PlayerRecord* first, PlayerRecord* second) {
    PlayerRecord temporary = *first;
    *first = *second;
    *second = temporary;
}

void trimTrailingNewline(char* text) {
    if (text == NULL) {
        return;
    }

    size_t length = strlen(text);
    while (length > 0 && (text[length - 1] == '\n' || text[length - 1] == '\r')) {
        text[length - 1] = '\0';
        length--;
    }
}

bool isBlankName(const char* name) {
    if (name == NULL || name[0] == '\0') {
        return true;
    }

    for (int index = 0; name[index] != '\0'; index++) {
        if (!isspace(static_cast<unsigned char>(name[index]))) {
            return false;
        }
    }
    return true;
}

void copyPlayerName(char* destination, const char* source) {
    strncpy(destination, source, MAX_NAME_LENGTH - 1);
    destination[MAX_NAME_LENGTH - 1] = '\0';
}

int calculateLevel(int score) {
    return (score / POINTS_PER_LEVEL) + 1;
}

int getDelayForLevel(int level) {
    int delay = BASE_DELAY_MS - ((level - 1) * 12);
    if (delay < MIN_DELAY_MS) {
        delay = MIN_DELAY_MS;
    }
    return delay;
}

int obstacleCountForLevel(int level) {
    int count = level - 1;
    if (count < 0) {
        count = 0;
    }
    if (count > MAX_OBSTACLES) {
        count = MAX_OBSTACLES;
    }
    return count;
}

// Recursively print snake segment coordinates from head index down to 0
void printSnakeSegments(const int* snakeX, const int* snakeY, int index) {
    if (index < 0) {
        return;
    }

    printSnakeSegments(snakeX, snakeY, index - 1);
    cout << "(" << snakeX[index] << "," << snakeY[index] << ") ";
}

// Recursively find the maximum high score in a player array
int findMaxScoreRecursive(const PlayerRecord* players, int count) {
    if (count <= 0) {
        return 0;
    }
    if (count == 1) {
        return players[0].highScore;
    }

    int restMax = findMaxScoreRecursive(players, count - 1);
    if (players[count - 1].highScore > restMax) {
        return players[count - 1].highScore;
    }
    return restMax;
}

void addBonusByValue(int points) {
    points += 5;
}

void addBonusByReference(int& points) {
    points += 5;
}

void growSnake(int* length) {
    (*length)++;
}

// =============================================================================
// Player records & file handling
// =============================================================================
int loadPlayers(PlayerRecord* players, int maxPlayers) {
    ifstream inputFile(PLAYERS_FILE);
    int count = 0;

    if (!inputFile.is_open()) {
        return 0;
    }

    while (count < maxPlayers) {
        PlayerRecord record;
        record.name[0] = '\0';
        record.highScore = 0;
        record.highestLevel = 1;

        if (!(inputFile >> record.name >> record.highScore >> record.highestLevel)) {
            break;
        }

        if (isBlankName(record.name)) {
            continue;
        }

        players[count] = record;
        count++;
    }

    inputFile.close();
    return count;
}

void savePlayers(const PlayerRecord* players, int count) {
    ofstream outputFile(PLAYERS_FILE);
    if (!outputFile.is_open()) {
        cout << "  Warning: could not save player records.\n";
        return;
    }

    for (int index = 0; index < count; index++) {
        outputFile << players[index].name << ' '
                   << players[index].highScore << ' '
                   << players[index].highestLevel << '\n';
    }

    outputFile.close();
}

int findPlayerIndex(const PlayerRecord* players, int count, const char* name) {
    for (int index = 0; index < count; index++) {
        if (strcmp(players[index].name, name) == 0) {
            return index;
        }
    }
    return -1;
}

bool updateOrAddPlayer(PlayerRecord* players, int* count, const char* name,
                       int score, int level) {
    int index = findPlayerIndex(players, *count, name);
    bool improved = false;

    if (index >= 0) {
        if (score > players[index].highScore) {
            players[index].highScore = score;
            improved = true;
        }
        if (level > players[index].highestLevel) {
            players[index].highestLevel = level;
            improved = true;
        }
        return improved;
    }

    if (*count >= MAX_PLAYERS) {
        cout << "  Player list is full. Could not add new player.\n";
        return false;
    }

    copyPlayerName(players[*count].name, name);
    players[*count].highScore = score;
    players[*count].highestLevel = level;
    (*count)++;
    return true;
}

void sortPlayersByScoreDescending(PlayerRecord* players, int count) {
    for (int pass = 0; pass < count - 1; pass++) {
        for (int index = 0; index < count - pass - 1; index++) {
            if (players[index].highScore < players[index + 1].highScore) {
                swapPlayerRecords(&players[index], &players[index + 1]);
            }
        }
    }
}

void readPlayerName(char* nameBuffer) {
    while (true) {
        cout << "  Enter player name (max " << (MAX_NAME_LENGTH - 1) << " chars): ";
        cin.getline(nameBuffer, MAX_NAME_LENGTH);
        trimTrailingNewline(nameBuffer);

        if (isBlankName(nameBuffer)) {
            cout << "  Name cannot be empty.\n";
            continue;
        }

        bool valid = true;
        for (int index = 0; nameBuffer[index] != '\0'; index++) {
            unsigned char character = static_cast<unsigned char>(nameBuffer[index]);
            if (!(isalnum(character) || character == '_')) {
                valid = false;
                break;
            }
        }

        if (!valid) {
            cout << "  Use letters, numbers, or underscore only (no spaces).\n";
            continue;
        }

        break;
    }
}

// =============================================================================
// Board / spawn helpers
// =============================================================================
bool pointEquals(const Point& first, const Point& second) {
    return first.x == second.x && first.y == second.y;
}

bool isOnSnake(const Point& point, const int* snakeX, const int* snakeY, int length) {
    for (int index = 0; index < length; index++) {
        if (snakeX[index] == point.x && snakeY[index] == point.y) {
            return true;
        }
    }
    return false;
}

bool isOnObstacle(const Point& point, const Point* obstacles, int obstacleCount) {
    for (int index = 0; index < obstacleCount; index++) {
        if (pointEquals(point, obstacles[index])) {
            return true;
        }
    }
    return false;
}

bool isCellFree(const Point& point, const int* snakeX, const int* snakeY, int length,
                const Point* obstacles, int obstacleCount, const Point* food) {
    if (point.x < 0 || point.x >= BOARD_WIDTH || point.y < 0 || point.y >= BOARD_HEIGHT) {
        return false;
    }
    if (isOnSnake(point, snakeX, snakeY, length)) {
        return false;
    }
    if (isOnObstacle(point, obstacles, obstacleCount)) {
        return false;
    }
    if (food != NULL && pointEquals(point, *food)) {
        return false;
    }
    return true;
}

void spawnFood(Point* food, const int* snakeX, const int* snakeY, int length,
               const Point* obstacles, int obstacleCount) {
    Point candidate;
    int attempts = 0;

    do {
        candidate.x = rand() % BOARD_WIDTH;
        candidate.y = rand() % BOARD_HEIGHT;
        attempts++;
        if (attempts > 500) {
            break;
        }
    } while (!isCellFree(candidate, snakeX, snakeY, length, obstacles, obstacleCount, NULL));

    *food = candidate;
}

void spawnObstacles(Point* obstacles, int* obstacleCount, int level,
                    const int* snakeX, const int* snakeY, int length,
                    const Point& food) {
    *obstacleCount = obstacleCountForLevel(level);

    for (int index = 0; index < *obstacleCount; index++) {
        Point candidate;
        int attempts = 0;

        do {
            candidate.x = rand() % BOARD_WIDTH;
            candidate.y = rand() % BOARD_HEIGHT;
            attempts++;
            if (attempts > 500) {
                candidate.x = -1;
                candidate.y = -1;
                break;
            }
        } while (!isCellFree(candidate, snakeX, snakeY, length, obstacles, index, &food));

        obstacles[index] = candidate;
    }
}

void clearBoard(char board[][BOARD_WIDTH]) {
    for (int row = 0; row < BOARD_HEIGHT; row++) {
        for (int column = 0; column < BOARD_WIDTH; column++) {
            board[row][column] = ' ';
        }
    }
}

void placeEntities(char board[][BOARD_WIDTH], const GameSession& session) {
    clearBoard(board);

    for (int index = 0; index < session.obstacleCount; index++) {
        int x = session.obstacles[index].x;
        int y = session.obstacles[index].y;
        if (x >= 0 && x < BOARD_WIDTH && y >= 0 && y < BOARD_HEIGHT) {
            board[y][x] = '#';
        }
    }

    for (int index = 0; index < session.snakeLength; index++) {
        int x = session.snakeX[index];
        int y = session.snakeY[index];
        if (x >= 0 && x < BOARD_WIDTH && y >= 0 && y < BOARD_HEIGHT) {
            board[y][x] = (index == 0) ? 'O' : 'o';
        }
    }

    if (session.food.x >= 0 && session.food.x < BOARD_WIDTH &&
        session.food.y >= 0 && session.food.y < BOARD_HEIGHT) {
        board[session.food.y][session.food.x] = '*';
    }
}

// =============================================================================
// Game setup, input, movement
// =============================================================================
void initGame(GameSession& session, const char* playerName) {
    copyPlayerName(session.playerName, playerName);

    session.snakeLength = 3;
    session.snakeX[0] = BOARD_WIDTH / 2;
    session.snakeY[0] = BOARD_HEIGHT / 2;
    session.snakeX[1] = session.snakeX[0] - 1;
    session.snakeY[1] = session.snakeY[0];
    session.snakeX[2] = session.snakeX[0] - 2;
    session.snakeY[2] = session.snakeY[0];

    session.score = 0;
    session.level = 1;
    session.direction = DIR_RIGHT;
    session.gameOver = false;
    session.quitToMenu = false;
    session.obstacleCount = 0;

    spawnFood(&session.food, session.snakeX, session.snakeY, session.snakeLength,
              session.obstacles, session.obstacleCount);
    spawnObstacles(session.obstacles, &session.obstacleCount, session.level,
                   session.snakeX, session.snakeY, session.snakeLength, session.food);
}

void handleInput(Direction& currentDirection, bool& gameOver, bool& quitToMenu) {
    if (!keyPressed()) {
        return;
    }

    int key = readKey();

#ifdef _WIN32
    if (key == 224 || key == 0) {
        key = readKey();
        switch (key) {
            case 72:
                key = 'w';
                break;
            case 80:
                key = 's';
                break;
            case 75:
                key = 'a';
                break;
            case 77:
                key = 'd';
                break;
            default:
                return;
        }
    }
#endif

    switch (key) {
        case 'a':
        case 'A':
            if (currentDirection != DIR_RIGHT) {
                currentDirection = DIR_LEFT;
            }
            break;
        case 'd':
        case 'D':
            if (currentDirection != DIR_LEFT) {
                currentDirection = DIR_RIGHT;
            }
            break;
        case 'w':
        case 'W':
            if (currentDirection != DIR_DOWN) {
                currentDirection = DIR_UP;
            }
            break;
        case 's':
        case 'S':
            if (currentDirection != DIR_UP) {
                currentDirection = DIR_DOWN;
            }
            break;
        case 'p':
        case 'P':
            cout << "\n  PAUSED - press any key...\n";
            readKey();
            break;
        case 'x':
        case 'X':
            gameOver = true;
            quitToMenu = true;
            break;
        default:
            break;
    }
}

void applyLevelProgress(GameSession& session) {
    int newLevel = calculateLevel(session.score);
    if (newLevel == session.level) {
        return;
    }

    session.level = newLevel;
    spawnObstacles(session.obstacles, &session.obstacleCount, session.level,
                   session.snakeX, session.snakeY, session.snakeLength, session.food);

    // Ensure food is not sitting on a new obstacle
    if (isOnObstacle(session.food, session.obstacles, session.obstacleCount)) {
        spawnFood(&session.food, session.snakeX, session.snakeY, session.snakeLength,
                  session.obstacles, session.obstacleCount);
    }
}

void moveSnake(GameSession& session) {
    for (int index = session.snakeLength - 1; index > 0; index--) {
        session.snakeX[index] = session.snakeX[index - 1];
        session.snakeY[index] = session.snakeY[index - 1];
    }

    switch (session.direction) {
        case DIR_LEFT:
            session.snakeX[0]--;
            break;
        case DIR_RIGHT:
            session.snakeX[0]++;
            break;
        case DIR_UP:
            session.snakeY[0]--;
            break;
        case DIR_DOWN:
            session.snakeY[0]++;
            break;
        case DIR_STOP:
            break;
    }

    if (session.snakeX[0] < 0 || session.snakeX[0] >= BOARD_WIDTH ||
        session.snakeY[0] < 0 || session.snakeY[0] >= BOARD_HEIGHT) {
        session.gameOver = true;
        return;
    }

    for (int index = 1; index < session.snakeLength; index++) {
        if (session.snakeX[0] == session.snakeX[index] &&
            session.snakeY[0] == session.snakeY[index]) {
            session.gameOver = true;
            return;
        }
    }

    Point head;
    head.x = session.snakeX[0];
    head.y = session.snakeY[0];
    if (isOnObstacle(head, session.obstacles, session.obstacleCount)) {
        session.gameOver = true;
        return;
    }

    if (session.snakeX[0] == session.food.x && session.snakeY[0] == session.food.y) {
        growSnake(&session.snakeLength);
        if (session.snakeLength < MAX_SNAKE_LENGTH) {
            session.snakeX[session.snakeLength - 1] = session.snakeX[session.snakeLength - 2];
            session.snakeY[session.snakeLength - 1] = session.snakeY[session.snakeLength - 2];
        }

        session.score += POINTS_PER_FOOD;
        applyLevelProgress(session);
        spawnFood(&session.food, session.snakeX, session.snakeY, session.snakeLength,
                  session.obstacles, session.obstacleCount);
    }
}

// =============================================================================
// Drawing & screens
// =============================================================================
void drawBoard(const GameSession& session, int personalBest) {
    clearScreen();
    cout << "============== NOKIA SNAKE ==============\n";
    cout << " Player: " << session.playerName
         << "   Score: " << session.score
         << "   Level: " << session.level << "\n";
    cout << " Best: " << personalBest
         << "   Obstacles: " << session.obstacleCount << "\n";
    cout << "=========================================\n";

    cout << '+';
    for (int column = 0; column < BOARD_WIDTH; column++) {
        cout << '-';
    }
    cout << "+\n";

    for (int row = 0; row < BOARD_HEIGHT; row++) {
        cout << '|';
        for (int column = 0; column < BOARD_WIDTH; column++) {
            cout << session.board[row][column];
        }
        cout << "|\n";
    }

    cout << '+';
    for (int column = 0; column < BOARD_WIDTH; column++) {
        cout << '-';
    }
    cout << "+\n";
    cout << " W/A/S/D move | P pause | X quit\n";
    cout << " O head  o body  * food  # obstacle\n";
}

void showBanner() {
    clearScreen();
    cout << "\n";
    cout << "  ################################\n";
    cout << "  #                              #\n";
    cout << "  #      N O K I A  S N A K E    #\n";
    cout << "  #        CS-101 Project        #\n";
    cout << "  #                              #\n";
    cout << "  ################################\n\n";
}

void showHowToPlay() {
    clearScreen();
    cout << "============== HOW TO PLAY ==============\n\n";
    cout << "  Enter a username, then guide the snake.\n";
    cout << "  Eat * food to grow, score points, and level up.\n";
    cout << "  Every " << POINTS_PER_LEVEL << " points raises your level.\n";
    cout << "  Higher levels move faster and add # obstacles.\n\n";
    cout << "  Avoid walls, your body, and obstacles.\n\n";
    cout << "  W - Up       S - Down\n";
    cout << "  A - Left     D - Right\n";
    cout << "  P - Pause    X - Quit to menu\n\n";
    waitForKey();
}

void showLeaderboard() {
    PlayerRecord players[MAX_PLAYERS];
    int count = loadPlayers(players, MAX_PLAYERS);

    clearScreen();
    cout << "============== LEADERBOARD ==============\n\n";

    if (count == 0) {
        cout << "  No player records yet. Play a game first!\n\n";
        waitForKey();
        return;
    }

    sortPlayersByScoreDescending(players, count);

    cout << "  Rank  Name                      Score  Level\n";
    cout << "  ----  ------------------------  -----  -----\n";

    int shown = count;
    if (shown > 10) {
        shown = 10;
    }

    for (int index = 0; index < shown; index++) {
        cout << "  " << (index + 1);
        if (index + 1 < 10) {
            cout << "   ";
        } else {
            cout << "  ";
        }

        cout << players[index].name;
        int namePadding = MAX_NAME_LENGTH - static_cast<int>(strlen(players[index].name));
        for (int space = 0; space < namePadding; space++) {
            cout << ' ';
        }

        cout << "  " << players[index].highScore
             << "     " << players[index].highestLevel << "\n";
    }

    cout << "\n  Overall best score (recursion): "
         << findMaxScoreRecursive(players, count) << "\n\n";
    waitForKey();
}

void showConceptsDemo() {
    clearScreen();
    cout << "========= CONCEPTS DEMO (viva) =========\n\n";

    int demoScore = 10;
    cout << "  Start score: " << demoScore << "\n";

    addBonusByValue(demoScore);
    cout << "  After pass-by-value (+5): " << demoScore << " (unchanged)\n";

    addBonusByReference(demoScore);
    cout << "  After pass-by-reference (+5): " << demoScore << " (changed)\n";

    int first = 3;
    int second = 7;
    cout << "  Before swap via pointers: a=" << first << " b=" << second << "\n";
    swapInt(&first, &second);
    cout << "  After  swap via pointers: a=" << first << " b=" << second << "\n\n";

    waitForKey();
}

void runGame() {
    char playerName[MAX_NAME_LENGTH];
    GameSession session;
    PlayerRecord players[MAX_PLAYERS];
    int playerCount = loadPlayers(players, MAX_PLAYERS);

    clearScreen();
    cout << "============== NEW GAME ==============\n\n";
    readPlayerName(playerName);

    int existingIndex = findPlayerIndex(players, playerCount, playerName);
    int personalBest = 0;
    int personalBestLevel = 1;

    if (existingIndex >= 0) {
        personalBest = players[existingIndex].highScore;
        personalBestLevel = players[existingIndex].highestLevel;
        cout << "\n  Welcome back, " << playerName << "!\n";
        cout << "  Your best score: " << personalBest
             << " | Highest level: " << personalBestLevel << "\n";
    } else {
        cout << "\n  New player registered: " << playerName << "\n";
    }
    sleepMs(900);

    initGame(session, playerName);

    while (!session.gameOver) {
        placeEntities(session.board, session);
        drawBoard(session, personalBest);
        handleInput(session.direction, session.gameOver, session.quitToMenu);
        if (session.gameOver) {
            break;
        }
        moveSnake(session);
        sleepMs(getDelayForLevel(session.level));
    }

    if (!session.quitToMenu) {
        updateOrAddPlayer(players, &playerCount, session.playerName,
                          session.score, session.level);
        savePlayers(players, playerCount);

        int playerIndex = findPlayerIndex(players, playerCount, session.playerName);
        personalBest = (playerIndex >= 0) ? players[playerIndex].highScore : session.score;
        int topScore = findMaxScoreRecursive(players, playerCount);

        clearScreen();
        cout << "\n  ============ GAME OVER ============\n";
        cout << "  Current score: " << session.score << "\n";
        cout << "  Best score: " << personalBest << "\n";
        cout << "  Top score: " << topScore << "\n\n";
        cout << "  Press any key to go to main menu...\n";
        readKey();
    } else {
        clearScreen();
        cout << "\n  ============ GAME OVER ============\n";
        cout << "  Player: " << session.playerName << "\n";
        cout << "  Final score: " << session.score << "\n";
        cout << "  Level reached: " << session.level << "\n";
        cout << "  Snake length: " << session.snakeLength << "\n";
        cout << "  Body segments: ";
        printSnakeSegments(session.snakeX, session.snakeY, session.snakeLength - 1);
        cout << "\n\n";
        cout << "  Quit early - score not saved.\n";
        cout << "\n  Press any key to go to main menu...\n";
        readKey();
    }
}

void mainMenu() {
    bool running = true;

    while (running) {
        showBanner();
        cout << "  1. Play\n";
        cout << "  2. How to Play\n";
        cout << "  3. Leaderboard\n";
        cout << "  4. Concepts Demo\n";
        cout << "  5. Exit\n\n";
        cout << "  Choose: ";

        char choice;
        cin >> choice;
        cin.ignore(10000, '\n');

        switch (choice) {
            case MENU_PLAY:
                runGame();
                break;
            case MENU_HOW_TO:
                showHowToPlay();
                break;
            case MENU_LEADERBOARD:
                showLeaderboard();
                break;
            case MENU_CONCEPTS:
                showConceptsDemo();
                break;
            case MENU_EXIT:
                running = false;
                cout << "\n  Thanks for playing!\n";
                break;
            default:
                cout << "\n  Invalid choice.\n";
                waitForKey();
                break;
        }
    }
}

int main() {
    srand(static_cast<unsigned int>(time(NULL)));
    mainMenu();
    return 0;
}
