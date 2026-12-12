#include "Classes.h"


WordXOBoard::WordXOBoard() : bgf::Board<char>(3, 3, char{}){
    std::cout << "Enter word with 3 characters\n";
    std::string temp;
    std::string word = "";

    while(!(std::cin >> temp) || temp.size() > 3 || temp.size() == 0){
        std::cout << "WRONG!\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    for(char &c : temp){
        if(c > 96 && c < 123){
            word += char(c - 32);
            continue;
        }

        word += c;
    }

    set_word(word);
}


bool WordXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != char{}){
        return false;
    }

    for(char i : word){
        if(i == symbol){
            board[x][y] = symbol;
            n_moves++;
            return true;
        }
    }

    return false;
}


bool WordXOBoard::is_win(const bgf::Player<char>& player) const {
    for(int i=0 ; i<3 ; i++){
        if(board[i][0] == word.at(0) && board[i][1] == word.at(1) && board[i][2] == word.at(2) ||
           board[i][2] == word.at(0) && board[i][1] == word.at(1) && board[i][0] == word.at(2) ||
           board[0][i] == word.at(0) && board[1][i] == word.at(1) && board[2][i] == word.at(2) ||
           board[2][i] == word.at(0) && board[1][i] == word.at(1) && board[0][i] == word.at(2)){
            return true;
        }
    }

    return {(board[0][0] == word.at(0) && board[1][1] == word.at(1) && board[2][2] == word.at(2)) ||
            (board[2][2] == word.at(0) && board[1][1] == word.at(1) && board[0][0] == word.at(2)) ||
            (board[0][2] == word.at(0) && board[1][1] == word.at(1) && board[2][0] == word.at(2)) ||
            (board[2][0] == word.at(0) && board[1][1] == word.at(1) && board[0][2] == word.at(2)) };
}


bool WordXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}


std::vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<3 ; y++){
            if(board[x][y] == char{}){
                moves.push_back(bgf::Move<char>(x, y, word.at(0)));
                moves.push_back(bgf::Move<char>(x, y, word.at(1)));
                moves.push_back(bgf::Move<char>(x, y, word.at(2)));
            }
        }
    }

    return moves;
}


WordXOConsole::WordXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> WordXOConsole::setup_players() {
    std::string name = prompt_player_name("your");

    return{
        std::make_shared<bgf::Player<char>>(name, char{}, bgf::PlayerType::HUMAN),
        std::make_shared<bgf::RandomPlayer<char>>("opponent", char{})
    };
}


std::optional<bgf::Move<char>> WordXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    
    display_message("Enter the position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>2 || x<0 || y>2 || y<0){
        display_message("Wrong input try again\n");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    char symbol;
    
    display_message("Enter char you want enter and make sure it's in the word\n");

    while(!(std::cin >> symbol)){
        display_message("Wrong input\n");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    if(symbol > 96 && symbol < 123){
        symbol -= 32;
    }

    return bgf::Move(x, y, symbol);
}