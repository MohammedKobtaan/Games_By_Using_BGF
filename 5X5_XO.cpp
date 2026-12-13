#include "Classes.h"

_5XOBoard::_5XOBoard() : bgf::Board<char>(5, 5, ' '){}


bool _5XOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != ' '){
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    check(move);
    return true;
}


void _5XOBoard::check(const bgf::Move<char>& move){
    char s = move.get_symbol();
    int temp = 0;

    for(int x=0 ; x<5 ; x++){
        for(int y=0 ; y<3 ; y++){
            if(board[x][y] == s && board[x][y+1] == s && board[x][y+2] == s){
                temp++;
            }
        }
    }

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<5 ; y++){
            if(board[x][y] == s && board[x+1][y] == s && board[x+2][y] == s){
                temp++;
            }
        }
    }

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<3 ; y++){
            if(board[x][y] == s && board[x+1][y+1] == s && board[x+2][y+2] == s){
                temp++;
            }
        }
    }

    for(int x=0 ; x<3 ; x++){
        for(int y=2 ; y<5 ; y++){
            if(board[x][y] == s && board[x+1][y-1] == s && board[x+2][y-2] == s){
                temp++;
            }
        }
    }


    if(s == 'X'){
        count_x = temp;
    }else{
        count_o = temp;
    }

    return;
}


bool _5XOBoard::is_win(const bgf::Player<char>& player) const{
    if(n_moves != 24){
        return false;
    }

    char s = player.get_symbol();

    if(s == 'X'){
        return count_x > count_o;
    }else{
        return count_o > count_x;
    }
}


bool _5XOBoard::is_draw(const bgf::Player<char>& player)const{
    return n_moves == 24 && count_o == count_x;
}


bool _5XOBoard::is_lose(const bgf::Player<char>& player) const{
    if(n_moves != 24){return false;}

    char s = player.get_symbol();

    if(s == 'O'){
        return count_x > count_o;
    }else{
        return count_o > count_x;
    }
}


std::vector<bgf::Move<char>> _5XOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<5 ; x++){
        for(int y=0 ; y<5 ; y++){
            if(board[x][y] == ' '){
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}

_5XOConsole::_5XOConsole() : bgf::ConsoleUI<char>(3){}

std::array<std::shared_ptr<bgf::Player<char>>, 2> _5XOConsole::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> _5XOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    display_message("Enter the position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>4 || x<0 || y>4 || y<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol());
}


void _5XOConsole::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    for(int y=0 ; y<5 ; y++){
        std::cout << "   " << y;
    }

    std::cout << '\n';

    for(int x=0 ; x<5 ; x++){
        std::cout << x << "|";

        for(int y=0 ; y<5 ; y++){
            std::cout << ' ' << matrix[x][y] << " |";
        }
        std::cout << "\n ---------------------\n";
    }

    std::cout << std::endl;
}