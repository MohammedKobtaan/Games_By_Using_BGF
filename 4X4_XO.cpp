#include "Classes.h"

_4XOBoard::_4XOBoard() : bgf::Board<char>(4, 4, ' '){
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';

    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}


bool _4XOBoard::update_board(const bgf::Move<char>& move) {
    int x=move.get_x();
    int y=move.get_y();
    std::optional<int> x1 = move.get_from_x();
    std::optional<int> y1 = move.get_from_y();
    char s = move.get_symbol();
    int oldx = x1.value_or(0);
    int oldy = y1.value_or(0);

    if(!in_bounds(x, y) || board[x][y] != ' ' || x1==std::nullopt || y1==std::nullopt || board[oldx][oldy]!=s){
        return false;
    }

    if(oldy != y && oldx != x) return false;

    if(x > oldx){
        for(int i=oldx+1 ; i<x ; i++){
            if(board[i][y] != ' ') return false;
        }
    } else if (x < oldx) {
        for(int i=x ; i<oldx ; i++){
            if(board[i][y] != ' ') return false;
        }
    } else if (y > oldy) {
        for(int i=oldy+1 ; i<y ; i++){
            if(board[x][i] != ' ') return false;
        }
    } else if (y < oldy) {
        for(int i=y ; i<oldy ; i++){
            if(board[x][i] != ' ') return false;
        }
    }

    board[oldx][oldy] = ' ';
    board[x][y] = s;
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
    return false;
}


std::vector<bgf::Move<char>> _4XOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<4 ; x++){
        for(int y=0 ; y<4 ; y++){
            if(board[x][y] == symbol){
                int px = x, py = y;
                for(px = x-1 ; px >= 0 ; px--){
                    if(!in_bounds(px, y)) break;

                    if(board[px][y] != ' ') break;

                    moves.push_back(bgf::Move<char>(px, y, symbol, x, y));
                }

                px = x;py = y;
                for(px=x+1 ; px<4 ; px++){
                    if(!in_bounds(px, y)) break;

                    if(board[px][y] != ' ') break;

                    moves.push_back(bgf::Move<char>(px, y, symbol, x, y));
                }

                px = x; py =y;
                for(py=y-1 ; py>=0 ; py--){
                    if(!in_bounds(x, py)) break;

                    if(board[x][py] != ' ') break;

                    moves.push_back(bgf::Move<char>(x, py, symbol, x, y));
                }

                px=x; py=y;
                for(py=y+1 ; py<4 ; py++){
                    if(!in_bounds(x, py)) break;

                    if(board[x][py] != ' ') break;

                    moves.push_back(bgf::Move<char>(x, py, symbol, x, y));
                }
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
    int oldx, oldy;
    
    display_message("Enter the new position x and y respectively.\n");

    while(!(std::cin >> x >> y) || x>3 || x<0 || y>3 || y<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    display_message("Enter old x and y respectively\n");

    while(!(std::cin >> oldx >> oldy) || oldx>3 || oldx<0 || oldy>3 || oldy<0){
        display_message("Wrong input try again");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move(x, y, player.get_symbol(), oldx, oldy);
}