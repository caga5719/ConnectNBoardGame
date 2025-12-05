#ifndef PLAYER_H
#define PLAYER_H

#include <QString>

class Player
{
public:
    Player(QString name, QString color);

    QString getName() const { return name_; }
    void setName(QString name) { name_ = name; }

    QString getColor() const { return color_; }
    void setColor(QString color) { color_ = color; }


    int getGamesPlayed() const { return games_played_; }
    void setGamesPlayed(int games) { games_played_ = games; }

    int getGamesWon() const { return games_won_; }
    void setGamesWon(int games) { games_won_ = games; }

    double getWinPercentage() const { return win_percentage_; }
    void updateWinPercentage();

    //powerup availability getters/setters
    bool getClearRowColAvail() const { return clear_row_col_avail_; }
    void setClearRowColAvail(bool avail) { clear_row_col_avail_ = avail; }

    bool getReplOppColorAvail() const { return repl_opp_color_avail_; }
    void setReplOppColorAvail(bool avail) { repl_opp_color_avail_ = avail; }


    int getRoundsWon() const { return rounds_won_; }
    void setRoundsWon(int rounds) { rounds_won_ = rounds; }

    void resetPowerUps();

private:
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
