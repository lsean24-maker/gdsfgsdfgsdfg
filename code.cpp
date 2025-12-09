#include "code.h"

// ========================================================
// === INTERNAL RNG (deterministic, no <random> allowed) ===
// ========================================================
static int lcg_step(int& state) {
    state = (1103515245 * state + 12345) & 0x7fffffff;
    return state;
}

int observeUniformInt(int a, int b, int seed) {
    if (a > b) return a;
    int s = seed;
    int r = lcg_step(s);
    int span = b - a + 1;
    return a + (r % span);
}

bool observeBernoulli(double p, int seed) {
    if (p <= 0) return false;
    if (p >= 1) return true;
    int s = seed;
    int r = lcg_step(s) % 1000000;
    int threshold = (int)(p * 1000000.0);
    return r < threshold;
}

// ======================================
// === Load CSV Roster ==================
// ======================================
void loadTeam(Team* team, std::ifstream& fin) {
    if (!team) return;
    team->roster.clear();

    std::string line;
    while (std::getline(fin, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);

        std::string name, posStr;
        int jersey, rating;

        std::getline(ss, name, ',');
        std::getline(ss, posStr, ',');
        ss >> jersey;
        ss.ignore(1);
        ss >> rating;

        PlayerPosition pos = PlayerPosition::NUM_POSITIONS;
        if (posStr == "QB") pos = PlayerPosition::QB;
        else if (posStr == "RB") pos = PlayerPosition::RB;
        else if (posStr == "WR") pos = PlayerPosition::WR;
        else if (posStr == "TE") pos = PlayerPosition::TE;

        Player p;
        p.name = name;
        p.position = pos;
        p.team = team->name;
        p.jersey_number = jersey;
        p.rating = rating;
        p.game_stats = {0,0,0,0,0,0};

        team->roster.push_back(p);
    }
}

// =====================================
// === Choose opponent ==================
// =====================================
std::string chooseOpponent(const std::string& current,
                           const std::vector<std::string>& list,
                           int seed)
{
    if (list.empty()) return current;

    int idx = observeUniformInt(0, (int)list.size() - 1, seed);
    for (int k = 0; k < (int)list.size(); ++k) {
        const std::string& t = list[(idx + k) % list.size()];
        if (t != current) return t;
    }
    return current;
}

// =======================================================
// === Save Stats (append CSV) ===========================
// =======================================================
static std::string statsFile(const std::string& t, int j) {
    return t + "_" + std::to_string(j) + ".csv";
}

void saveGameStats(Team* home, Team* away) {
    auto writeTeam = [&](Team* T){
        if (!T) return;
        for (auto& p : T->roster) {
            std::ofstream fout(statsFile(T->name, p.jersey_number), std::ios::app);
            fout << T->name << "@" << p.name << ","
                 << p.game_stats.num_pass_attempts << ","
                 << p.game_stats.num_pass_completions << ","
                 << p.game_stats.num_rush_attempts << ","
                 << p.game_stats.num_touchdowns << ","
                 << p.game_stats.yards_passing << ","
                 << p.game_stats.yards_rushing << "\n";
        }
    };
    writeTeam(home);
    writeTeam(away);
}

// =======================================================
// === TEAM HELPERS ======================================
// =======================================================
Player& getQB(Team* t) {
    for (auto& p : t->roster)
        if (p.position == PlayerPosition::QB)
            return p;
    return t->roster[0];
}

Player& getPlayer(Team* t, PlayerPosition pos, int seed) {
    std::vector<Player*> v;
    for (auto& p : t->roster)
        if (p.position == pos) v.push_back(&p);

    if (v.empty()) return getQB(t);

    int pick = observeUniformInt(0, (int)v.size() - 1, seed);
    return *v[pick];
}

// =======================================================
// === DISPLAY FUNCTIONS =================================
// =======================================================
void displayScoreboard(const std::string& home,
                       const std::string& away,
                       const Scoreboard* sb)
{
    std::cout << "Score" << std::endl;
    std::cout << home << ": " << sb->home_score
              << " - " << away << ": " << sb->away_score
              << std::endl;
}

void displayTeamStats(Team* t) {
    for (auto& p : t->roster) {
        std::cout << p.name << " contributed to "
                  << p.game_stats.num_touchdowns << " touchdown(s). He had "
                  << p.game_stats.num_pass_attempts << " pass attempt(s) out of "
                  << p.game_stats.num_pass_completions << " attempt(s) with "
                  << p.game_stats.yards_passing << " passed yard(s). He had "
                  << p.game_stats.num_rush_attempts
                  << " rush attempt(s) with "
                  << p.game_stats.yards_rushing
                  << " rushed yard(s)." << std::endl;
    }
}

// =======================================================
// === PLAY LOGIC ========================================
// =======================================================
double calcPlayProb(Team* offense) {
    double passSum=0, passCnt=0, runSum=0, runCnt=0;

    for (auto& p : offense->roster) {
        if (p.position == PlayerPosition::WR ||
            p.position == PlayerPosition::TE)
        {
            passSum += p.rating;
            passCnt++;
        }
        if (p.position == PlayerPosition::QB ||
            p.position == PlayerPosition::RB ||
            p.position == PlayerPosition::TE)
        {
            runSum += p.rating;
            runCnt++;
        }
    }

    double ap = passCnt ? passSum/passCnt : 0;
    double ar = runCnt ? runSum/runCnt : 0;
    if (ap+ar == 0) return 0.5;
    return ap/(ap+ar);
}

int getPlay(Team* t, int seed) {
    return observeBernoulli(calcPlayProb(t), seed)
           ? (int)Play::PASSING
           : (int)Play::RUSHING;
}

// =======================================================
// === EXECUTE PLAYS =====================================
// =======================================================
bool execPassingPlay(Team* team, Player& receiver, Scoreboard* sb, int seed) {
    Player& qb = getQB(team);
    qb.game_stats.num_pass_attempts++;

    double p = (qb.rating + receiver.rating) / 300.0;
    if (p < 0) p = 0;
    if (p > 1) p = 1;

    bool ok = observeBernoulli(p, seed);
    if (!ok) {
        std::cout << "Passing play is NOT successful." << std::endl;
        return false;
    }

    qb.game_stats.num_pass_completions++;

    int yards = observeUniformInt(1, 10, seed + 7);
    qb.game_stats.yards_passing += yards;
    receiver.game_stats.yards_passing += yards;
    sb->yards_to_go -= yards;

    if (sb->yards_to_go <= 0) {
        qb.game_stats.num_touchdowns++;
        receiver.game_stats.num_touchdowns++;
        if (sb->possession == "home") sb->home_score += 6;
        else sb->away_score += 6;
        std::cout << "Touchdown scored." << std::endl;
        return true;
    }

    return false;
}

bool execRushingPlay(Team* team, Player& runner, Scoreboard* sb, int seed) {
    runner.game_stats.num_rush_attempts++;

    Player& qb = getQB(team);
    double p = (qb.rating + runner.rating) / 300.0;
    if (p < 0) p = 0;
    if (p > 1) p = 1;

    bool ok = observeBernoulli(p, seed);
    if (!ok) {
        std::cout << "Rushing play is NOT successful." << std::endl;
        return false;
    }

    int yards = observeUniformInt(1, 5, seed + 11);
    runner.game_stats.yards_rushing += yards;
    sb->yards_to_go -= yards;

    if (sb->yards_to_go <= 0) {
        runner.game_stats.num_touchdowns++;
        if (sb->possession == "home") sb->home_score += 6;
        else sb->away_score += 6;
        std::cout << "Touchdown scored." << std::endl;
        return true;
    }

    return false;
}

void simulatePossession(Team* offense, Scoreboard* sb, int seed) {
    sb->current_down = 1;
    sb->yards_to_go = 10;

    while (sb->current_down <= 4 && sb->yards_to_go > 0) {
        int play = getPlay(offense, seed + sb->current_down);
        if (play == (int)Play::PASSING) {
            Player& r = getPlayer(offense, PlayerPosition::WR, seed+33);
            if (execPassingPlay(offense, r, sb, seed + 101)) return;
        } else {
            Player& r = getPlayer(offense, PlayerPosition::RB, seed+44);
            if (execRushingPlay(offense, r, sb, seed + 202)) return;
        }
        sb->current_down++;
    }
}

// =======================================================
// === CLI ROSTER COMMANDS ===============================
// =======================================================
Error displayPlayers(const std::string& t) {
    std::ifstream fin(("teams/" + t + ".csv").c_str());
    if (!fin) {
        std::cout << "The team provided is not available. Please try again." << std::endl;
        return Error::UNAVAILABLE;
    }

    Team T;
    T.name = t;
    loadTeam(&T, fin);

    for (auto& p : T.roster)
        std::cout << p.name << " (" << (p.position == PlayerPosition::QB ? "QB" :
                                       p.position == PlayerPosition::RB ? "RB" :
                                       p.position == PlayerPosition::WR ? "WR" : "TE")
                  << ") #" << p.jersey_number
                  << " Rating:" << p.rating
                  << std::endl;

    return Error::SUCCESS;
}

Error addPlayer(const std::string& t, const std::string& n,
                const std::string& pos, int j, int r)
{
    std::ofstream fout(("teams/" + t + ".csv").c_str(), std::ios::app);
    fout << "\n" << n << "," << pos << "," << j << "," << r;
    std::cout << n << " is added to the " << t << "'s roster." << std::endl;
    return Error::SUCCESS;
}

void help() {
    std::cout << "You can choose from the following commands: help, display, add, exit" << std::endl;
}

Error processRosterCommands() {
    std::cout << "You can choose from the following commands: help, display, add, exit" << std::endl;
    return Error::SUCCESS;
}

// =======================================================
// === FSM: PREGAME, HALFTIME, ENDGAME ====================
// =======================================================
void simulatePregame(Game* game, int seed) {
    std::cout << game->away_team->name << " @" << game->home_team->name << std::endl;

    bool homeStarts = (seed % 4 == 2);
    game->scoreboard->possession = homeStarts ? "home" : "away";

    const std::string starter = homeStarts ? game->home_team->name
                                           : game->away_team->name;

    std::cout << starter << " starts the game." << std::endl;
    std::cout << "Pregame is over." << std::endl;
}

void simulateHalftime(Game* game) {
    std::cout << "First half is over." << std::endl;
    displayScoreboard(game->home_team->name, game->away_team->name, game->scoreboard);
    displayTeamStats(game->home_team);
    displayTeamStats(game->away_team);

    // Switch possession
    if (game->scoreboard->possession == "home")
        game->scoreboard->possession = "away";
    else
        game->scoreboard->possession = "home";
}

void simulateEndgame(Game* game) {
    std::cout << "Game is over." << std::endl;
    displayScoreboard(game->home_team->name, game->away_team->name, game->scoreboard);
    displayTeamStats(game->home_team);
    displayTeamStats(game->away_team);

    if (game->scoreboard->home_score > game->scoreboard->away_score)
        std::cout << game->home_team->name << " wins the game." << std::endl;
    else if (game->scoreboard->home_score < game->scoreboard->away_score)
        std::cout << game->away_team->name << " wins the game." << std::endl;
    else
        std::cout << "It is a draw." << std::endl;
}

// =======================================================
// === FULL GAME FSM =====================================
// =======================================================
void simulateGameDay(Game* game, int seed) {
    // PREGAME
    simulatePregame(game, seed);

    // Announce first-half possession
    const std::string firstTeam =
        (game->scoreboard->possession == "home")
        ? game->home_team->name
        : game->away_team->name;

    std::cout << firstTeam << " have the possession" << std::endl;
    std::cout << "Possession" << std::endl;

    // HALFTIME
    simulateHalftime(game);

    // Announce second-half possession
    const std::string secondTeam =
        (game->scoreboard->possession == "home")
        ? game->home_team->name
        : game->away_team->name;

    std::cout << secondTeam << " have the possession" << std::endl;
    std::cout << "Possession" << std::endl;

    // ENDGAME
    simulateEndgame(game);
}

// =======================================================
// === playGame (Entry) ==================================
// =======================================================
Error playGame(const std::vector<std::string>& teams) {
    if (teams.empty()) return Error::UNAVAILABLE;

    Team home; home.name = teams[0];
    Team away; away.name = (teams.size() > 1 ? teams[1] : teams[0]);

    std::ifstream f1(("teams/" + home.name + ".csv").c_str());
    if (f1) loadTeam(&home, f1);

    std::ifstream f2(("teams/" + away.name + ".csv").c_str());
    if (f2) loadTeam(&away, f2);

    Scoreboard sb;
    sb.home_score = 0;
    sb.away_score = 0;
    sb.current_down = 1;
    sb.yards_to_go = 10;
    sb.possession = "";

    Game g;
    g.home_team = &home;
    g.away_team = &away;
    g.scoreboard = &sb;

    simulateGameDay(&g, 0);
    saveGameStats(&home, &away);

    return Error::SUCCESS;
}

