#include "Classes.h"


DXOBoard::DXOBoard() : bgf::Board<char>(7, 7, ' '){}


bool DXOBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if(!in_bounds(x, y) || !valid[x][y] || board[x][y] != ' '){
        return false;
    }

    board[x][y] = symbol;
    n_moves++;
    return true;
}


// bool DXOBoard::is_win(const bgf::Player<char>& player) const {
//     char symbol = player.get_symbol();

//     bool diagonal=0, horizontal=0, vertical=0;
//     int _3=0, _4=0;
//     int x=0;
//     for(int y=3 ; y>=0 ; y--){
//         if(board[x][y] == symbol && board[x+1][y+1] == symbol && board[x+2][y+2] == symbol && board[x+3][y+3] == symbol){
//             _4++;
//             diagonal = true;
//         }

//         x++;
//         if(valid[x][y]){
//             if(board[x][y] == symbol && board[x+1][y+1] == symbol && board[x+2][y+2] == symbol){
//                 _3++;
//                 diagonal = true;
//             }
//         }
//     }

//     x=0;
//     for(int y=3 ; y<7 ; y++){
//         if(board[x][y]==symbol && board[x+1][y-1]==symbol && board[x+2][y-2]==symbol && board[x+3][y-3]==symbol){
//             if(_4 > 0){
//                 _3++;
//                 diagonal = true;
//             }
//             else {
//                 _4++;
//                 diagonal = true;
//             }
//         }

//         x++;
//         if(valid[x][y]){
//             if(board[x][y]==symbol && board[x+1][y-1]==symbol && board[x+2][y-2]==symbol){
//                 _3++;
//                 diagonal = true;
//             }
//         }
//     }

//     for(int x=0 ; x<4 ; x++){
//         for(int y=2 ; y<5 ; y++){
//             if(valid[x][y] && valid[x+3][y+3]){
//                 if(board[x][y]==symbol && board[x+1][y]==symbol && board[x+2][y]==symbol){
//                     if(board[x+3][y] == symbol){
//                         if(_4 > 0) {
//                             _3++;
//                             vertical=true;
//                             continue;
//                         }
//                         _4++;
//                         vertical=true;
//                     }

//                     _3++;
//                     vertical=true;
//                 }
//             }
//         }
//     }

//     if(board[2][1]==symbol && board[3][1]==symbol && board[4][1]==symbol) {_3++; vertical=true;}
//     if(board[3][2]==symbol && board[4][2]==symbol && board[5][2]==symbol) {_3++; vertical=true;}
//     if(board[4][3]==symbol && board[5][3]==symbol && board[6][3]==symbol) {_3++; vertical=true;}
//     if(board[3][4]==symbol && board[4][4]==symbol && board[5][4]==symbol) {_3++; vertical=true;}
//     if(board[2][5]==symbol && board[3][5]==symbol && board[4][5]==symbol) {_3++; vertical=true;}


//     for(int x=2 ; x<5 ; x++){
//         for(int y=0 ; y<4 ; y++){
//             if(valid[x][y] && valid[x+3][y+3]){
//                 if(board[x][y]==symbol && board[x][y+1]==symbol && board[x][y+2]==symbol){
//                     if(board[x][y+3] == symbol){
//                         if(_4>0){
//                             _3++;
//                             horizontal = true;
//                             continue;
//                         }
//                         _4++;
//                         horizontal = true;
//                     }

//                     _3++;
//                     horizontal=true;
//                 }
//             }
//         }
//     }

//     if(board[1][2]==symbol && board[1][3]==symbol && board[1][4]==symbol) {_3++; horizontal=true;}
//     if(board[2][3]==symbol && board[2][4]==symbol && board[2][5]==symbol) {_3++; horizontal=true;}
//     if(board[3][4]==symbol && board[3][5]==symbol && board[3][6]==symbol) {_3++; horizontal=true;}
//     if(board[4][3]==symbol && board[4][4]==symbol && board[4][5]==symbol) {_3++; horizontal=true;}
//     if(board[5][2]==symbol && board[5][3]==symbol && board[5][4]==symbol) {_3++; horizontal=true;}

//     if(horizontal + vertical + diagonal >= 2){
//         if(_3 > 0 && _4 > 0){
//             return true;
//         }
//     }

//     return false;
// }

bool DXOBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    bool has3[4] = {false}; bool _4 = false;
    bool has4[4] = {false};

    for (int d = 0; d < 4; d++) {
        int dx = dirs[d][0];
        int dy = dirs[d][1];

        for (int x = 0; x < 7; x++) {
            for (int y = 0; y < 7; y++) {
                if (board[x][y] != s) continue;

                
                int px = x - dx, py = y - dy;
                if (in_bounds(px, py) && board[px][py] == s) continue;

                
                int len = 0;
                int cx = x, cy = y;
                while (in_bounds(cx, cy) && board[cx][cy] == s) {
                    len++;
                    if((len == 3 && _4) || len == 4){
                        break;
                    }
                    cx+=dx; cy+=dy;
                }

                if(len == 4){
                    has4[d] = true;
                    _4 = true;
                } else if (len == 3){
                    has3[d] = true;
                }
            }
        }
    }

    
    for (int a = 0; a < 4; a++)
        for (int b = 0; b < 4; b++)
            if (a != b && has3[a] && has4[b])
                return true;

    return false;
}


bool DXOBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves==25 && !is_win(player);
}


std::vector<bgf::Move<char>> DXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for(int x=0 ; x<7 ; x++){
        for(int y=0 ; y<7 ; y++){
            if(valid[x][y] && board[x][y] == ' '){
                moves.push_back(bgf::Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}


DXOConsole::DXOConsole() : bgf::ConsoleUI<char>(3){}


std::array<std::shared_ptr<bgf::Player<char>>, 2> DXOConsole::setup_players() {
    auto create = [this](std::string label, char symbol) -> std::shared_ptr<bgf::Player<char>>{
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if(type == bgf::PlayerType::RANDOM){
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }

        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create("Player X", 'X'),
        create("Player O", 'O')
    };
}


std::optional<bgf::Move<char>> DXOConsole::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    display_message("Enter x and y respectively\n");

    while(!(std::cin >> x >> y)){
        display_message("WRONG!\n");
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}


void DXOConsole::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
    auto p = std::make_shared<DXOBoard>();
    std::cout << ' ';
    for(int i=0 ; i<7 ; i++){
        std::cout<<"   " << i;
    }
    std::cout<<'\n';

    for(int x=0 ; x<7 ; x++){
        std::cout << x;
        for(int y=0 ; y<7 ; y++){

            if(p->is_valid(x, y)){
                std::cout << " | " << matrix[x][y];
                continue;
            }

            std::cout << "    ";
        }
        std::cout << '\n';
    }
}