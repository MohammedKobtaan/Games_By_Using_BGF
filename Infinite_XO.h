#pragma once
#include "BoardGame_Framework.h"
#include <queue>

class IXOBoard : public bgf::Board<char>{
    private:
        std::queue<bgf::Move<char>> current;

    public:
        IXOBoard();

        bgf::Move<char> get_move();
        int get_curr_size();
        virtual bool update_board(const bgf::Move<char>& move) override ;
        virtual bool is_win(const bgf::Player<char>& player) const override ;
        virtual bool is_draw(const bgf::Player<char>& player) const override ;
        virtual bool undo_move(const bgf::Move<char>& move) override ;
        virtual std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};


class IXOConsole : public bgf::ConsoleUI<char>{
    public:
        IXOConsole();

        virtual std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
        virtual std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};