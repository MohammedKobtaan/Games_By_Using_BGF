#include "SUS_XO.h"

SUSXOBoard::SUSXOBoard() : bgf::Board<char>(3, 3, char{}){}

bool SUSXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != char{}){
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    return true;
}


bool SUSXOBoard::is_win(const bgf::Player<char>& player) const {

    for(int i=0 ; i<3 ; i++){
        std::string temp = "";
        temp += board[i][0]; temp += board[i][1]; temp += board[i][2];
        std::string temp1 = "";
        temp1 += board[0][i]; temp1 += board[1][i]; temp1 += board[2][i];

        if(temp == "SUS" || temp1 == "SUS"){
            return true;
        }
    }

    std::string temp2 = "", temp3 = "";

    temp2 += board[0][0];  temp2 += board[1][1];  temp2 += board[2][2];
    temp3 += board[0][2];  temp3 += board[1][1];  temp3 += board[2][0];


    return (temp2 == "SUS" || temp3 == "SUS");
}


bool SUSXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);   
}


std::vector<bgf::Move<char>> SUSXOBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;

    for(int i=0 ; i<3 ; i++){
        for(int j=0 ; j<3 ; j++){
            if(board[i][j] == char{}){
                moves.push_back(bgf::Move(i, j, symbol));
            }
        }
    }

    return moves;
}


SUSXOConsole::SUSXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSXOConsole::setup_players() {
    std::string name = prompt_player_name("player S");

    return {
        std::make_shared<bgf::Player<char>>(name, 'S', bgf::PlayerType::HUMAN),
        std::make_shared<bgf::RandomPlayer<char>>("Opponent", 'U')
    };
}


std::optional<bgf::Move<char>> SUSXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    display_message("you play with letter S.\nEnter the position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>2 || x<0 || y>2 || y<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, 'S');
}