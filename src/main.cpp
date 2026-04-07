#include "GameManager.h"
#include <iostream>
#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/basic_file_sink.h"
using namespace std;

void setLogger()
{
    try 
    {
        auto logger = spdlog::basic_logger_mt("basic_logger", "logs/game.log");
        spdlog::set_pattern("%v");
        spdlog::set_default_logger(logger);
        spdlog::set_level(spdlog::level::info);
        spdlog::flush_on(spdlog::level::info);

    }
    catch (const spdlog::spdlog_ex &ex)
    {
        std::cout << "Log init failed: " << ex.what() << std::endl;
    }
}

int main(int argc, char* argv[]) {
    // checking number of passed strategies
    if (argc != 3) {
        cerr << "Not enough or too many arguments.\n";
        return 1;
    }
    // logges initialization
    setLogger();

    try {
        // Starting the game, RunGame is part of GameManager
        RunGame(argv[1], argv[2]);
        cout << "Game finished.\n";
    } catch (const exception& e) {
        cerr << "Error during game: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
