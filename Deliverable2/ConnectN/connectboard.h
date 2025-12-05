#ifndef CONNECTBOARD_H
#define CONNECTBOARD_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QObject>
#include <QTimer>
#include <QLabel>
#include <vector>
#include "tile.h"
#include "player.h"

class ConnectBoard : public QObject
{
    Q_OBJECT

public:
    //ssingleton pattern
    static ConnectBoard* getInstance(QGraphicsView* board_view = nullptr,
                                     QLabel* timer_label = nullptr,
                                     QLabel* status_label = nullptr);

    void CreateBoard();
    void resetRound();
    void clearBoard();
    void setPlayers(Player* p1, Player* p2);


    //powerup functions
    void activateClearPowerUp(bool isRow);
    void executeClearPowerUp(int row, int col);
    void activateSwapPowerUp();
    void executeSwapPowerUp(int row, int col);

    bool isClearPowerUpActive() const { return clear_powerup_active_; }
    bool isSwapPowerUpActive() const { return swap_powerup_active_; }

    Player* getCurrentPlayer() const;

public slots:
    void WinningDiskCountSubmitted(int winning_disk_count);
    void handleTileClick(int row, int col);

signals:
    void roundOver(int winner);
    void timeExpired();

private slots:
    void updateTimer();

private:
    //singleton - private constructor
    explicit ConnectBoard(QGraphicsView* board_view, QLabel* timer_label, QLabel* status_label);

    //Delete copy constructor and assignment operator
    ConnectBoard(const ConnectBoard&) = delete;
    ConnectBoard& operator=(const ConnectBoard&) = delete;

    static ConnectBoard* instance_;

    void dropDisk(int col);
    bool checkWin(int row, int col);
    bool checkDirection(int row, int col, int dRow, int dCol);
    void switchPlayer();
    void startTurnTimer();

    QGraphicsView* board_view_;
    QGraphicsScene* board_scene_;
    QLabel* timer_label_;
    QLabel* status_label_;
    QTimer* turn_timer_;

    int winning_disk_count_;
    std::vector<std::vector<Tile*>> board_;
    int rows_;
    int cols_;
    float tile_width_;
    float tile_height_;
    int current_player_;
    bool game_over_;
    int time_remaining_;

    Player* player1_;
    Player* player2_;

    //powerup state
    bool clear_powerup_active_;
    bool swap_powerup_active_;
    bool clear_is_row_;
};

#endif // CONNECTBOARD_H
