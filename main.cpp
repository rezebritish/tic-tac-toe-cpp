#include <iostream>
#include <vector>
#include <string>
using namespace std;

void print_map (const vector<vector <char> > &map)  {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            cout << map[i][j] << " ";
        }
        cout << "\n";
    }
}

bool is_move_correct (const vector<vector<char> >& map, char cellNumber ) {
    int n = cellNumber - '0';

    int row = (n-1) / 3; // Делим на 3, чтобы узнать номер строки (0, 1 или 2)
    int col = (n-1) % 3; // Берём остаток, чтобы узнать номер колонки (0, 1 или 2)

    // Возвращаем true, если в этой ячейке НЕ 'O' и НЕ 'X'
    return map[row][col] != 'O' && map[row][col] != 'X';
}

char get_player_cell_number (const vector<vector<char> >& map) {
    string input;

    while (getline(cin, input)) {
        if (!input.empty() && input.back() == '\r') input.pop_back(); 
        if (input.size() != 1 || input[0] < '1' || input[0] > '9') {
            cout << "Неверный ввод. Пожалуйста, введите цифру от 1 до 9." << "\n";
            continue;
        }

        char cell_char = input[0];

        if (!(is_move_correct(map, cell_char))) {
            cout << "Неверный ввод. Пожалуйста, введите цифру пустой ячейки." << "\n";
            continue;
        }

        return cell_char;
    }
    return '0';
}

void make_move (vector<vector<char> >& map, char cellNumber, bool isZeroNow ) {
    int n = cellNumber - '0';

    int row = (n-1) / 3;
    int col = (n-1) % 3;

    map[row][col] = (isZeroNow) ?  'O': 'X';
}

bool has_winner (const vector<vector<char> >& map ) {
    for (int i = 0; i < 3; i++) {
        if (map[0][i] == map[1][i] && map[1][i] == map[2][i]) return true;
        if (map[i][0] == map[i][1] && map[i][1] == map[i][2]) return true;
    }
    if (map[0][0] == map[1][1] && map[1][1] == map[2][2]) return true;
    if (map[0][2] == map[1][1] && map[1][1] == map[2][0]) return true;

    return false;
}

int main()
{
    vector<vector<char> > map =
    {
        {'1', '2', '3'},
        {'4', '5', '6'},
        {'7', '8', '9'}
    };

    int moveCount = 0;

    while (!(has_winner(map)) && moveCount < 9) {
        if (moveCount % 2 == 0) cout << "Ходят крестики" <<"\n";

        else cout << "Ходят нолики" <<"\n";

        print_map(map);

        cout << "Введите цифру вашего хода:" <<"\n";

        char input = get_player_cell_number(map);

        make_move(map, input, moveCount % 2 != 0);

        string output;

        if (has_winner(map)) {
            print_map(map);

            output = (moveCount % 2 == 0) ? "Крестики победили!" : "Нолики победили!";

            cout << output << "\n";
            return 0;
        }

        moveCount++;
    }
    print_map(map);

    cout << "Ничья!";

    return 0;
}