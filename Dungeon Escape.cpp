#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <conio.h>
using namespace std;

const int ROWS = 13;
const int COLS = 38;
const int ENEMIES = 3;

bool run = true;
int health = 100;
int score = 0;
int stage = 1;
int enemyDelay = 200;

int playerX, playerY;
int enemyX[ENEMIES], enemyY[ENEMIES];

char stage1[ROWS][COLS] = {
    "#####################################",
    "# -----|       |------|       |---  #",
    "#     |   M   |      |    T   |     #",
    "# --- |       |  T   | ---  | ---   #",
    "# |      |------|  |------|     |   #",
    "# |  B      |          |   B   |    #",
    "# |------  |----|  |------|  |----  #",
    "#        |      T   |             E #",
    "#   T    |   |------| |      M      #",
    "#------  |   T      |  ------  |--- #",
    "#        ----  |--|  ----           #",
    "#   M            B           B      #",
    "#####################################"};

char stage2[ROWS][COLS] = {
    "#####################################",
    "#     |     T |------|   B     |--- #",
    "#   M |       |      |       |      #",
    "# --- |  B    |  T   | ---   | ---  #",
    "# |      |------|      |------|   T #",
    "# |   T      |    M        B   |    #",
    "# |------  |----|  |------|  |----  #",
    "#    B       |      T   |          E#",
    "#   T    |   |------| |      M      #",
    "#------  |   T      |  ------  |--- #",
    "#        ----  |--|  ----           #",
    "#   M            B           B      #",
    "#####################################"};

char stage3[ROWS][COLS] = {
    "#####################################",
    "#     |   T   |------|   B     |--- #",
    "#   M |       |      |       |      #",
    "# --- |  B    |  T   | ---   | ---  #",
    "# |      |------|      |------|   T #",
    "# |   T      |    M        B   |    #",
    "# |------  |----|  |------|  |----  #",
    "#    B       |      T   |          E#",
    "#   T    |   |------| |      M      #",
    "#------  |   T      |  ------  |--- #",
    "#        ----  |--|  ----           #",
    "#   M            B           B      #",
    "#####################################"};

char (*map)[COLS];

void clearScreen();
void setCursorPosition(int x, int y);
void loadingScreen();
void printMaze();
bool movePlayer(int x, int y);
bool moveEnemies();
bool loadStage(int s);
bool checkint(int input);
void resetGame();

int main()
{
    srand(time(0));

    bool playAgain = true;
    while (playAgain)
    {
        resetGame();

        clearScreen();
        cout << "\n";
        cout << "=============================================\n";
        cout << "         D U N G E O N  E S C A P E  \n";
        cout << "=============================================\n";
        cout << "      Survive the maze. Escape alive!\n";
        cout << "=============================================\n\n";

        system("pause");
        loadingScreen();
        clearScreen();

        cout << "Pico, the fearless explorer, is trapped in a labyrinth of deadly dungeons. ";
        cout << "To survive, he must outsmart Mahito, the cursed spirit who twists souls with a singletouch, ";
        cout << "avoid deadly traps lurking around every corner, and collect priceless treasures. ";
        cout << "Can you guide Pico through the perilous maze and keep him alive? ";
        cout << "Your adventure begins now GOOD LUCK!" << endl;

        system("pause");
        loadingScreen();

        clearScreen();

        int choice;
        cout << "\n";
        cout << "========================================\n";
        cout << "          Select Difficulty Level        \n";
        cout << "========================================\n";
        cout << "1. Easy   - For a relaxed escape\n";
        cout << "2. Medium - A fair challenge awaits\n";
        cout << "3. Hard   - Only the bravest survive\n";
        cout << "Choice: ";

        cin >> choice;
        while (!checkint(choice) || (choice < 1 || choice > 3))
        {
            cout << "Invalid input. Please enter (1, 2, or 3): ";
            cin >> choice;
        }

        if (choice == 1)
        {
            enemyDelay = 250;
        }
        else if (choice == 2)
        {
            enemyDelay = 180;
        }
        else
        {
            enemyDelay = 120;
        }
        loadingScreen();
        clearScreen();
        cout << "\n";
        cout << "=============================================\n";
        cout << "         Starting Dungeon Escape...\n";
        cout << "      Prepare yourself for adventure!\n";
        cout << "=============================================\n\n";

        cout << "=============================================\n";
        cout << "        Difficulty Selected: ";
        if (choice == 1)
        {
            cout << "EASY";
        }
        else if (choice == 2)
        {
            cout << "MEDIUM";
        }
        else
        {
            cout << "HARD";
        }
        cout << "\n=============================================\n\n";

        loadingScreen();

        while (stage <= 3 && health > 0)
        {
            clearScreen();
            cout << "Starting Stage " << stage << "...\n";

            loadingScreen();

            if (!loadStage(stage))
            {
                cout << "Error loading stage " << stage << ". Exiting.\n";
                return 1;
            }
            run = true;

            DWORD lastEnemyMove = GetTickCount();
            bool redraw = true;

            while (run && health > 0)
            {
                if (redraw)
                {
                    setCursorPosition(0, 0);
                    printMaze();
                    cout << "\nHealth: " << health
                         << "  Score: " << score
                         << "  Stage: " << stage << endl;
                    cout << "Arrow keys or WASD: Move | Q: Quit | M: Enemy | B: Bomb | T: Treasure | E: Exit\n";

                    redraw = false;
                }

                if (_kbhit())
                {
                    int key = _getch();
                    bool moved = false;
                    if (key == 0 || key == 224)
                    {
                        key = _getch();
                        switch (key)
                        {
                        case 72:
                            moved = movePlayer(playerX - 1, playerY);
                            break;
                        case 80:
                            moved = movePlayer(playerX + 1, playerY);
                            break;
                        case 75:
                            moved = movePlayer(playerX, playerY - 1);
                            break;
                        case 77:
                            moved = movePlayer(playerX, playerY + 1);
                            break;
                        }
                    }
                    else
                    {
                        switch (toupper(key))
                        {
                        case 'W':
                            moved = movePlayer(playerX - 1, playerY);
                            break;
                        case 'S':
                            moved = movePlayer(playerX + 1, playerY);
                            break;
                        case 'A':
                            moved = movePlayer(playerX, playerY - 1);
                            break;
                        case 'D':
                            moved = movePlayer(playerX, playerY + 1);
                            break;
                        case 'Q':
                            run = false;
                            break;
                        }
                    }
                    if (moved)
                        redraw = true;
                }

                if (GetTickCount() - lastEnemyMove >= enemyDelay)
                {
                    if (moveEnemies())
                        redraw = true;
                    lastEnemyMove = GetTickCount();
                }

                Sleep(10);
            }
            stage++;
        }

        clearScreen();
        if (health > 0)
        {
            cout << "\n";
            cout << "=============================================\n";
            cout << "               Y O U   E S C A P E D             \n";
            cout << "=============================================\n";
            cout << "   Freedom is yours — the dungeon falls behind.\n";
            cout << "=============================================\n\n";
        }
        else
        {
            cout << "\n";
            cout << "=============================================\n";
            cout << "             G A M E  O V E R       \n";
            cout << "=============================================\n";
            cout << "      You fought bravely... but fell.\n";
            cout << "=============================================\n\n";
        }

        cout << "Your Final Score: " << score << endl;

        char againChoice;
        cout << "Do you want to play again? (Y/N): ";
        cin >> againChoice;
        while(againChoice != 'Y' && againChoice != 'y' && againChoice != 'N' && againChoice != 'n')
        {
            cout << "Invalid input. Please enter Y or N: ";
            cin >> againChoice;
        }
        if (toupper(againChoice) != 'Y')
        {
            playAgain = false;
        }
    }

    return 0;
}

void resetGame()
{
    health = 100;
    score = 0;
    stage = 1;
    run = true;
}

void clearScreen()
{
    system("cls");
}

void setCursorPosition(int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void loadingScreen()
{
    cout << "Loading";
    for (int i = 0; i < 3; i++)
    {
        cout << ".";
        Sleep(500);
    }
    cout << endl;
}

void printMaze()
{
    for (int i = 0; i < ROWS; i++)
        cout << map[i] << endl;
}

bool movePlayer(int x, int y)
{
    if (x < 0 || x >= ROWS || y < 0 || y >= COLS)
        return false;

    char next = map[x][y];
    if (next == '#' || next == '-' || next == '|' || next == '\0')
        return false;

    if (next == 'B')
    {
        health -= 25;
        map[x][y] = ' ';
    }
    if (next == 'T')
    {
        score += 10;
        map[x][y] = ' ';
    }
    if (next == 'M')
    {
        health -= 25;
        map[x][y] = ' ';
    }
    if (next == 'E')
    {
        run = false;
        return true;
    }

    map[playerX][playerY] = ' ';
    playerX = x;
    playerY = y;
    map[playerX][playerY] = 'P';
    return true;
}

bool moveEnemies()
{
    bool anyMoved = false;
    for (int i = 0; i < ENEMIES; i++)
    {
        int dir = rand() % 4;
        int nx = enemyX[i];
        int ny = enemyY[i];

        if (dir == 0)
            nx--;
        else if (dir == 1)
            nx++;
        else if (dir == 2)
            ny--;
        else
            ny++;

        if (nx < 0 || nx >= ROWS || ny < 0 || ny >= COLS)
            continue;
        if (map[nx][ny] != ' ')
            continue;

        map[enemyX[i]][enemyY[i]] = ' ';
        enemyX[i] = nx;
        enemyY[i] = ny;
        map[nx][ny] = 'M';
        anyMoved = true;

        if (nx == playerX && ny == playerY)
        {
            health = 0;
            run = false;
        }
    }
    return anyMoved;
}

bool loadStage(int s)
{
    if (s == 1)
        map = stage1;
    else if (s == 2)
        map = stage2;
    else if (s == 3)
        map = stage3;
    else
        return false;

    int enemyCount = 0;
    for (int i = 0; i < ROWS && enemyCount < ENEMIES; i++)
    {
        for (int j = 0; j < COLS && enemyCount < ENEMIES; j++)
        {
            if (map[i][j] == 'M')
            {
                enemyX[enemyCount] = i;
                enemyY[enemyCount] = j;
                enemyCount++;
            }
        }
    }

    playerX = 1;
    playerY = 2;
    map[playerX][playerY] = 'P';

    return true;
}

bool checkint(int input)
{
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}