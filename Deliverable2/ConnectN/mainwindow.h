#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsView>
#include <QLabel>
#include <QPushButton>
#include <QMessageBox>
#include "enterdiskcountdialog.h"
#include "connectboard.h"
#include "player.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();


private slots:
    void handleRoundOver(int winner);
    void handleTimeExpired();
    void showLeaderboard();
    void showPowerUps();
    void quitGame();

private:
    void startNewGame();
    void updateScoreDisplay();
    void saveLeaderboard();
    void loadLeaderboard();
    void endGame();
    QString getProjectDirectory();  //helper to find ConnectN directory

    Ui::MainWindow* ui_;
    EnterDiskCountDialog* ed_;
    ConnectBoard* board_;
    QGraphicsView* board_view_;

    Player* player1_;
    Player* player2_;

    int current_round_;
    const int MAX_ROUNDS_ = 3;  //best of 3 rounds

    QLabel* timer_label_;
    QLabel* status_label_;
    QLabel* score_label_;
    QPushButton* leaderboard_btn_;
    QPushButton* powerup_btn_;
    QPushButton* quit_btn_;
};

#endif // MAINWINDOW_H
