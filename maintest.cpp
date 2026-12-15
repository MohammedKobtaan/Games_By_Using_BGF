#include "Classes.h"
using namespace std;

void play_NXO(){
    auto boardptr = std::make_shared<NXOBoard>();
    auto ui       = std::make_shared<NXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<int>(boardptr, players, ui);
    engine.run();
}

void play_IXO(){
    auto boardptr = std::make_shared<IXOBoard>();
    auto ui       = std::make_shared<IXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_SUSXO(){
    auto boardptr = std::make_shared<SUSXOBoard>();
    auto ui       = std::make_shared<SUSXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_FourXO(){
    auto boardptr = std::make_shared<FourXOBoard>();
    auto ui       = std::make_shared<FourXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_5XO(){
    auto boardptr = std::make_shared<_5XOBoard>();
    auto ui       = std::make_shared<_5XOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_WordXO(){
    auto boardptr = std::make_shared<WordXOBoard>();
    auto ui       = std::make_shared<WordXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_NotXO(){
    auto boardptr = std::make_shared<NotXOBoard>();
    auto ui       = std::make_shared<NotXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_DiamondXO(){
    auto boardptr = std::make_shared<DXOBoard>();
    auto ui       = std::make_shared<DXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_4XO(){
    auto boardptr = std::make_shared<_4XOBoard>();
    auto ui       = std::make_shared<_4XOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_PyramidXO(){
    auto boardptr = std::make_shared<PyramidXOBoard>();
    auto ui       = std::make_shared<PyramidXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_ObstaclesXO(){
    auto boardptr = std::make_shared<ObstaclesXOBoard>();
    auto ui       = std::make_shared<ObstaclesXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_UltimateXO(){
    auto boardptr = std::make_shared<UltimateXOBoard>();
    auto ui       = std::make_shared<UltimateXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

void play_MemoryXO(){
    auto boardptr = std::make_shared<MemoryXOBoard>();
    auto ui       = std::make_shared<MemoryXOConsole>();
    auto players  = ui->setup_players();

    auto engine   = bgf::GameEngine<char>(boardptr, players, ui);
    engine.run();
}

int main()
{
    while(true){
        cout << "1.  for Numerical XO\n"
             << "2.  for Ininity XO\n"
             << "3.  for SUS XO\n"
             << "4.  for Four XO\n"
             << "5.  for 5*5 XO\n"
             << "6.  for Word XO\n"
             << "7.  for Not XO\n"
             << "8.  for diamond X\n"
             << "9.  for 4*4 XO\n"
             << "10. for Pyramid XO\n"
             << "11. for Obstacles XO\n"
             << "12. for ultimate XO\n"
             << "13. for Memory XO\n"
             << "14. for exit\n";

        int choice;
        while(!(cin >> choice) || choice > 14 || choice < 1){
            cout << "Invaild input\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        switch (choice)
        {
            case 1:
                play_NXO();
                break;

            case 2:
                play_IXO();
                break;

            case 3:
                play_SUSXO();
                break;

            case 4:
                play_FourXO();
                break;

            case 5:
                play_5XO();
                break;

            case 6:
                play_WordXO();
                break;

            case 7:
                play_NotXO();
                break;

            case 8:
                play_DiamondXO();
                break;

            case 9:
                play_4XO();
                break;

            case 10:
                play_PyramidXO();
                break;

            case 11:
                play_ObstaclesXO();
                break;

            case 12:
                play_UltimateXO();
                break;
            
            case 13:
                play_MemoryXO();
                break;

            case 14:
                return 0;

            default:
                break;
        }
    }
}