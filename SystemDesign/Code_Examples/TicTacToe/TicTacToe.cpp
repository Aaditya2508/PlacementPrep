// Tic Tac Toe Game
// How to handle concurrency ? ---> using lock in board->makeMove()

#include <bits/stdc++.h>
using namespace std;

class Player
{
    int id;
    string name;
    char symbol;

public:
    Player(int id, string name, char symbol)
    {
        this->id = id;
        this->name = name;
        this->symbol = symbol;
    }

    int getId() const { return this->id; }
    string getName() const { return this->name; }
    char getSymbol() const { return this->symbol; }
};

class Board
{
    vector<vector<char>> board;

public:
    Board()
    {
        board.resize(3, vector<char>(3, ' '));
    }

    bool makeMove(int i, int j, Player *player)
    {
        char c = player->getSymbol();
        // if (c != 'X' || c != 'O')
        // {
        //     cout << "Invalid Move.... \n";
        //     return false;
        // }
        if (i < 0 || i >= 3 || j < 0 || j >= 3)
        {
            cout << "Invalid Move.... \n";
            return false;
        }

        if(board[i][j] != ' '){
            cout << "Already Filled.... Try Again.\n";
            return false;
        }

        this->board[i][j] = c;
        return true;
    }

    int isWon(Player *player)
    {
        // rows
        for (int i = 0; i < 3; ++i)
        {
            if (board[i][0] != ' ' && board[i][0] == board[i][1] && board[i][1] == board[i][2])
            {
                return true;
            }
        }

        // cols
        for (int j = 0; j < 3; ++j)
        {
            if (board[0][j] != ' ' && board[0][j] == board[1][j] && board[1][j] == board[2][j])
            {
                return true;
            }
        }

        // diagonals
        if (board[0][0] != ' ' && board[0][0] == board[1][1] && board[1][1] == board[2][2])
        {
            return true;
        }

        if (board[0][3] != ' ' && board[0][3] == board[1][1] && board[1][1] == board[2][0])
        {
            return true;
        }

        return false;
    }

    bool isFull()
    {
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                if (board[i][j] == ' ')
                    return false;
            }
        }
        return true;
    }

    void clearBoad()
    {
        board.resize(3, vector<char>(3, ' '));
    }

    void printBoard()
    {
        cout << "----------------------Current Borad status : -----------------------\n";
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
            {
                if(board[i][j] == ' ') cout << '-' << " ";
                else cout << board[i][j] << " ";
            }
            cout << endl;
        }
    }

    vector<vector<char>> getBorad() const { return this->board; }
};

class TicTacToe
{
    Board *board;
    pair<Player *, Player *> players;

    Player *currPlayer;

    void switchPlayer(){
        if(currPlayer == players.first){
            currPlayer = players.second;
        }
        else{
            currPlayer = players.first;
        }
    }

public:
    TicTacToe(pair<Player *, Player *> players)
    {
        this->board = new Board();
        this->players = players;
        currPlayer = players.first;
    }

    void play()
    {
        board->printBoard();
        bool wonAtLastMove = false;

        while (!board->isFull())
        {
            cout << currPlayer->getName() << "'s turn\n";

            int row, col;
            cout << "Enter row no in range [0, 2] : ";
            cin >> row;
            cout << "Enter column no. in between [0, 2] : ";
            cin >> col;

            if( board->makeMove(row, col, currPlayer)){
                
                board->printBoard();

                if (board->isWon(currPlayer))
                {
                    if(board->isFull()) wonAtLastMove = false;
                    cout << currPlayer->getName() << " wins...\n";
                    break;
                }

                cout << "--------------------------------------------------\n";

                switchPlayer();
            }
        }

        if(board->isFull() && !wonAtLastMove){
            cout << "Game Draw...\n";
        }
    }
};

int main()
{
    Player* player1 = new Player(1, "Jay", 'O');
    Player* player2 = new Player(2, "Dhyey", 'X');
    
    
    TicTacToe* game = new TicTacToe(make_pair(player1, player2));
    
    game->play();


    return 0;
}
