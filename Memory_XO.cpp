#include "Classes.h"


MemoryXOBoard::MemoryXOBoard() : bgf::Board<char>(3, 3, ' '){}


bool MemoryXOBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char s = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != ' '){
        return false;
    }

    n_moves++;
    board[x][y] = s;
    return true;
}


bool MemoryXOBoard::is_win(const bgf::Player<char>& player) const{
    char s = player.get_symbol();

    for(int i=0 ; i<3 ; i++){
        if((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
           (board[0][i] == s && board[1][i] == s && board[2][i] == s)  ){

            return true;
        }
    }

    return ((board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
            (board[0][2] == s && board[1][1] == s && board[2][0] == s) );
}


bool MemoryXOBoard::is_draw(const bgf::Player<char>& player) const{
    return n_moves == 9;
}


std::vector<bgf::Move<char>> MemoryXOBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<3 ; y++){
            if(board[x][y] == ' '){
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}


MemoryXOConsole::MemoryXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryXOConsole::setup_players(){
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> MemoryXOConsole::get_human_move(const bgf::Player<char>& player){
    int x, y;
    
    display_message("Enter x and y respectively\n");

    while(!(std::cin >> x >> y)){
        display_message("WRONG!\n");
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.clear();
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


void MemoryXOConsole::display_board_matrix(const std::vector<std::vector<char>>& matrix) const{
    for(int y=0 ; y<3 ; y++){
        std::cout << "    " << y;
    }

    std::cout << '\n';

    for(int x=0 ; x<3 ; x++){
        std::cout << x;
        for(int y=0 ; y<3 ; y++){
            std::cout << " |  " << (matrix[x][y] == ' ' ? ' ' : '#');
        }
        std::cout << '\n';
    }
}