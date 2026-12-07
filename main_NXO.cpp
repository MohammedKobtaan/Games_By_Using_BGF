#include "Numerical_XO.h"


void play_xo() {
    auto ui = std::make_shared<NXOConsole>();
    auto boardptr = std::make_shared<NXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(boardptr, players, ui);
    game.run();
}


int main()
{
    play_xo();
}