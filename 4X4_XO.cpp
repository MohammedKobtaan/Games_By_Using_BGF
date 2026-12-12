#include "Classes.h"

_4XOBoard::_4XOBoard() : bgf::Board<char>(4, 4, ' '){}


bool _4XOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != ' '){
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    return true;
}


bool _4XOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for(int x=0 ; x<4 ; x++){
        for(int y=0 ; y<2 ; y++){
            if(board[x][y] == s && board[x][y+1] == s && board[x][y+2] == s){
                return true;
            }
        }
    }

    for(int x=0 ; x<2 ; x++){
        for(int y=0 ; y<4 ; y++){
            if(board[x][y] == s && board[x+1][y] == s && board[x+2][y] == s){
                return true;
            }
        }
    }

    for(int x=0 ; x<2 ; x++){
        for(int y=0 ; y<2 ; y++){
            if(board[x][y] == s && board[x+1][y+1] == s && board[x+2][y+2] == s){
                return true;
            }
        }
    }

    for(int x=0 ; x<2 ; x++){
        for(int y=2 ; y<4 ; y++){
            if(board[x][y] == s && board[x+1][y-1] == s && board[x+2][y-2] == s){
                return true;
            }
        }
    }

    return false;
}


bool _4XOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 16 && !is_win(player);
}


std::vector<bgf::Move<char>> _4XOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<4 ; x++){
        for(int y=0 ; y<4 ; y++){
            if(board[x][y] == ' '){
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}


_4XOConsole::_4XOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> _4XOConsole::setup_players(){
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
        create("Player X", 'X'),
        create("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> _4XOConsole::get_human_move(const bgf::Player<char>& player){
    int x, y;
    
    display_message("Enter the position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>3 || x<0 || y>3 || y<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol());
}