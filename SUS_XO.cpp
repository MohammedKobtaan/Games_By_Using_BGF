#include "Classes.h"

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
    check(move);
    return true;
}


void SUSXOBoard::check(const bgf::Move<char>& move){
    int temp = 0;

    for(int x=0 ; x<3 ; x++){
        if(board[x][0] == 'S' && board[x][1] == 'U' && board[x][2] == 'S'){
            temp++;
        }

        if(board[0][x] == 'S' && board[1][x] == 'U' && board[2][x] == 'S'){
            temp++;
        }
    }

    (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') ? temp++ : temp = temp;
    (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') ? temp++ : temp = temp;

    if(temp > last_num){
        char s = move.get_symbol();

        if(s == 'S'){
            count_s += (temp-last_num);
            last_num=temp;
        }
        else{
            count_u += (temp-last_num);
            last_num=temp;
        }
    }

    return;
}


bool SUSXOBoard::is_win(const bgf::Player<char>& player) const{
    if(n_moves != 9){
        return false;
    }

    char s = player.get_symbol();

    if(s == 'S'){
        return count_s > count_u;
    }else{
        return count_u > count_s;
    }
}


bool SUSXOBoard::is_draw(const bgf::Player<char>& player)const {
    if(n_moves != 9) return false;

    return count_s == count_u;
}


bool SUSXOBoard::is_lose(const bgf::Player<char>& player) const{
    if(n_moves != 9){
        return false;
    }

    char s = player.get_symbol();

    if(s == 'U'){
        return count_s > count_u;
    }else{
        return count_u > count_s;
    }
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
    auto create = [this](std::string label, char symbol) -> std::shared_ptr<bgf::Player<char>>{
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if(type == bgf::PlayerType::HUMAN){
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        } else if (type == bgf::PlayerType::RANDOM){
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create("Player S", 'S'),
        create("Player U", 'U')
    };
}


std::optional<bgf::Move<char>> SUSXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    display_message("Enter the position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>2 || x<0 || y>2 || y<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol());
}