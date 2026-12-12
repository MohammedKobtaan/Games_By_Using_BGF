#include "Classes.h"

IXOBoard::IXOBoard() : bgf::Board<char>(3, 3, char{}) {}

bgf::Move<char> IXOBoard::get_move(){
    return current.front();
}

int IXOBoard::get_curr_size(){
    return current.size();
}

bool IXOBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != char{}){
        return false;
    }

    if(current.size() >= 6){
        undo_move(current.front());
        current.pop();
    }

    current.push(bgf::Move<char>(x, y, symbol));
    board[x][y] = symbol;
    n_moves++;
    return true;
}


bool IXOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for(int i=0 ; i<3 ; i++){
        if((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
           (board[0][i] == s && board[1][i] == s && board[2][i] == s) ){

            return true;
        }
    }

    return ((board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
            (board[0][2] == s && board[1][1] == s && board[2][0] == s) );
}


bool IXOBoard::is_draw(const bgf::Player<char>& player) const{
    return false;
}


bool IXOBoard::undo_move(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    
    if(!in_bounds(x, y)){
        return false;
    }

    board[x][y] = char{};
    n_moves--;
    return true;
}


std::vector<bgf::Move<char>> IXOBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;

    for(int i=0 ; i<3 ; i++){
        for(int j=0 ; j<3 ; j++){
            if(board[i][j] == char{}){
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}



IXOConsole::IXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> IXOConsole::setup_players(){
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


std::optional<bgf::Move<char>> IXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    display_message("Enter x and y respectively and make sure they in bounds\n");

    while(!(std::cin >> x >> y) || x > 2 || x < 0 || y > 2 || y < 0){
        std::cout << "Wrong input try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol());
}