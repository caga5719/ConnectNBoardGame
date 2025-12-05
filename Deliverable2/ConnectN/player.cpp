#include "player.h"

Player::Player(QString name, QString color)
    : name_(name), color_(color), games_played_(0), games_won_(0),
    win_percentage_(0.0), clear_row_col_avail_(true),
    repl_opp_color_avail_(true), rounds_won_(0)
{
}


//calculate and update the win percentage
void Player::updateWinPercentage()
{
    if (games_played_ > 0) {
        win_percentage_ = (static_cast<double>(games_won_) / games_played_) * 100.0;
    } else {
        win_percentage_ = 0.0;
    }
}

void Player::resetPowerUps()
{
    clear_row_col_avail_ = true;
    repl_opp_color_avail_ = true;
}
