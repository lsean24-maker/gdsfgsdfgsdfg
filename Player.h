#pragma once

#include <string>
#include <vector>

enum class PlayerPosition {
    QB,
    RB,
    WR,
    TE,
    NUM_POSITIONS
};

enum class Play {
    PASSING,
    RUSHING,
    NUM_PLAYS
};

struct PlayerStats {
    int num_pass_attempts = 0;
    int num_pass_completions = 0;
    int num_rush_attempts = 0;
    int num_touchdowns = 0;
    int yards_passing = 0;
    int yards_rushing = 0;
};

struct Scoreboard {
    int home_score = 0;
    int away_score = 0; 
    int current_down = 0;
    int yards_to_go = 0;
    std::string possession = "missing";
};

class Team; // forward declaration for class Team
class Game;

class Player {
public:
    Player();
    Player(std::string name, PlayerPosition position, std::string team_name, int jersey_number, int m_rating);
    bool execPassingPlay(Player* receiver, Scoreboard* scoreboard, int seed);
    bool execRushingPlay(Player* back, Scoreboard* scoreboard, int seed) ;

    friend class Team;
    friend class Game;

private:
    std::string m_name = "missing";
    PlayerPosition m_position = PlayerPosition::NUM_POSITIONS;
    std::string m_team_name = "missing";
    int m_jersey_number = -1;                      
    int m_rating = 0;
    PlayerStats m_game_stats {};
};


// helper functions
bool observeBernoulli(double p, int seed);
int observeUniformInt(int min, int max, int seed);
