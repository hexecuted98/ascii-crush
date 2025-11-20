#include "Game.hpp"
#include <cstdlib>

int main()
{
    try
    {
        Game game;
        game.run();
    } catch (const std::exception& e)
    {
        GameEngine::restoreConsole();
        std::cerr << "e: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    
    return EXIT_SUCCESS;
}