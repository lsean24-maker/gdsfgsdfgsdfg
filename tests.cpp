#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#define private public
#include "code.h"
#include "Player.h"
#include "Team.h"
#include "Game.h"
#undef private
#include <iostream>
#include <sstream>
#include <fstream>
#include <filesystem>



/*
TEST_CASE("Test01: class definitions/constructors", "[15 points]") {
    {
    INFO("Check if Player is a class/struct type");
        STATIC_REQUIRE(std::is_class<Player>::value);
    }
    {
    INFO("Check if Player has correct element names and default initialization");
        Player player;
        PlayerStats stats;
        CHECK(player.m_name == "missing");
        CHECK(player.m_position == PlayerPosition::NUM_POSITIONS);
        CHECK(player.m_team_name == "missing");
        CHECK(player.m_jersey_number == -1);
        CHECK(player.m_rating == 0);
        CHECK(player.m_game_stats.num_pass_attempts == 0);
    }
    {
    INFO("Check the number of elements in Player");
        class TestPlayer {
            std::string name = "missing";
            PlayerPosition position = PlayerPosition::NUM_POSITIONS;
            std::string team_name = "missing";
            int jersey_number = -1;                      
            int rating = 0;
            PlayerStats game_stats {};
        } test_player;
        Player player;
        CHECK(sizeof(test_player) == sizeof(player));
    }
    {
        INFO("Check non-default constructor of the Player class");
        Player player("John Doe", PlayerPosition::QB, "Chiefs", 1, 10);
        CHECK(player.m_name == "John Doe");
        CHECK(player.m_position == PlayerPosition::QB);
        CHECK(player.m_team_name == "Chiefs");
        CHECK(player.m_jersey_number == 1);
        CHECK(player.m_rating == 10);
        CHECK(player.m_game_stats.num_pass_attempts == 0);
    }
    // =====================
    {
    INFO("Check if Team is a class/struct type");
        STATIC_REQUIRE(std::is_class<Team>::value);
    }
    {
    INFO("Check if Team has correct element names and default initialization");
        Team team;
        CHECK(team.m_name == "missing");
        CHECK(team.m_roster.empty());
    }
    {
    INFO("Check the number of elements in Team");
        class TestTeam {
            std::string name = "missing";
            std::vector<Player> roster;
        } test_team;
        Team team;
        CHECK(sizeof(test_team) == sizeof(team));
    }
    {
        INFO("Check non-default constructor of the Team class");
        Team team("Chiefs");
        CHECK(team.m_name == "Chiefs");
        CHECK_FALSE(team.m_roster.empty());
    }
    // ======================
    {
    INFO("Check if Game is a class/struct type");
        STATIC_REQUIRE(std::is_class<Game>::value);
    }
    {
    INFO("Check if Game has correct element names and default initialization");
        Game game;
        CHECK(game.m_home_team == nullptr);
        CHECK(game.m_away_team == nullptr);
        CHECK(game.m_scoreboard == nullptr);
    }
    {
    INFO("Check the number of elements in Game");
        class TestGame {
            Team* home_team;
            Team* away_team;
            Scoreboard* scoreboard;
        } test_game;
        Game game;
        CHECK(sizeof(test_game) == sizeof(game));
    }
    {
        INFO("Check non-default constructor of the Game class");
        Team chiefs("Chiefs");
        Team bills("Bills");
        Scoreboard scoreboard;
        Game game(&chiefs, &bills, &scoreboard);
        CHECK(game.m_home_team == &chiefs);
        CHECK(game.m_away_team == &bills);
        CHECK(game.m_scoreboard == &scoreboard);
    }
}

TEST_CASE("Test02-1: Player::execPassingPlay() function", "[10 points]") 
{   
    {
    INFO("execPassingPlay() function - successful passing play, no touchdown");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        Scoreboard scoreboard;
        scoreboard.yards_to_go = 10;
        scoreboard.current_down = 1;
        scoreboard.possession = "home";
        Player* qb = &(chiefs.m_roster[0]);
        Player* receiver = &(chiefs.m_roster[1]);
        int seed = 0;

        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream filled with newlines
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        bool isSuccess = qb->execPassingPlay(receiver, &scoreboard, seed);
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(qb->m_game_stats.num_pass_attempts == 1);
        CHECK(receiver->m_game_stats.num_pass_attempts == 1);
        CHECK(isSuccess);
        CHECK(qb->m_game_stats.num_pass_completions == 1);
        CHECK(receiver->m_game_stats.num_pass_completions == 1);
        CHECK(scoreboard.yards_to_go == 4);
        CHECK(scoreboard.home_score == 0);
        CHECK(qb->m_game_stats.yards_passing == 6);
        CHECK(receiver->m_game_stats.yards_passing == 6);
    }  
    {
    INFO("execPassingPlay() function - unsuccessful passing play");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        Scoreboard scoreboard;
        scoreboard.yards_to_go = 10;
        scoreboard.current_down = 1;
        scoreboard.possession = "home";
        Player* qb = &(chiefs.m_roster[0]);
        Player* receiver = &(chiefs.m_roster[1]);
        int seed = 1;
        
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream filled with newlines
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        bool isSuccess = qb->execPassingPlay(receiver, &scoreboard, seed);
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);
        
        CHECK(qb->m_game_stats.num_pass_attempts == 1);
        CHECK(receiver->m_game_stats.num_pass_attempts == 1);
        CHECK(!isSuccess);
        CHECK(qb->m_game_stats.num_pass_completions == 0);
        CHECK(receiver->m_game_stats.num_pass_completions == 0);
        CHECK(scoreboard.yards_to_go == 10);
        CHECK(scoreboard.home_score == 0);
        CHECK(qb->m_game_stats.yards_passing == 0);
        CHECK(receiver->m_game_stats.yards_passing == 0);
    }  
    {
    INFO("execPassingPlay() function - successful passing play, with touchdown");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        Scoreboard scoreboard;
        scoreboard.yards_to_go = 10;
        scoreboard.current_down = 1;
        scoreboard.possession = "home";
        Player* qb = &(chiefs.m_roster[0]);
        Player* receiver = &(chiefs.m_roster[1]);
        int seed = 24;
        
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream filled with newlines
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        bool isSuccess = qb->execPassingPlay(receiver, &scoreboard, seed);
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);
        
        CHECK(qb->m_game_stats.num_pass_attempts == 1);
        CHECK(receiver->m_game_stats.num_pass_attempts == 1);
        CHECK(isSuccess);
        CHECK(qb->m_game_stats.num_pass_completions == 1);
        CHECK(receiver->m_game_stats.num_pass_completions == 1);
        CHECK(scoreboard.yards_to_go == 0);
        CHECK(scoreboard.home_score == 6);
        CHECK(qb->m_game_stats.yards_passing == 10);
        CHECK(qb->m_game_stats.num_touchdowns == 1);
        CHECK(receiver->m_game_stats.num_touchdowns == 1);
        CHECK(receiver->m_game_stats.yards_passing == 10);
    }
}

TEST_CASE("Test02-2: Player::execRushingPlay() function", "[10 points]") 
{   
    {
    INFO("execRushingPlay() function - successful rushing play, no touchdown");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        Scoreboard scoreboard;
        scoreboard.yards_to_go = 5;
        scoreboard.current_down = 1;
        scoreboard.possession = "home";
        Player* qb = &(chiefs.m_roster[0]);
        Player* back = &(chiefs.m_roster[2]);
        int seed = 0;
        
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream filled with newlines
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        bool isSuccess = qb->execRushingPlay(back, &scoreboard, seed);
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);
        
        CHECK(qb->m_game_stats.num_rush_attempts == 0);
        CHECK(back->m_game_stats.num_rush_attempts == 1);
        CHECK(isSuccess);
        CHECK(scoreboard.yards_to_go == 2);
        CHECK(scoreboard.home_score == 0);
        CHECK(qb->m_game_stats.yards_rushing == 0);
        CHECK(back->m_game_stats.yards_rushing == 3);
    }  
    {
    INFO("execRushingPlay() function - successful rushing play, no touchdown, QB rushing");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        Scoreboard scoreboard;
        scoreboard.yards_to_go = 5;
        scoreboard.current_down = 1;
        scoreboard.possession = "home";
        Player* qb =  &(chiefs.m_roster[0]);
        Player* back = &(chiefs.m_roster[0]);
        int seed = 0;
        
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream filled with newlines
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        bool isSuccess = qb->execRushingPlay(back, &scoreboard, seed);
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(qb->m_game_stats.num_rush_attempts == 1);
        CHECK(back->m_game_stats.num_rush_attempts == 1);
        CHECK(isSuccess);
        CHECK(scoreboard.yards_to_go == 2);
        CHECK(scoreboard.home_score == 0);
        CHECK(qb->m_game_stats.yards_rushing == 3);
        CHECK(back->m_game_stats.yards_rushing == 3);
    }  
    {
    INFO("execRushingPlay() function - unsuccessful rushing play");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        Scoreboard scoreboard;
        scoreboard.yards_to_go = 5;
        scoreboard.current_down = 1;
        scoreboard.possession = "home";
        Player* qb = &(chiefs.m_roster[0]);
        Player* back = &(chiefs.m_roster[2]);
        int seed = 1;
        
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream filled with newlines
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        bool isSuccess = qb->execRushingPlay(back, &scoreboard, seed);
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(qb->m_game_stats.num_rush_attempts == 0);
        CHECK(back->m_game_stats.num_rush_attempts == 1);
        CHECK(!isSuccess);
        CHECK(scoreboard.yards_to_go == 5);
        CHECK(scoreboard.home_score == 0);
        CHECK(qb->m_game_stats.yards_rushing == 0);
        CHECK(back->m_game_stats.yards_rushing == 0);
    }
    {
    INFO("execRushingPlay() function - unsuccessful rushing play, QB rushing");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };     Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        Scoreboard scoreboard;
        scoreboard.yards_to_go = 5;
        scoreboard.current_down = 1;
        scoreboard.possession = "home";
        Player* qb = &(chiefs.m_roster[0]);
        Player* back = &(chiefs.m_roster[0]);
        int seed = 1;
        // Redirect cin to a std::stringstream filled with newlines
        
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream filled with newlines
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        bool isSuccess = qb->execRushingPlay(back, &scoreboard, seed);
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(qb->m_game_stats.num_rush_attempts == 1);
        CHECK(back->m_game_stats.num_rush_attempts == 1);
        CHECK(!isSuccess);
        CHECK(scoreboard.yards_to_go == 5);
        CHECK(scoreboard.home_score == 0);
        CHECK(qb->m_game_stats.yards_rushing == 0);
        CHECK(back->m_game_stats.yards_rushing == 0);
    }  
    {
    INFO("execRushingPlay() function - successful rushing play, with touchdown");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        Scoreboard scoreboard;
        scoreboard.yards_to_go = 5;
        scoreboard.current_down = 1;
        scoreboard.possession = "home";
        Player* qb = &(chiefs.m_roster[0]);
        Player* back = &(chiefs.m_roster[2]);
        int seed = 24;
        
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream filled with newlines
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        bool isSuccess = qb->execRushingPlay(back, &scoreboard, seed);
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(qb->m_game_stats.num_rush_attempts == 0);
        CHECK(back->m_game_stats.num_rush_attempts == 1);
        CHECK(isSuccess);
        CHECK(scoreboard.yards_to_go == 0);
        CHECK(scoreboard.home_score == 6);
        CHECK(qb->m_game_stats.num_touchdowns == 1);
        CHECK(back->m_game_stats.num_touchdowns == 1);
        CHECK(qb->m_game_stats.yards_rushing == 0);
        CHECK(back->m_game_stats.yards_rushing == 5);
    }  
    {
    INFO("execRushingPlay() function - successful rushing play, with touchdown, QB rushing");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        Scoreboard scoreboard;
        scoreboard.yards_to_go = 5;
        scoreboard.current_down = 1;
        scoreboard.possession = "home";
        Player* qb =  &(chiefs.m_roster[0]);
        Player* back = &(chiefs.m_roster[0]);
        int seed = 24;
        
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream filled with newlines
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        bool isSuccess = qb->execRushingPlay(back, &scoreboard, seed);
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(qb->m_game_stats.num_rush_attempts == 1);
        CHECK(back->m_game_stats.num_rush_attempts == 1);
        CHECK(isSuccess);
        CHECK(scoreboard.yards_to_go == 0);
        CHECK(scoreboard.home_score == 6);
        CHECK(qb->m_game_stats.num_touchdowns == 1);
        CHECK(back->m_game_stats.num_touchdowns == 1);
        CHECK(qb->m_game_stats.yards_rushing == 5);
        CHECK(back->m_game_stats.yards_rushing == 5);
    }
}

TEST_CASE("Test03-1: Team::calcPlayProb() member function", "[5 points]") 
{
    {
    INFO("calcPlayProb() function for the Chiefs");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        CHECK_THAT(chiefs.calcPlayProb(), Catch::Matchers::WithinAbs(0.49, 0.01));
    }
    {
    INFO("calcPlayProb() function for a test team");
        std::vector<Player> players = {
            {"Player 1", PlayerPosition::QB, "Test team", 1, 90},
            {"Player 2", PlayerPosition::WR, "Test team", 2, 50},
            {"Player 3", PlayerPosition::RB, "Test team", 3, 90},
            {"Player 4", PlayerPosition::RB, "Test team", 4, 90},
            {"Player 5", PlayerPosition::TE, "Test team", 5, 50},
            {"Player 6", PlayerPosition::WR, "Test team", 6, 50}
        };
        Team test_team;
        test_team.m_name = "Test team";
        test_team.m_roster = players;
        CHECK_THAT(test_team.calcPlayProb(), Catch::Matchers::WithinAbs(0.38, 0.01)); 
    }
}

TEST_CASE("Test03-2: Team::getQB() member function", "[5 points]") 
{
    {
    INFO("getQB() function with a single QB in the team");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;

        Player* QB = chiefs.getQB();
        CHECK(QB->m_name == "Mahomes");
        CHECK(QB->m_position == PlayerPosition::QB);
        CHECK(QB->m_jersey_number == 15);
    }
}

TEST_CASE("Test03-3: Team::getPlayer() member function", "[5 points]") 
{   
    {
    INFO("getPlayer() function - passing play");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
        int wr_count = 0;
        int te_count = 0;
        int sample_size = 1000;
        for (int i = 0; i < sample_size; ++i) {
            Player* receiver = chiefs.getPlayer(Play::PASSING, rand());
            if (receiver->m_position == PlayerPosition::WR) ++wr_count;
            if (receiver->m_position == PlayerPosition::TE) ++te_count;
        }
        
        CHECK(wr_count+te_count == sample_size);
        CHECK_THAT(wr_count/double(sample_size), Catch::Matchers::WithinAbs(0.66, 0.1));
        CHECK_THAT(te_count/double(sample_size), Catch::Matchers::WithinAbs(0.33, 0.1));
    }  
    {
    INFO("getPlayer() function - rushing play");
        std::vector<Player> players = {
            {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
            {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
            {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
            {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
            {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
        };
        Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players; 
        int qb_count = 0;
        int rb_count = 0;
        int te_count = 0;
        int sample_size = 1000;
        for (int i = 0; i < sample_size; ++i) {
            Player* receiver = chiefs.getPlayer(Play::RUSHING, rand());
            if (receiver->m_position == PlayerPosition::QB) ++qb_count;
            if (receiver->m_position == PlayerPosition::RB) ++rb_count;
            if (receiver->m_position == PlayerPosition::TE) ++te_count;
        }
        
        CHECK(qb_count+rb_count+te_count == sample_size);
        CHECK_THAT(qb_count/double(sample_size), Catch::Matchers::WithinAbs(0.25, 0.1));
        CHECK_THAT(rb_count/double(sample_size), Catch::Matchers::WithinAbs(0.5, 0.1));
        CHECK_THAT(te_count/double(sample_size), Catch::Matchers::WithinAbs(0.25, 0.1));
    }
}

int count(std::string str, std::string target) {
    std::stringstream out(str);
    int count = 0;
    std::string word;
    while (out >> word) {
    if (word == target) {
        ++count;
    }
    }
    return count;    
}
TEST_CASE("Test03-4: Team::simulatePossession() function", "[5 points]") 
{   
    std::vector<Player> players = {
        {"Mahomes",         PlayerPosition::QB, "Chiefs", 15, 99},
        {"Kelce",           PlayerPosition::TE, "Chiefs", 87, 99},
        {"Pacheco",         PlayerPosition::RB, "Chiefs", 10, 87},
        {"Brown",           PlayerPosition::WR, "Chiefs",  5, 81},
        {"Rice",            PlayerPosition::WR, "Chiefs",  4, 81},
        {"Edwards-Helaire", PlayerPosition::RB, "Chiefs", 25, 75}
    };
    
    
    {
    Team chiefs;
        chiefs.m_name = "Chiefs";
        chiefs.m_roster = players;
    Scoreboard scoreboard;
    scoreboard.possession = "home";
    INFO("Four plays muct be called without a touchdown. Check console output for some expressions");
    // Redirect cout to our std::stringstream buffer
    std::streambuf* coutBuf = std::cout.rdbuf();
    std::stringstream out;
    std::cout.rdbuf(out.rdbuf());
    // Redirect cin to a std::stringstream filled with newlines
    std::streambuf* cinBuf = std::cin.rdbuf();
    std::stringstream input;
    input << std::string(100, '\n');
    std::cin.rdbuf(input.rdbuf());
    
    chiefs.simulatePossession(&scoreboard);
    std::string str = out.str();
    // Restore the original buffer so further cout calls are normal
    std::cout.rdbuf(coutBuf);

    
        int r_count = count(str, "Rushing");
        int p_count = count(str, "Passing");
        int t_count = count(str, "Touchdown");
        CHECK( (((r_count + p_count) == 8 && t_count == 0) || ((r_count + p_count) <= 8 && t_count == 1)) );
        CHECK(count(str, "Chiefs") == 1 );
        CHECK(count(str, "First") == 1 );
        CHECK(count(str, "Possession") == 1 );
    }
}

TEST_CASE("Test03-5: Team::loadTeam() function", "[5 points]")
{
    {
    INFO("Check if the roster of Chiefs loads correctly.");
        std::ifstream fin("Chiefs.csv");
        Team team;
        team.m_name = "Chiefs";
        REQUIRE_NOTHROW(team.loadTeam(fin));
        CHECK(team.m_name == "Chiefs");
        CHECK(team.m_roster.size() == 6);

        CHECK(team.m_roster[0].m_name == "Patrick Mahomes");
        CHECK(team.m_roster[0].m_position == PlayerPosition::QB);
        CHECK(team.m_roster[0].m_team_name == "Chiefs");
        CHECK(team.m_roster[0].m_jersey_number == 15);
        CHECK(team.m_roster[0].m_rating == 99);
        CHECK(team.m_roster[0].m_game_stats.num_pass_attempts == 0);
        CHECK(team.m_roster[0].m_game_stats.num_pass_completions == 0);
        CHECK(team.m_roster[0].m_game_stats.num_rush_attempts == 0);
        CHECK(team.m_roster[0].m_game_stats.num_touchdowns == 0);
        CHECK(team.m_roster[0].m_game_stats.yards_passing == 0);
        CHECK(team.m_roster[0].m_game_stats.yards_rushing == 0);

        CHECK(team.m_roster[1].m_name == "Travis Kelce");
        CHECK(team.m_roster[1].m_position == PlayerPosition::TE);
        CHECK(team.m_roster[1].m_team_name == "Chiefs");
        CHECK(team.m_roster[1].m_jersey_number == 87);
        CHECK(team.m_roster[1].m_rating == 99);
        CHECK(team.m_roster[1].m_game_stats.num_pass_attempts == 0);
        CHECK(team.m_roster[1].m_game_stats.num_pass_completions == 0);
        CHECK(team.m_roster[1].m_game_stats.num_rush_attempts == 0);
        CHECK(team.m_roster[1].m_game_stats.num_touchdowns == 0);
        CHECK(team.m_roster[1].m_game_stats.yards_passing == 0);
        CHECK(team.m_roster[1].m_game_stats.yards_rushing == 0);

        CHECK(team.m_roster[2].m_name == "Isiah Pacheco");
        CHECK(team.m_roster[2].m_position == PlayerPosition::RB);
        CHECK(team.m_roster[2].m_team_name == "Chiefs");
        CHECK(team.m_roster[2].m_jersey_number == 10);
        CHECK(team.m_roster[2].m_rating == 87);
        CHECK(team.m_roster[2].m_game_stats.num_pass_attempts == 0);
        CHECK(team.m_roster[2].m_game_stats.num_pass_completions == 0);
        CHECK(team.m_roster[2].m_game_stats.num_rush_attempts == 0);
        CHECK(team.m_roster[2].m_game_stats.num_touchdowns == 0);
        CHECK(team.m_roster[2].m_game_stats.yards_passing == 0);
        CHECK(team.m_roster[2].m_game_stats.yards_rushing == 0);

        CHECK(team.m_roster[3].m_name == "Rashee Rice");
        CHECK(team.m_roster[3].m_position == PlayerPosition::WR);
        CHECK(team.m_roster[3].m_team_name == "Chiefs");
        CHECK(team.m_roster[3].m_jersey_number == 4);
        CHECK(team.m_roster[3].m_rating == 83);
        CHECK(team.m_roster[3].m_game_stats.num_pass_attempts == 0);
        CHECK(team.m_roster[3].m_game_stats.num_pass_completions == 0);
        CHECK(team.m_roster[3].m_game_stats.num_rush_attempts == 0);
        CHECK(team.m_roster[3].m_game_stats.num_touchdowns == 0);
        CHECK(team.m_roster[3].m_game_stats.yards_passing == 0);
        CHECK(team.m_roster[3].m_game_stats.yards_rushing == 0);

        CHECK(team.m_roster[4].m_name == "Marquise Brown");
        CHECK(team.m_roster[4].m_position == PlayerPosition::WR);
        CHECK(team.m_roster[4].m_team_name == "Chiefs");
        CHECK(team.m_roster[4].m_jersey_number == 5);
        CHECK(team.m_roster[4].m_rating == 80);
        CHECK(team.m_roster[4].m_game_stats.num_pass_attempts == 0);
        CHECK(team.m_roster[4].m_game_stats.num_pass_completions == 0);
        CHECK(team.m_roster[4].m_game_stats.num_rush_attempts == 0);
        CHECK(team.m_roster[4].m_game_stats.num_touchdowns == 0);
        CHECK(team.m_roster[4].m_game_stats.yards_passing == 0);
        CHECK(team.m_roster[4].m_game_stats.yards_rushing == 0);

        CHECK(team.m_roster[5].m_name == "Kareem Hunt");
        CHECK(team.m_roster[5].m_position == PlayerPosition::RB);
        CHECK(team.m_roster[5].m_team_name == "Chiefs");
        CHECK(team.m_roster[5].m_jersey_number == 29);
        CHECK(team.m_roster[5].m_rating == 78);
        CHECK(team.m_roster[5].m_game_stats.num_pass_attempts == 0);
        CHECK(team.m_roster[5].m_game_stats.num_pass_completions == 0);
        CHECK(team.m_roster[5].m_game_stats.num_rush_attempts == 0);
        CHECK(team.m_roster[5].m_game_stats.num_touchdowns == 0);
        CHECK(team.m_roster[5].m_game_stats.yards_passing == 0);
        CHECK(team.m_roster[5].m_game_stats.yards_rushing == 0);


    }
}

TEST_CASE("Test03-6: Team::chooseOpponent() function", "[5 points]") 
{   
    {
    INFO("chooseOpponent() function - average");
        std::vector<std::string> team_names = {"Ravens", "Bills", "Chiefs", "Texans", "49ers", "Cowboys", "Lions", "Buccaneers"};
        Team team;
        team.m_name = "Chiefs";

        int count_ravens = 0;
        int count_bills = 0;
        int count_chiefs = 0;
        int count_texans = 0;
        int count_49ers = 0;
        int count_cowboys = 0;
        int count_lions = 0;
        int count_buccaneers = 0;
        int sample_size = 10'000;
        for (int i = 0; i < sample_size; ++i) {
            std::string opponent = team.chooseOpponent(team_names, rand());
            if(opponent == "Ravens") ++count_ravens;
            if(opponent == "Bills") ++count_bills;
            if(opponent == "Chiefs") ++count_chiefs;
            if(opponent == "Texans") ++count_texans;
            if(opponent == "49ers") ++count_49ers;
            if(opponent == "Cowboys") ++count_cowboys;
            if(opponent == "Lions") ++count_lions;
            if(opponent == "Buccaneers") ++count_buccaneers;
        }
        CHECK(count_chiefs == 0);
        CHECK(count_ravens+count_bills+count_49ers+count_buccaneers+count_cowboys+count_lions+count_texans == sample_size);
        CHECK_THAT(count_ravens/double(sample_size), Catch::Matchers::WithinAbs(1.0/7.0, 0.05));
        CHECK_THAT(count_bills/double(sample_size), Catch::Matchers::WithinAbs(1.0/7.0, 0.05));
        CHECK_THAT(count_49ers/double(sample_size), Catch::Matchers::WithinAbs(1.0/7.0, 0.05));
        CHECK_THAT(count_buccaneers/double(sample_size), Catch::Matchers::WithinAbs(1.0/7.0, 0.05));
        CHECK_THAT(count_cowboys/double(sample_size), Catch::Matchers::WithinAbs(1.0/7.0, 0.05));
        CHECK_THAT(count_lions/double(sample_size), Catch::Matchers::WithinAbs(1.0/7.0, 0.05));
        CHECK_THAT(count_texans/double(sample_size), Catch::Matchers::WithinAbs(1.0/7.0, 0.05));
    }  
    {
    INFO("chooseOpponent() function - different number of teams");
        std::vector<std::string> team_names = {"Ravens", "Bills", "Chiefs", "Texans", "49ers"};
        Team team;
        team.m_name = "Chiefs";

        int count_ravens = 0;
        int count_bills = 0;
        int count_chiefs = 0;
        int count_texans = 0;
        int count_49ers = 0;
        int count_cowboys = 0;
        int count_lions = 0;
        int count_buccaneers = 0;
        int sample_size = 10'000;
        for (int i = 0; i < sample_size; ++i) {
            std::string opponent = team.chooseOpponent(team_names, rand());
            if(opponent == "Ravens") ++count_ravens;
            if(opponent == "Bills") ++count_bills;
            if(opponent == "Chiefs") ++count_chiefs;
            if(opponent == "Texans") ++count_texans;
            if(opponent == "49ers") ++count_49ers;
        }
        CHECK(count_chiefs == 0);
        CHECK(count_ravens+count_bills+count_49ers+count_buccaneers+count_cowboys+count_lions+count_texans == sample_size);
        CHECK_THAT(count_ravens/double(sample_size), Catch::Matchers::WithinAbs(1.0/4.0, 0.05));
        CHECK_THAT(count_bills/double(sample_size), Catch::Matchers::WithinAbs(1.0/4.0, 0.05));
        CHECK_THAT(count_49ers/double(sample_size), Catch::Matchers::WithinAbs(1.0/4.0, 0.05));
        CHECK_THAT(count_texans/double(sample_size), Catch::Matchers::WithinAbs(1.0/4.0, 0.05));
    }
}

TEST_CASE("Test03-7: Team::displayPlayers() function", "[5 points]") {

    {
    INFO("displayPlayers() function - Ravens");
        std::string team_name = "Ravens";
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        Team team(team_name);
        team.displayPlayers();
        std::string display = out.str();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(count(display, "Name") == 1);
        CHECK(count(display, "Jackson") == 1);
        CHECK(count(display, "Henry") == 1);
        CHECK(count(display, "Andrews") == 1);
        CHECK(count(display, "Flowers") == 1);
        CHECK(count(display, "Ricard") == 1);
        CHECK(count(display, "Agholor") == 1);
        CHECK(count(display, "Position") == 1);
        CHECK(count(display, "QB") == 1);
        CHECK(count(display, "RB") == 2);
        CHECK(count(display, "TE") == 1);
        CHECK(count(display, "WR") == 2);
        CHECK(count(display, "Number") == 1);
        CHECK(count(display, "Rating") == 1);
    }
    {
    INFO("displayPlayers() function - 49ers");
        std::string team_name = "49ers";
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        
        Team team(team_name);
        team.displayPlayers();
        std::string display = out.str();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(count(display, "Name") == 1);
        CHECK(count(display, "McCaffrey") == 1);
        CHECK(count(display, "Kittle") == 1);
        CHECK(count(display, "Aiyuk") == 1);
        CHECK(count(display, "Purdy") == 1);
        CHECK(count(display, "Juszczyk") == 1);
        CHECK(count(display, "Samuel") == 1);
        CHECK(count(display, "Position") == 1);
        CHECK(count(display, "QB") == 1);
        CHECK(count(display, "RB") == 2);
        CHECK(count(display, "TE") == 1);
        CHECK(count(display, "WR") == 2);
        CHECK(count(display, "Number") == 1);
        CHECK(count(display, "Rating") == 1);
    }
}

std::string positionToStringHelper(PlayerPosition position) {
    if (position == PlayerPosition::QB) return "QB";
    if (position == PlayerPosition::RB) return "RB";
    if (position == PlayerPosition::WR) return "WR";
    if (position == PlayerPosition::TE) return "TE";
    return "UNKNOWN";
}
TEST_CASE("Test03-8: Team::addPlayer() function", "[5 points]") {
    
    // Redirect cout to our std::stringstream buffer
    std::streambuf* coutBuf = std::cout.rdbuf();
    std::stringstream out;
    std::cout.rdbuf(out.rdbuf());


    std::string team_name = "test_team";
    std::vector<Player> players = {
        {"Player 1", PlayerPosition::QB, team_name, 1, 90},
        {"Player 2", PlayerPosition::WR, team_name, 2, 50},
        {"Player 3", PlayerPosition::RB, team_name, 3, 90},
        {"Player 4", PlayerPosition::RB, team_name, 4, 90},
        {"Player 5", PlayerPosition::TE, team_name, 5, 50},
        {"Player 6", PlayerPosition::WR, team_name, 6, 50}
    };
    Team team;
    team.m_name = team_name;
    team.m_roster = players; 
    team.m_roster[0].m_game_stats = {3,2,1,1,10,5};
    team.m_roster[1].m_game_stats = {1,1,1,1,4,5};
    team.m_roster[2].m_game_stats = {1,0,0,0,0,0};
    team.m_roster[3].m_game_stats = {1,1,0,0,6,0};

    std::ofstream fout (team_name + ".csv");
    for (int i = 0; i < team.m_roster.size() - 1; ++i) {
        fout << team.m_roster[i].m_name << ',' << positionToStringHelper(team.m_roster[i].m_position) << ',' << team.m_roster[i].m_jersey_number << ',' << team.m_roster[i].m_rating << '\n';
    }
    fout << team.m_roster.back().m_name << ',' << positionToStringHelper(team.m_roster.back().m_position) << ',' << team.m_roster.back().m_jersey_number << ',' << team.m_roster.back().m_rating;
    fout.close();

    {
    INFO("addPLayer() function - unavailable jersey number");
        CHECK(team.addPlayer("Player 1", "QB", 1, 99) == Error::UNAVAILABLE);
        CHECK(team.addPlayer("Player 1", "QB", 2, 99) == Error::UNAVAILABLE);
        CHECK(team.addPlayer("Player 1", "QB", 3, 99) == Error::UNAVAILABLE);
        CHECK(team.addPlayer("Player 1", "QB", 4, 99) == Error::UNAVAILABLE);
        CHECK(team.addPlayer("Player 1", "QB", 5, 99) == Error::UNAVAILABLE);
        CHECK(team.addPlayer("Player 1", "QB", 6, 99) == Error::UNAVAILABLE);
    }
    {
    INFO("addPLayer() function - invalid player position");
        CHECK(team.addPlayer("Player 1", "qb", 11, 99) == Error::INVALID);
        CHECK(team.addPlayer("Player 1", "rb", 22, 99) == Error::INVALID);
        CHECK(team.addPlayer("Player 1", "wr", 33, 99) == Error::INVALID);
        CHECK(team.addPlayer("Player 1", "te", 44, 99) == Error::INVALID);
        CHECK(team.addPlayer("Player 1", "DE", 55, 99) == Error::INVALID);
        CHECK(team.addPlayer("Player 1", "LB", 66, 99) == Error::INVALID);
    }
    {
    INFO("addPLayer() function - invalid jersey number");
        CHECK(team.addPlayer("Player 1", "QB", -1, 99) == Error::INVALID);
        CHECK(team.addPlayer("Player 1", "QB", -2, 99) == Error::INVALID);
    }
    {
    INFO("addPLayer() function - invalid rating number");
        CHECK(team.addPlayer("Player 1", "QB", 11, -1) == Error::INVALID);
        CHECK(team.addPlayer("Player 1", "QB", 22, -2) == Error::INVALID);
    }
        {
    INFO("addPLayer() function - success");
        CHECK(team.addPlayer("Player 7", "QB", 11, 99) == Error::SUCCESS);
        CHECK(team.addPlayer("Player 8", "TE", 22, 99) == Error::SUCCESS);
        
        std::ifstream fin("test_team.csv");
        std::string line;
        std::vector<std::string> lines;
        while (std::getline(fin, line)) 
        {
            std::cout << "Read line: " << line << std::endl;
            lines.push_back(line);
        }
        CHECK(lines.size() == 8);
        CHECK(lines[6] == "Player 7,QB,11,99");
        CHECK(lines[7] == "Player 8,TE,22,99");
    }


    // Restore the original buffer so further cout calls are normal
    std::cout.rdbuf(coutBuf);
}

TEST_CASE("Test04-1: Game::simulatePregame() function", "[5 points]")
{
    Team chiefs("Chiefs");
    Team bills("Bills");
    Scoreboard scoreboard;
    Game game = {&chiefs, &bills, &scoreboard};
    {
    INFO("simulatePregame() function - seed = 0.");
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        game.simulatePregame(0);        
        std::string str = out.str();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(str.find("Bills @Chiefs") != std::string::npos);
        CHECK(game.m_scoreboard->possession == "away");
        CHECK(str.find("Bills starts the game.") != std::string::npos);
        CHECK(str.find("Pregame is over.") != std::string::npos);
    }

    {
    INFO("simulatePregame() function - seed = 2.");
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        game.simulatePregame(2);        
        std::string str = out.str();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK(str.find("Bills @Chiefs") != std::string::npos);
        CHECK(game.m_scoreboard->possession == "home");
        CHECK(str.find("Chiefs starts the game.") != std::string::npos);
        CHECK(str.find("Pregame is over.") != std::string::npos);
    }
}

TEST_CASE("Test04-2: Game::simulateHalftime() function", "[5 points]")
{
    Team chiefs("Chiefs");
    Team bills("Bills");
    Scoreboard scoreboard;
    Game game = {&chiefs, &bills, &scoreboard};
    {
    INFO("simulateHalftime() function.");
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        game.simulateHalftime();        
        std::string str = out.str();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK((str.find("First half is over.") != std::string::npos || str.find("first half is over.") != std::string::npos));
        CHECK((str.find("Score") != std::string::npos || str.find("score") != std::string::npos));
        CHECK(str.find("Patrick Mahomes") != std::string::npos);
        CHECK(str.find("Kareem Hunt") != std::string::npos);
        CHECK(str.find("James Cook") != std::string::npos);
        CHECK(str.find("Curtis Samuel") != std::string::npos);
    }
}

TEST_CASE("Test04-3: Game::simulateEndgame() function", "[5 points]")
{
    Team chiefs("Chiefs");
    Team bills("Bills");
    Scoreboard scoreboard;
    Game game = {&chiefs, &bills, &scoreboard};
    {
    INFO("simulateEndgame() function.");
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        game.simulateEndgame();        
        std::string str = out.str();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        CHECK((str.find("Game is over.") != std::string::npos || str.find("game is over.") != std::string::npos));
        CHECK((str.find("Score") != std::string::npos || str.find("score") != std::string::npos));
        CHECK(str.find("Patrick Mahomes") != std::string::npos);
        CHECK(str.find("Kareem Hunt") != std::string::npos);
        CHECK(str.find("James Cook") != std::string::npos);
        CHECK(str.find("Curtis Samuel") != std::string::npos);
        CHECK(str.find("draw") != std::string::npos);
    }
}

TEST_CASE("Test04-4: Game::simulateGameDay() function", "[5 points]")
{
    Team chiefs("Chiefs");
    Team bills("Bills");
    Scoreboard scoreboard;
    Game game = {&chiefs, &bills, &scoreboard};
    {
    INFO("simulateGameDay() function - seed = 0.");

        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        game.simulateGameDay(0);        
        std::string str = out.str();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);


        CHECK(str.find("Bills @Chiefs") != std::string::npos);
        CHECK(game.m_scoreboard->possession == "home");
        CHECK(str.find("Bills starts the game.") != std::string::npos);
        CHECK(str.find("Pregame is over.") != std::string::npos);


        CHECK(str.find("Bills have the possession") != std::string::npos);


        CHECK((str.find("First half is over.") != std::string::npos || str.find("first half is over.") != std::string::npos));
        CHECK((str.find("Score") != std::string::npos || str.find("score") != std::string::npos));
        CHECK(str.find("Patrick Mahomes") != std::string::npos);
        CHECK(str.find("Kareem Hunt") != std::string::npos);
        CHECK(str.find("James Cook") != std::string::npos);
        CHECK(str.find("Curtis Samuel") != std::string::npos);


        CHECK(str.find("Chiefs have the possession") != std::string::npos);
        CHECK(count(str, "Possession") == 2);

        CHECK((str.find("Game is over.") != std::string::npos || str.find("game is over.") != std::string::npos));
        CHECK((str.find("Score") != std::string::npos || str.find("score") != std::string::npos));
        CHECK(str.find("Patrick Mahomes") != std::string::npos);
        CHECK(str.find("Kareem Hunt") != std::string::npos);
        CHECK(str.find("James Cook") != std::string::npos);
        CHECK(str.find("Curtis Samuel") != std::string::npos);
    }
}

TEST_CASE("Test04-5: Game::saveGameStats() function - no games played", "[5 points]") 
{   
    {
        int seed = int(std::chrono::steady_clock::now().time_since_epoch().count());
        std::string name_home_team = "home" + std::to_string(observeUniformInt(1,1000,seed));
        std::vector<Player> players_1 = {
            {"Mahomes",         PlayerPosition::QB, name_home_team, 15, 99},
            {"Kelce",           PlayerPosition::TE, name_home_team, 87, 99},
            {"Pacheco",         PlayerPosition::RB, name_home_team, 10, 87},
            {"Brown",           PlayerPosition::WR, name_home_team,  5, 81},
            {"Rice",            PlayerPosition::WR, name_home_team,  4, 81},
            {"Edwards-Helaire", PlayerPosition::RB, name_home_team, 25, 75}
        };
        Team home_team;
        home_team.m_name = name_home_team;
        home_team.m_roster = players_1;

        std::string name_away_team = "away" + std::to_string(observeUniformInt(1,1000,seed));
        std::vector<Player> players_2 = {
            {"Player 1", PlayerPosition::QB, name_away_team, 1, 90},
            {"Player 2", PlayerPosition::WR, name_away_team, 2, 50},
            {"Player 3", PlayerPosition::RB, name_away_team, 3, 90},
            {"Player 4", PlayerPosition::RB, name_away_team, 4, 90},
            {"Player 5", PlayerPosition::TE, name_away_team, 5, 50},
            {"Player 6", PlayerPosition::WR, name_away_team, 6, 50}
        };
        Team away_team;
        away_team.m_name = name_away_team;
        away_team.m_roster = players_2; 

        Scoreboard scoreboard;
        Game game(&home_team, &away_team, &scoreboard);
        
        INFO("saveGameStats() function - no games played");
        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        game.saveGameStats();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        // check home team stats
        std::ifstream fin_home_15 (name_home_team + "_15.csv");
        CHECK(fin_home_15.is_open());
        std::string line;
        std::getline(fin_home_15, line);
        CHECK(line == name_away_team + ",0,0,0,0,0,0");

        std::ifstream fin_home_87 (name_home_team + "_87.csv");
        CHECK(fin_home_87.is_open());
        std::getline(fin_home_87, line);
        CHECK(line == name_away_team + ",0,0,0,0,0,0");

        std::ifstream fin_home_10 (name_home_team + "_10.csv");
        CHECK(fin_home_10.is_open());
        std::getline(fin_home_10, line);
        CHECK(line == name_away_team + ",0,0,0,0,0,0");

        std::ifstream fin_home_5 (name_home_team + "_5.csv");
        CHECK(fin_home_5.is_open());
        std::getline(fin_home_5, line);
        CHECK(line == name_away_team + ",0,0,0,0,0,0");

        std::ifstream fin_home_4 (name_home_team + "_4.csv");
        CHECK(fin_home_4.is_open());
        std::getline(fin_home_4, line);
        CHECK(line == name_away_team + ",0,0,0,0,0,0");

        std::ifstream fin_home_25 (name_home_team + "_25.csv");
        CHECK(fin_home_25.is_open());
        std::getline(fin_home_25, line);
        CHECK(line == name_away_team + ",0,0,0,0,0,0");

        //check away team stats
        std::ifstream fin_away_1 (name_away_team + "_1.csv");
        CHECK(fin_away_1.is_open());
        std::getline(fin_away_1, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_2 (name_away_team + "_2.csv");
        CHECK(fin_away_2.is_open());
        std::getline(fin_away_2, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_3 (name_away_team + "_3.csv");
        CHECK(fin_away_3.is_open());
        std::getline(fin_away_3, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_4 (name_away_team + "_4.csv");
        CHECK(fin_away_4.is_open());
        std::getline(fin_away_4, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_5 (name_away_team + "_5.csv");
        CHECK(fin_away_5.is_open());
        std::getline(fin_away_5, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_6 (name_away_team + "_6.csv");
        CHECK(fin_away_6.is_open());
        std::getline(fin_away_6, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");
    }

    int seed = int(std::chrono::steady_clock::now().time_since_epoch().count());
    std::string name_home_team = "home" + std::to_string(observeUniformInt(1,1000,seed));
    std::vector<Player> players_1 = {
        {"Mahomes",         PlayerPosition::QB, name_home_team, 15, 99},
        {"Kelce",           PlayerPosition::TE, name_home_team, 87, 99},
        {"Pacheco",         PlayerPosition::RB, name_home_team, 10, 87},
        {"Brown",           PlayerPosition::WR, name_home_team,  5, 81},
        {"Rice",            PlayerPosition::WR, name_home_team,  4, 81},
        {"Edwards-Helaire", PlayerPosition::RB, name_home_team, 25, 75}
    };
    Team home_team;
    home_team.m_name = name_home_team;
    home_team.m_roster = players_1;
    home_team.m_roster[0].m_game_stats = {3,2,1,1,10,5};
    home_team.m_roster[1].m_game_stats = {1,1,1,1,4,5};
    home_team.m_roster[2].m_game_stats = {1,0,0,0,0,0};
    home_team.m_roster[3].m_game_stats = {1,1,0,0,6,0};

    std::string name_away_team = "away" + std::to_string(observeUniformInt(1,1000,seed));
    std::vector<Player> players_2 = {
        {"Player 1", PlayerPosition::QB, name_away_team, 1, 90},
        {"Player 2", PlayerPosition::WR, name_away_team, 2, 50},
        {"Player 3", PlayerPosition::RB, name_away_team, 3, 90},
        {"Player 4", PlayerPosition::RB, name_away_team, 4, 90},
        {"Player 5", PlayerPosition::TE, name_away_team, 5, 50},
        {"Player 6", PlayerPosition::WR, name_away_team, 6, 50}
    };
    Team away_team;
    away_team.m_name = name_away_team;
    away_team.m_roster = players_2; 

    Scoreboard scoreboard;
    Game game(&home_team, &away_team, &scoreboard);

    {
    INFO("saveGameStats() function - after a game");


        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        game.saveGameStats();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        // check home team stats
        std::ifstream fin_home_15 (name_home_team + "_15.csv");
        CHECK(fin_home_15.is_open());
        std::string line;
        std::getline(fin_home_15, line);
        CHECK(line == name_away_team + ",3,2,1,1,10,5");

        std::ifstream fin_home_87 (name_home_team + "_87.csv");
        CHECK(fin_home_87.is_open());
        std::getline(fin_home_87, line);
        CHECK(line == name_away_team + ",1,1,1,1,4,5");

        std::ifstream fin_home_10 (name_home_team + "_10.csv");
        CHECK(fin_home_10.is_open());
        std::getline(fin_home_10, line);
        CHECK(line == name_away_team + ",1,0,0,0,0,0");

        std::ifstream fin_home_5 (name_home_team + "_5.csv");
        CHECK(fin_home_5.is_open());
        std::getline(fin_home_5, line);
        CHECK(line == name_away_team + ",1,1,0,0,6,0");

        std::ifstream fin_home_4 (name_home_team + "_4.csv");
        CHECK(fin_home_4.is_open());
        std::getline(fin_home_4, line);
        CHECK(line == name_away_team + ",0,0,0,0,0,0");

        std::ifstream fin_home_25 (name_home_team + "_25.csv");
        CHECK(fin_home_25.is_open());
        std::getline(fin_home_25, line);
        CHECK(line == name_away_team + ",0,0,0,0,0,0");

        //check away team stats
        std::ifstream fin_away_1 (name_away_team + "_1.csv");
        CHECK(fin_away_1.is_open());
        std::getline(fin_away_1, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_2 (name_away_team + "_2.csv");
        CHECK(fin_away_2.is_open());
        std::getline(fin_away_2, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_3 (name_away_team + "_3.csv");
        CHECK(fin_away_3.is_open());
        std::getline(fin_away_3, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_4 (name_away_team + "_4.csv");
        CHECK(fin_away_4.is_open());
        std::getline(fin_away_4, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_5 (name_away_team + "_5.csv");
        CHECK(fin_away_5.is_open());
        std::getline(fin_away_5, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_6 (name_away_team + "_6.csv");
        CHECK(fin_away_6.is_open());
        std::getline(fin_away_6, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");
    }
    home_team.m_roster[0].m_game_stats = {2,2,2,1,10,5};
    home_team.m_roster[1].m_game_stats = {1,1,0,0,6,0};;
    home_team.m_roster[2].m_game_stats = {};
    home_team.m_roster[3].m_game_stats = {};
    home_team.m_roster[4].m_game_stats = {1,1,1,1,4,3};
    home_team.m_roster[5].m_game_stats = {0,0,1,0,0,2};

    std::string name_away_team2 = "away" + std::to_string(observeUniformInt(1,1000,seed)+1000);
    std::vector<Player> players_22 = {
        {"Player 1", PlayerPosition::QB, name_away_team2, 1, 90},
        {"Player 2", PlayerPosition::WR, name_away_team2, 2, 50},
        {"Player 3", PlayerPosition::RB, name_away_team2, 3, 90},
        {"Player 4", PlayerPosition::RB, name_away_team2, 4, 90},
        {"Player 5", PlayerPosition::TE, name_away_team2, 5, 50},
        {"Player 6", PlayerPosition::WR, name_away_team2, 6, 50}
    };
    Team away_team2;
    away_team2.m_name = name_away_team2;
    away_team2.m_roster = players_22;  
    
    Scoreboard scoreboard2;
    Game game2(&home_team, &away_team2, &scoreboard2);

    {
    INFO("saveGameStats() function - after a second game");

        // Redirect cout to our std::stringstream buffer
        std::streambuf* coutBuf = std::cout.rdbuf();
        std::stringstream out;
        std::cout.rdbuf(out.rdbuf());
        // Redirect cin to a std::stringstream   
        std::streambuf* cinBuf = std::cin.rdbuf();
        std::stringstream input;
        input << std::string(100, '\n');
        std::cin.rdbuf(input.rdbuf());
        game2.saveGameStats();
        // Restore the original buffer so further cout calls are normal
        std::cout.rdbuf(coutBuf);

        // check home team stats
        std::ifstream fin_home_15 (name_home_team + "_15.csv");
        CHECK(fin_home_15.is_open());
        std::string line;
        std::getline(fin_home_15, line);
        std::getline(fin_home_15, line);
        CHECK(line == name_away_team2 + ",2,2,2,1,10,5");

        std::ifstream fin_home_87 (name_home_team + "_87.csv");
        CHECK(fin_home_87.is_open());
        std::getline(fin_home_87, line);
        std::getline(fin_home_87, line);
        CHECK(line == name_away_team2 + ",1,1,0,0,6,0");

        std::ifstream fin_home_10 (name_home_team + "_10.csv");
        CHECK(fin_home_10.is_open());
        std::getline(fin_home_10, line);
        std::getline(fin_home_10, line);
        CHECK(line == name_away_team2 + ",0,0,0,0,0,0");

        std::ifstream fin_home_5 (name_home_team + "_5.csv");
        CHECK(fin_home_5.is_open());
        std::getline(fin_home_5, line);
        std::getline(fin_home_5, line);
        CHECK(line == name_away_team2 + ",0,0,0,0,0,0");

        std::ifstream fin_home_4 (name_home_team + "_4.csv");
        CHECK(fin_home_4.is_open());
        std::getline(fin_home_4, line);
        std::getline(fin_home_4, line);
        CHECK(line == name_away_team2 + ",1,1,1,1,4,3");

        std::ifstream fin_home_25 (name_home_team + "_25.csv");
        CHECK(fin_home_25.is_open());
        std::getline(fin_home_25, line);
        std::getline(fin_home_25, line);
        CHECK(line == name_away_team2 + ",0,0,1,0,0,2");


        //check away team stats
        std::ifstream fin_away_1 (name_away_team2 + "_1.csv");
        CHECK(fin_away_1.is_open());
        std::getline(fin_away_1, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_2 (name_away_team2 + "_2.csv");
        CHECK(fin_away_2.is_open());
        std::getline(fin_away_2, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_3 (name_away_team2 + "_3.csv");
        CHECK(fin_away_3.is_open());
        std::getline(fin_away_3, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_4 (name_away_team2 + "_4.csv");
        CHECK(fin_away_4.is_open());
        std::getline(fin_away_4, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_5 (name_away_team2 + "_5.csv");
        CHECK(fin_away_5.is_open());
        std::getline(fin_away_5, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");

        std::ifstream fin_away_6 (name_away_team2 + "_6.csv");
        CHECK(fin_away_6.is_open());
        std::getline(fin_away_6, line);
        CHECK(line == "@" + name_home_team + ",0,0,0,0,0,0");
    }
}
*/







void DeleteFilesWithPrefix(const std::string& prefix) {
    // Get the current working directory
    std::filesystem::path folder_path = std::filesystem::current_path();

    // Check if the folder exists and is a directory
    if (std::filesystem::exists(folder_path) && std::filesystem::is_directory(folder_path)) {
        // Iterate over all files in the directory
        for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(folder_path)) {
            // Check if it's a regular file
            if (std::filesystem::is_regular_file(entry.path())) {
                // Get the file name as a string
                std::string file_name = entry.path().filename().string();
                
                // Check if the file name starts with the given prefix
                if (file_name.rfind(prefix, 0) == 0) {  // rfind with '0' checks prefix at start
                    std::filesystem::remove(entry.path());
                }
            }
        }
    } 
}

TEST_CASE("Dummy test case to delete player files") {
    DeleteFilesWithPrefix("home");
    DeleteFilesWithPrefix("away");
    DeleteFilesWithPrefix("49ers_");
    DeleteFilesWithPrefix("Bills_");
    DeleteFilesWithPrefix("Buccaneers_");
    DeleteFilesWithPrefix("Chiefs_");
    DeleteFilesWithPrefix("Cowboys_");
    DeleteFilesWithPrefix("Lions_");
    DeleteFilesWithPrefix("Ravens_");
    DeleteFilesWithPrefix("Texans_");
}