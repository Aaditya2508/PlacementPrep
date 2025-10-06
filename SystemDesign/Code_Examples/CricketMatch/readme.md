# Key Requirements:
#### Cricket Match Types: A match can be of different types (e.g., One Day, T20, Test Match).
#### Teams and Players: Two teams, each with 11 players. A player can be a batsman, bowler, wicketkeeper, etc.
#### Score Tracking: Runs, wickets, balls, and overs need to be tracked.
#### Innings: There are two innings (one for each team in ODI/T20), and multiple innings for a test match.
#### Overs and Balls: Keep track of overs and the number of balls in each over.
#### Match Result: The match can end in a win, loss, tie, or draw.

# Key Classes
#### CricketMatch: Represents a match between two teams.
#### Team: Represents a team consisting of players.
#### Player: Represents a player who can be a batsman, bowler, or all-rounder.
#### Innings: Represents an innings of a team during the match.
#### Over: Represents an over in the match consisting of six balls.
#### Ball: Represents a single ball in an over, with details like runs scored, or wicket taken.
#### ScoreBoard: Maintains the score of the match.

# Class Relationships:
#### CricketMatch has two Teams.
#### Team has a list of Players.
#### Innings is associated with a Team.
#### Innings has a list of Overs.
#### Over has a list of Balls.
#### ScoreBoard is associated with CricketMatch and tracks runs, wickets, overs, etc.

# class diagram
CricketMatch
  - Team (team1, team2)
  - Innings (team1Innings, team2Innings)
  - ScoreBoard

Team
  - Player[] (list of players)
  - Captain: Player

Innings (inherits Subject)
  - Team
  - int totalRuns
  - int totalWickets
  - int overs[]
  - Over[] (list of overs)

Over
  - Ball[] (list of balls)
  - int runs
  - int wickets

Ball
  - int runs
  - bool isWicket
  - Player bowler
  - Player batsman

ScoreBoard (inherits Observer)
  - int runs
  - int wickets
  - int overs

Player
  - string name
  - string playerType (Batsman, Bowler, AllRounder)

CricketMatchFactory
  - Static Method: create_match(match_type, team1, team2) -> CricketMatch
