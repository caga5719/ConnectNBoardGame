#ifndef PLAYER_H
#define PLAYER_H

#include <QString>

class Player
{
public:
    Player(QString name, QString color);

    QString getName() const { return name_; }
    QString getColor() const { return color_; }

    int getGamesPlayed() const { return games_played_; }
    int getGamesWon() const { return games_won_; }
    double getWinPercentage() const { return win_percentage_; }

    void incrementGamesPlayed() { games_played_++; }
    void incrementGamesWon() { games_won_++; updateWinPercentage(); }

    //powerup availability getters/setters
    bool getClearRowColAvail() const { return clear_row_col_avail_; }
    bool getReplOppColorAvail() const { return repl_opp_color_avail_; }
    void useClearRowCol() { clear_row_col_avail_ = false; }
    void useReplOppColor() { repl_opp_color_avail_ = false; }

    int getRoundsWon() const { return rounds_won_; }
    void incrementRoundsWon() { rounds_won_++; }

    void resetPowerUps() { clear_row_col_avail_ = true; repl_opp_color_avail_ = true; }

private:
    void updateWinPercentage();

    QString name_;
    QString color_;
    int games_played_;
    int games_won_;
    double win_percentage_;
    bool clear_row_col_avail_;
    bool repl_opp_color_avail_;
    int rounds_won_;
};

#endif // PLAYER_H
