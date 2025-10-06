#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <algorithm> // For std::remove

// Observer Interface
class Observer {
public:
    virtual void update(int runs, int wickets, int overs) = 0;
};

// ScoreBoard implements Observer
class ScoreBoard : public Observer {
private:
    int runs;
    int wickets;
    int overs;

public:
    ScoreBoard() : runs(0), wickets(0), overs(0) {}

    void update(int runs, int wickets, int overs) override {
        this->runs = runs;
        this->wickets = wickets;
        this->overs = overs;
        display_score();
    }

    void display_score() {
        std::cout << "Score: " << runs << "/" << wickets << ", Overs: " << overs << std::endl;
    }
};

// Subject Class
class Subject {
protected:
    std::vector<Observer*> observers;

public:
    void register_observer(Observer* observer) {
        observers.push_back(observer);
    }

    void unregister_observer(Observer* observer) {
        observers.erase(std::remove(observers.begin(), observers.end(), observer), observers.end());
    }

    virtual void notify_observers() = 0;
};

// Player Class
class Player {
public:
    std::string name;
    std::string player_type;

    Player(const std::string& name, const std::string& player_type) : name(name), player_type(player_type) {}
};

// Team Class
class Team {
public:
    std::string name;
    std::vector<Player> players;
    Player* captain;

    Team(const std::string& name, const std::vector<Player>& players) : name(name), players(players), captain(nullptr) {}

    void choose_captain(Player* player) {
        captain = player;
    }
};

// Innings extends Subject
class Innings : public Subject {
private:
    Team* team;
    std::vector<int> overs;
    int total_runs;
    int total_wickets;

public:
    Innings(Team* team) : team(team), total_runs(0), total_wickets(0) {}

    void add_over(int runs, int wickets) {
        overs.push_back(overs.size() + 1); // each over is represented by its index
        total_runs += runs;
        total_wickets += wickets;
        notify_observers();
    }

    void notify_observers() override {
        for (auto observer : observers) {
            observer->update(total_runs, total_wickets, overs.size());
        }
    }
};

// Over Class
class Over {
public:
    int runs;
    int wickets;

    Over() : runs(0), wickets(0) {}

    void add_ball(int runs, bool is_wicket) {
        this->runs += runs;
        if (is_wicket) {
            wickets += 1;
        }
    }
};

// Ball Class
class Ball {
public:
    int runs;
    bool is_wicket;
    Player* bowler;
    Player* batsman;

    Ball(int runs, bool is_wicket, Player* bowler, Player* batsman)
        : runs(runs), is_wicket(is_wicket), bowler(bowler), batsman(batsman) {}
};

// Base CricketMatch Class
class CricketMatch {
protected:
    Team* team1;
    Team* team2;
    Innings team1_innings;
    Innings team2_innings;
    ScoreBoard scoreboard;

public:
    CricketMatch(Team* team1, Team* team2)
        : team1(team1), team2(team2), team1_innings(team1), team2_innings(team2) {
        team1_innings.register_observer(&scoreboard);
        team2_innings.register_observer(&scoreboard);
    }

    virtual void start_match() = 0;

    // Accessors for innings
    Innings& get_team1_innings() { return team1_innings; }
    Innings& get_team2_innings() { return team2_innings; }
};

// ODI Match Class
class ODIMatch : public CricketMatch {
public:
    ODIMatch(Team* team1, Team* team2) : CricketMatch(team1, team2) {}

    void start_match() override {
        std::cout << "Starting ODI match with 50 overs per innings" << std::endl;
    }
};

// T20 Match Class
class T20Match : public CricketMatch {
public:
    T20Match(Team* team1, Team* team2) : CricketMatch(team1, team2) {}

    void start_match() override {
        std::cout << "Starting T20 match with 20 overs per innings" << std::endl;
    }
};

// Test Match Class
class TestMatch : public CricketMatch {
public:
    TestMatch(Team* team1, Team* team2) : CricketMatch(team1, team2) {}

    void start_match() override {
        std::cout << "Starting Test match with up to 5 days of play" << std::endl;
    }
};

// CricketMatchFactory for creating matches dynamically
class CricketMatchFactory {
public:
    static CricketMatch* create_match(const std::string& match_type, Team* team1, Team* team2) {
        if (match_type == "ODI") {
            return new ODIMatch(team1, team2);
        } else if (match_type == "T20") {
            return new T20Match(team1, team2);
        } else if (match_type == "Test") {
            return new TestMatch(team1, team2);
        } else {
            throw std::invalid_argument("Unknown match type");
        }
    }
};

// Example usage
int main() {
    // Creating players for teams
    std::vector<Player> players_team1 = { Player("Player1", "Batsman"), Player("Player2", "Bowler") };
    std::vector<Player> players_team2 = { Player("Player3", "Batsman"), Player("Player4", "Bowler") };

    // Creating teams
    Team team1("Team A", players_team1);
    Team team2("Team B", players_team2);

    // Creating a match using the factory pattern
    CricketMatch* match = CricketMatchFactory::create_match("T20", &team1, &team2);
    match->start_match();

    // Simulating match progress
    Over over1;
    over1.add_ball(4, false);  // 4 runs
    over1.add_ball(0, true);   // Wicket

    match->get_team1_innings().add_over(over1.runs, over1.wickets);  // Adding the over to the innings

    Over over2;
    over2.add_ball(1, false);  // 1 run

    match->get_team1_innings().add_over(over2.runs, over2.wickets);  // Adding another over

    delete match;
    return 0;
}
