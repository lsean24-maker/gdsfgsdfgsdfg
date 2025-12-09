#pragma once
#include "Player.h"
#include "Team.h"

enum class GameState {
    PREGAME,
    PLAYTIME,
    HALFTIME,
    END,
    MAX_STATES
};

class Game {
public:
    Game();
    Game(Team* home_team, Team* away_team, Scoreboard* scoreboard);

    void simulatePregame(int seed);
    void simulateHalftime();
    void simulateEndgame();
    void simulateGameDay(int seed);
    void saveGameStats();

private:
    Team* m_home_team = nullptr;
    Team* m_away_team = nullptr;
    Scoreboard* m_scoreboard = nullptr;
};

//helper functions
void displayScoreboard(const std::string& home_name, const std::string& away_name, const Scoreboard* scoreboard);