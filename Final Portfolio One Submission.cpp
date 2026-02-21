#include <iostream>
#include <vector>
#include <string>

using namespace std;

vector<vector<vector<char>>> dungeons;
vector<string> dungeonNames;

struct Player {
    int hp;
    int str;
    int def;
    int keys;
};

void printDungeon(vector<vector<char>>& dungeon) {
    cout << endl;

    cout << "  ";
    for (int j = 1; j < dungeon[0].size(); j++)
        cout << j << " ";
    cout << endl;

    for (int i = 1; i < dungeon.size(); i++) {
        cout << i << " ";
        for (int j = 1; j < dungeon[i].size(); j++) {
            cout << dungeon[i][j] << " ";
        }
        cout << endl;
    }

    cout << endl;
}

void battle(Player& player) {
    int enemyHP = 30;
    int enemySTR = 8;
    int enemyDEF = 3;

    cout << "An enemy appears!" << endl;

    while (player.hp > 0 && enemyHP > 0) {
        int dmg = player.str - enemyDEF;
        if (dmg < 0) dmg = 0;
        enemyHP -= dmg;
        cout << "You deal " << dmg << " damage." << endl;

        if (enemyHP <= 0) {
            cout << "Enemy defeated!" << endl;
            break;
        }

        dmg = enemySTR - player.def;
        if (dmg < 0) dmg = 0;
        player.hp -= dmg;
        cout << "Enemy deals " << dmg << " damage." << endl;
    }
}

void playDungeon(vector<vector<char>> dungeon) {
    Player player;
    player.hp = 100;
    player.str = 15;
    player.def = 5;
    player.keys = 0;

    int pr = -1, pc = -1;

    for (int i = 1; i < dungeon.size(); i++) {
        for (int j = 1; j < dungeon[i].size(); j++) {
            if (dungeon[i][j] == '@') {
                pr = i;
                pc = j;
            }
        }
    }

    if (pr == -1) {
        cout << "No player found in dungeon!" << endl;
        return;
    }

    while (player.hp > 0) {
        printDungeon(dungeon);

        cout << "HP: " << player.hp
             << "  STR: " << player.str
             << "  DEF: " << player.def
             << "  Keys: " << player.keys << endl;

        cout << "Move (U/Up, D/Down, L/Left, R/Right): ";

        string move;
        cin >> move;

        int nr = pr;
        int nc = pc;

        if (move == "U" || move == "Up" || move == "up") nr--;
        else if (move == "D" || move == "Down" || move == "down") nr++;
        else if (move == "L" || move == "Left" || move == "left") nc--;
        else if (move == "R" || move == "Right" || move == "right") nc++;
        else {
            cout << "Invalid move." << endl;
            continue;
        }

        if (nr < 1 || nr >= dungeon.size() || nc < 1 || nc >= dungeon[0].size()) {
            cout << "Out of bounds!" << endl;
            continue;
        }

        char cell = dungeon[nr][nc];

        if (cell == '#') {
            cout << "A wall blocks your path." << endl;
            continue;
        }

        if (cell == 'D') {
            if (player.keys > 0) {
                cout << "You unlocked the door!" << endl;
                player.keys--;
                dungeon[nr][nc] = '.';
            } else {
                cout << "The door is locked. You need a key." << endl;
                continue;
            }
        }

        if (cell == 'K') {
            cout << "You found a key!" << endl;
            player.keys++;
        }

        if (cell == 'H') {
            cout << "You drink a health potion. +20 HP." << endl;
            player.hp += 20;
        }

        if (cell == 'S') {
            cout << "Your strength increases!" << endl;
            player.str += 5;
        }

        if (cell == 'F') {
            cout << "Your defense increases!" << endl;
            player.def += 3;
        }

        if (cell == 'E') {
            battle(player);
            if (player.hp <= 0) {
                cout << "You were defeated!" << endl;
                return;
            }
        }

        if (cell == 'X') {
            cout << "You reached the goal! Victory!" << endl;
            return;
        }

        dungeon[pr][pc] = '.';
        pr = nr;
        pc = nc;
        dungeon[pr][pc] = '@';
    }

    cout << "Game Over!" << endl;
}

void levelEditor() {
    int rows, cols;

    cout << "Enter number of rows (1-50): ";
    while (!(cin >> rows) || rows < 1 || rows > 50) {
        cout << "Invalid input. Enter a number between 1 and 50: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    cout << "Enter number of columns (1-50): ";
    while (!(cin >> cols) || cols < 1 || cols > 50) {
        cout << "Invalid input. Enter a number between 1 and 50: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    vector<vector<char>> dungeon(rows + 1, vector<char>(cols + 1, '.'));

    string name;
    cout << "Enter dungeon name: ";
    cin >> name;

    bool hasPlayer = false;

    while (true) {
        printDungeon(dungeon);

        cout << "# / Wall" << endl;
        cout << "@ / Player" << endl;
        cout << "X / Goal" << endl;
        cout << "K / Key" << endl;
        cout << "D / Locked Door" << endl;
        cout << "E / Enemy" << endl;
        cout << "H / Health Potion" << endl;
        cout << "S / Strength Potion" << endl;
        cout << "F / Defense Potion" << endl;
        cout << ". / Empty Space" << endl;
        cout << "Q to quit editor" << endl;

        string obj;
        cin >> obj;

        for (int i = 0; i < obj.length(); i++)
            if (obj[i] >= 'A' && obj[i] <= 'Z')
                obj[i] += 32;

        if (obj == "q") break;

        char symbol = '?';

        if (obj == "#" || obj == "wall") symbol = '#';

        else if (obj == "@" || obj == "player") {
            if (hasPlayer) {
                cout << "Player already placed!" << endl;
                continue;
            }
            symbol = '@';
            hasPlayer = true;
        }

        else if (obj == "x" || obj == "goal") symbol = 'X';
        else if (obj == "k" || obj == "key") symbol = 'K';
        else if (obj == "d" || obj == "door") symbol = 'D';
        else if (obj == "e" || obj == "enemy") symbol = 'E';
        else if (obj == "h" || obj == "health") symbol = 'H';
        else if (obj == "s" || obj == "strength") symbol = 'S';
        else if (obj == "f" || obj == "defense") symbol = 'F';
        else if (obj == "." || obj == "empty") symbol = '.';
        else {
            cout << "Invalid object." << endl;
            continue;
        }

        int r, c;

        cout << "Row: ";
        while (!(cin >> r)) {
            cout << "Invalid input. Enter a number: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        cout << "Column: ";
        while (!(cin >> c)) {
            cout << "Invalid input. Enter a number: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        if (r < 1 || r > rows || c < 1 || c > cols) {
            cout << "Invalid position." << endl;
            continue;
        }

        if (dungeon[r][c] == '@')
            hasPlayer = false;

        dungeon[r][c] = symbol;
    }

    dungeons.push_back(dungeon);
    dungeonNames.push_back(name);
}

int main() {
    cout << "Welcome to Magic Tower: Revenge of the Warlock Part VII" << endl;

    vector<vector<char>> d1 = {
        {' ',' ',' ',' ',' ',' '},
        {' ','@','.','.','#','X'},
        {' ','.','#','.','#','.'},
        {' ','.','#','K','.','.'},
        {' ','.','.','.','E','.'},
        {' ','#','#','.','.','.'}
    };

    vector<vector<char>> d2 = {
        {' ',' ',' ',' ',' ',' '},
        {' ','@','.','K','.','X'},
        {' ','#','#','#','.','#'},
        {' ','.','.','.','.','.'},
        {' ','.','E','.','D','.'},
        {' ','.','.','.','.','.'}
    };

    dungeons.push_back(d1);
    dungeonNames.push_back("Tutorial");

    dungeons.push_back(d2);
    dungeonNames.push_back("Castle");

    while (true) {
        cout << endl;
        cout << "1) Enter a dungeon" << endl;
        cout << "2) Design a dungeon" << endl;
        cout << "3) Exit" << endl;
        cout << "Choice: ";

        int choice;
        while (!(cin >> choice)) {
            cout << "Invalid input. Enter a number: ";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        if (choice == 1) {
            cout << "Choose a dungeon:" << endl;
            for (int i = 0; i < dungeonNames.size(); i++)
                cout << i + 1 << ") " << dungeonNames[i] << endl;

            int d;
            while (!(cin >> d) || d < 1 || d > dungeonNames.size()) {
                cout << "Invalid choice: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }

            playDungeon(dungeons[d - 1]);
        }
        else if (choice == 2) {
            levelEditor();
        }
        else if (choice == 3) {
            cout << "Goodbye!" << endl;
            break;
        }
        else {
            cout << "Invalid choice." << endl;
        }
    }

    return 0;
}
