#include "Classes.h"


UltimateXOBoard::UltimateXOBoard() : bgf::Board<char>(9, 9, ' '){}


bool UltimateXOBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y)){return false;}

    if(last_move.get_x() == -1)
    {
        board[x][y] = symbol;
        n_moves++;
        last_move = bgf::Move<char>(x, y, ' ');
        return true;
    }

    int x1 = last_move.get_x();
    int y1 = last_move.get_y();

    
    while(x1 > 2){
        x1 -= 3;
    }

    while(y1 > 2){
        y1 -= 3;
    }

    if(!(x >= x1*3 && x <= (x1*3)+2 && y >= y1*3 && y <= (y1*3)+2)){
        return false;
    }

    if(board[x][y] != ' ') return false;
    board[x][y] = symbol;
    n_moves++;
    last_move = bgf::Move<char>(x, y, ' ');
    return true;
}


bool UltimateXOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    bool test[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<3 ; y++){
            // MAIN
            for(int x1 = x*3 ; x1 < (x*3)+2 ; x1++){
                if(board[x1][y*3] == s && board[x1][(y*3)+1] == s && board[x1][(y*3)+2] == s ||
                   board[y*3][x1] == s && board[(y*3)+1][x1] == s && board[(y*3)+2][x1] == s ){
                    test[x][y] = true;
                }
            }

            test[x][y] = (board[x*3][y*2] == s && board[x*3+1][y*3+1] == s && board[x*3+2][y*3+2] == s ||
                          board[x*3][y*3+2] == s && board[x*3+1][y*3+1] == s && board[x*3+2][y*3] == s );
        }
    }

    for(int x=0 ; x<3 ; x++){
        if((test[x][0] && test[x][1] && test[x][2] ||
           test[0][x] && test[1][x] && test[2][x])  ){
            return true;
        }
    }


    return ((test[0][0] && test[1][1] && test[2][2]) || 
            (test[0][2] && test[1][1] && test[2][0])  );
}


bool UltimateXOBoard::is_draw(const bgf::Player<char>& player) const{
    return n_moves == 81;
}


std::vector<bgf::Move<char>> UltimateXOBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;

    if(last_move.get_x() == -1){
        for(int x=0 ; x<9 ; x++){
            for(int y=0 ; y<9 ; y++){
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }

        return moves;
    }

    int x = last_move.get_x();
    int y = last_move.get_y();

    while(x > 2){
        x -= 3;
    }

    while (y > 2)
    {
        y -= 3;
    }

    for(int x1 = x*3 ; x1 <= x*3+2 ; x1++){
        for(int y1 = y*3 ; y1 <= y*3+2 ; y1++){
            if(board[x1][y1] == ' '){
                moves.push_back(bgf::Move<char>(x1, y1, symbol));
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