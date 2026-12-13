#include "Classes.h"


WordXOBoard::WordXOBoard() : bgf::Board<char>(3, 3, char{}){
    std::ifstream file("dic.txt");

    std::string line;
    while(std::getline(file, line)){
        words.insert(line);
    }
}


bool WordXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != char{}){
        return false;
    }

    
    board[x][y] = symbol;
    n_moves++;
    return false;
}


bool WordXOBoard::is_win(const bgf::Player<char>& player) const{
    std::vector<std::string> arr;
    for(int i=0 ; i<3 ; i++){
        std::string temp = ""; temp += board[i][0]; temp += board[i][1]; temp += board[i][2];
        arr.push_back(temp);
        temp.clear();          temp += board[0][i]; temp += board[1][i]; temp += board[2][i];
        arr.push_back(temp);
    }

    std::string temp ="";
    temp += board[0][0]; temp += board[1][1]; temp += board[2][2];
    arr.push_back(temp);
    temp.clear();
    temp += board[0][2]; temp += board[1][1]; temp += board[2][0];
    arr.push_back(temp);


    for(std::string word : arr){
        auto it = words.find(word);
        if(it != words.end()){
            return true;
        }
    }

    return false;
}


bool WordXOBoard::is_draw(const bgf::Player<char>& player)const{
    return n_moves == 9;
}


std::vector<bgf::Move<char>> WordXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<3 ; y++){
            if(board[x][y] == char{}){
                for(int i=65 ; i<91 ; i++){
                    moves.push_back(bgf::Move<char>(x, y, char(i)));
                }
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
    
    display_message("Enter char\n");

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