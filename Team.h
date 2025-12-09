#pragma once
#include "Player.h"

enum class Error {
    SUCCESS,
    INVALID,
    MISSING,
    UNAVAILABLE,
    NUM_ERRORS
};

class Team {
public:

    Team();
    Team(std::string name); // this constructor calls the loadTeam member function
    double calcPlayProb();
    Player* getQB();
    Player* getPlayer(Play play, int seed);
    void simulatePossession(Scoreboard* scoreboard);
    void displayTeamStats() const;
    void loadTeam(std::ifstream& fin);
    std::string chooseOpponent(std::vector<std::string>& team_names, int seed);
    Error displayPlayers() const;
    Error addPlayer(const std::string& name, const std::string& str_position, int jersey_number, int rating);

    std::string getName();
    void setName(std::string name);

    friend class Game;

private:
    std::string m_name = "missing";
    std::vector<Player> m_roster;
};

