#ifndef ODI_PLAYER_PERFORMANCE_ANALYSER_H
#define ODI_PLAYER_PERFORMANCE_ANALYSER_H

#define MAX_TEAMS 10
#define MAX_PLAYERS 50
#define MAX_ID 1000
#define MAX_NAME 50
#define ID_TABLE_SIZE 2000

typedef enum {
    BATSMAN = 0,
    BOWLER = 1,
    ALLROUNDER = 2
} Role;

typedef struct ODIPlayer {
    int playerID;
    char name[MAX_NAME + 1];
    char team_name[MAX_NAME + 1];
    Role role;
    int totalRuns;
    float battingAverage;
    float strikeRate;
    int wickets;
    float economyRate;
    float performanceIndex;
    struct ODIPlayer *nextTeamPlayer;
    struct ODIPlayer *nextRolePlayer;
} ODIPlayer;

typedef struct {
    int teamId;
    char name[MAX_NAME + 1];
    int totalPlayers;
    float averageBattingStrikeRate;
    double totalBattingStrikeRate;
    int strikeRatePlayerCount;
    ODIPlayer *firstTeamPlayer;
    ODIPlayer *lastTeamPlayer;
    ODIPlayer *firstPlayerByRole[3];
} Team;

void initializePlayerAndTeamData(void);
void addNewPlayer(void);
void displayPlayersOfTeam(void);
void displayTeamsByAverageStrikeRate(void);
void displayTopKPlayers(void);
void displayPlayersByRoleAcrossTeams(void);
void freeAllPlayerRecords(void);

#endif
