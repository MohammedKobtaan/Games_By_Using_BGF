#include "Classes.h"
#include "algorithm"


ObstaclesXOBoard::ObstaclesXOBoard() : bgf::Board<char>(6, 6, ' '){}

void ObstaclesXOBoard::make_obstacle(){
    std::vector<bgf::Move<char>> valid = get_valid_moves('#');

    std::mt19937 random{ std::random_device{}()};
    std::shuffle(valid.begin(), valid.end(), random);

    update_board(valid[0]);
    update_board(valid[1]);
}


bool ObstaclesXOBoard::update_board(const bgf::Move<char>& move){
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || board[x][y] != ' '){
        return false;
    }


    board[x][y] = symbol;
    if(symbol == '#') return true;
    n_moves++;
    if(symbol != '#' && symbol == 'O'){
        make_obstacle();
    }
    return true;
}


bool ObstaclesXOBoard::is_win(const bgf::Player<char>& player) const{
    char s = player.get_symbol();

    for(int x=0 ; x<6 ; x++){
        for(int y=0 ; y<3 ; y++){
            if(board[x][y] == s && board[x][y+1] == s && board[x][y+2] == s && board[x][y+3] == s){
                return true;
            }
        }
    }

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y< 6 ; y++){
            if(board[x][y] == s && board[x+1][y] == s && board[x+2][y] == s && board[x+3][y] == s){
                return true;
            }
        }
    }

    for(int x=0 ; x<3 ; x++){
        for(int y=0 ; y<3 ; y++){
            if(board[x][y] == s && board[x+1][y+1] == s && board[x+2][y+2] == s && board[x+3][y+3] == s){
                return true;
            }
        }
    }

    for(int x=0 ; x<3 ; x++){
        for(int y=3 ; y<6 ; y++){
            if(board[x][y] == s && board[x+1][y-1] == s && board[x+2][y-2] == s && board[x+3][y-3] == s){
                return true;
            }
        }
    }

    return false;
}


bool ObstaclesXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 18;
}


std::vector<bgf::Move<char>> ObstaclesXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<6 ; x++){
        for(int y=0 ; y<6 ; y++){
            if(board[x][y] == ' '){
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}


ObstaclesXOConsole::ObstaclesXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> ObstaclesXOConsole::setup_players(){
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


std::optional<bgf::Move<char>> ObstaclesXOConsole::get_human_move(const bgf::Player<char>& player){
    int x, y;
    display_message("Enter x and y respectively and make sure they in bounds\n");

    while(!(std::cin >> x >> y) || x > 5 || x < 0 || y > 5 || y < 0){
        std::cout << "Wrong input try again.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol());
}


void ObstaclesXOConsole::display_board_matrix(const std::vector<std::vector<char>>& matrix) const{
    for(int y=0 ; y<6 ; y++){
        std::cout << "    " << y;
    }

    std::cout << '\n';

    for(int x=0 ; x<6 ; x++){
        std::cout << x;
        for(int y=0 ; y<6 ; y++){
            std::cout << " |  " << matrix[x][y];
        }

        std::cout << '\n';
    }
}