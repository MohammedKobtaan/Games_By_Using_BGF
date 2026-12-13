#include "Classes.h"


UltimateXOBoard::UltimateXOBoard() : bgf::Board<char>(9, 9, ' '){}


bool UltimateXOBoard::is_there_place(int lx, int ly) const{
    for(int x = lx*3 ; x <= lx*3+2 ; x++){
        for(int y = ly*3 ; y <= ly*3+2 ; y++){
            if(board[x][y] == ' ') return true;
        }
    }

    return false;
}


char UltimateXOBoard::small_win(int lx, int ly) const{
    for(char s : {'X', 'O'}){
        for(int x=lx*3 ; x<=lx*3+2 ; x++){
            if((board[x][ly*3] == s && board[x][ly*3+1] == s && board[x][ly*3+2] == s) ||
            (board[lx*3][ly*3+(x-(lx*3))] == s && board[lx*3+1][ly*3+(x-(lx*3))] == s && board[lx*3+2][ly*3+(x-(lx*3))] == s) ){
                return s;
            }
        }

        if((board[lx*3][ly*3] == s && board[lx*3+1][ly*3+1] == s && board[lx*3+2][ly*3+2] == s) ||
            (board[lx*3][ly*3+2] == s && board[lx*3+1][ly*3+1] == s && board[lx*3+2][ly*3] == s)){
            return s;
        }
    }

    return ' ';
}


bool UltimateXOBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y)) return false;

    if(last_move.get_x() == -1){
        board[x][y] = symbol;
        last_move = bgf::Move<char>(x%3, y%3, ' ');
        n_moves++;
        return true;
    }

    int lx=last_move.get_x(), ly=last_move.get_y();

    bool target_open = is_there_place(lx, ly) && small_win(lx, ly) == ' ';
    if(target_open && !(x >= lx*3 && x <= lx*3+2 && y >= ly*3 && y <= ly*3+2)) return false;
    if(small_win(x/3, y/3) != ' ') return false;


    if(board[x][y] != ' ') return false;

    board[x][y] = symbol;
    last_move = bgf::Move<char>(x%3, y%3, ' ');
    n_moves++;
    return true;
}


bool UltimateXOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for(int x=0 ; x<3 ; x++){
        if((small_win(x, 0) == s && small_win(x, 1) == s && small_win(x, 2) == s) ||
           (small_win(0, x) == s && small_win(1, x) == s && small_win(2, x) == s) ){
            return true;
        }
    }

    return ((small_win(0, 0) == s && small_win(1, 1) == s && small_win(2, 2) == s) ||
            (small_win(0, 2) == s && small_win(1, 1) == s && small_win(2, 0) == s) );
}


bool UltimateXOBoard::is_draw(const bgf::Player<char>& player) const{
    return get_valid_moves(player.get_symbol()).empty();
}


std::vector<bgf::Move<char>> UltimateXOBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;

    if(last_move.get_x() == -1){
        for (int x = 0; x<9 ; x++){
            for(int y=0 ; y<9 ; y++){
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
        return moves;
    }

    int lx = last_move.get_x(), ly = last_move.get_y();

    if(is_there_place(lx, ly) && small_win(lx, ly) == ' '){
        for(int x=lx*3 ; x<=lx*3+2 ; x++){
            for(int y=ly*3 ; y<=ly*3+2 ; y++){
                if(board[x][y] == ' ') moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    else{
        for(int x=0 ; x<9 ; x++){
            for(int y=0 ; y<9 ; y++){
                if(board[x][y] == ' ' && small_win(x/3, y/3) == ' ') moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}


UltimateXOConsole::UltimateXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> UltimateXOConsole::setup_players(){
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


std::optional<bgf::Move<char>> UltimateXOConsole::get_human_move(const bgf::Player<char>& player){
    int x, y;
    
    std::cout << "Enter your move x and you respectively.\n";

    while (!(std::cin >> x >> y) || x < 0 || x > 8 || y < 0 || y > 8) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 8: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


void UltimateXOConsole::display_board_matrix(const std::vector<std::vector<char>>& matrix) const{
    for(int y=0 ; y<9 ; y++){
        std::cout << "    " << y;
    }

    std::cout << '\n';

    for(int x=0 ; x<9 ; x++){
        std::cout << x;
        for(int y=0 ; y<9 ; y++){
            std::cout << " |  " << matrix[x][y];
        }

        std::cout << '\n';
    }
}

