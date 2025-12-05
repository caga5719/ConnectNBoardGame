#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QScreen>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QDebug>
#include <QCoreApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui_(new Ui::MainWindow)
    , ed_(new EnterDiskCountDialog())
    , current_round_(1)
{
    ui_->setupUi(this);
    move(screen()->availableGeometry().center() - frameGeometry().center());

    //create all the UI labels and buttons
    timer_label_ = new QLabel("Time: 7s", this);
    status_label_ = new QLabel("Player 1's Turn", this);
    score_label_ = new QLabel("Round 1 of 3 | P1: 0 - P2: 0", this);

    //style the labels to make them bigger and centered
    timer_label_->setAlignment(Qt::AlignCenter);
    timer_label_->setStyleSheet("font-size: 16pt; font-weight: bold;");
    status_label_->setAlignment(Qt::AlignCenter);
    status_label_->setStyleSheet("font-size: 14pt;");
    score_label_->setAlignment(Qt::AlignCenter);
    score_label_->setStyleSheet("font-size: 14pt;");

    leaderboard_btn_ = new QPushButton("Leaderboard", this);
    powerup_btn_ = new QPushButton("Power-Ups", this);
    quit_btn_ = new QPushButton("Quit Game", this);


    //create layout for labels below the board
    QWidget* central = new QWidget(this);
    QVBoxLayout* main_layout = new QVBoxLayout(central);

    main_layout->addWidget(ui_->connectNGraphicsView);
    main_layout->addWidget(status_label_);
    main_layout->addWidget(timer_label_);
    main_layout->addWidget(score_label_);

    //create horizontal layout for centered buttons
    QHBoxLayout* button_layout = new QHBoxLayout();
    button_layout->addStretch();
    button_layout->addWidget(leaderboard_btn_);
    button_layout->addWidget(powerup_btn_);
    button_layout->addWidget(quit_btn_);
    button_layout->addStretch();

    main_layout->addLayout(button_layout);

    setCentralWidget(central);

    connect(leaderboard_btn_, &QPushButton::clicked, this, &MainWindow::showLeaderboard);
    connect(powerup_btn_, &QPushButton::clicked, this, &MainWindow::showPowerUps);
    connect(quit_btn_, &QPushButton::clicked, this, &MainWindow::quitGame);

    board_view_ = ui_->connectNGraphicsView;

    //use singleton pattern to get board instance
    board_ = ConnectBoard::getInstance(board_view_, timer_label_, status_label_);

    connect(board_, &ConnectBoard::roundOver, this, &MainWindow::handleRoundOver);
    connect(board_, &ConnectBoard::timeExpired, this, &MainWindow::handleTimeExpired);
    connect(ed_, &EnterDiskCountDialog::signal_diskCountPushButton_clicked,
            board_, &ConnectBoard::WinningDiskCountSubmitted);

    loadLeaderboard();
    startNewGame();
}

MainWindow::~MainWindow()
{
    delete player1_;
    delete player2_;
    delete ui_;
}


//get the ConnectN project directory path
QString MainWindow::getProjectDirectory()
{
    QString app_path = QCoreApplication::applicationDirPath();
    QDir dir(app_path);

    //navigate up from build directory to find ConnectN source directory
    //typical structure: ConnectN/build-ConnectN-Desktop-Debug/
    while (!dir.isRoot()) {
        if (dir.dirName() == "ConnectN" || dir.exists("ConnectN.pro")) {
            return dir.absolutePath();
        }
        if (!dir.cdUp()) {
            break;
        }
    }

    //if we can't find it, check current directory
    QDir current(QDir::currentPath());
    if (current.dirName() == "ConnectN" || current.exists("ConnectN.pro")) {
        return current.absolutePath();
    }

    //fallback to current directory
    return QDir::currentPath();
}


//get player names and start a new game
void MainWindow::startNewGame()
{
    //clear the board before starting new game
    board_->clearBoard();

    bool ok;
    QString p1_name = QInputDialog::getText(this, "Player 1", "Enter Player 1 name:",
                                            QLineEdit::Normal, "Player 1", &ok);
    if (!ok || p1_name.isEmpty()) p1_name = "Player 1";

    QString p2_name = QInputDialog::getText(this, "Player 2", "Enter Player 2 name:",
                                            QLineEdit::Normal, "Player 2", &ok);
    if (!ok || p2_name.isEmpty()) p2_name = "Player 2";

    player1_ = new Player(p1_name, "Red");
    player2_ = new Player(p2_name, "Yellow");

    board_->setPlayers(player1_, player2_);

    ed_->setModal(true);
    ed_->exec();

    current_round_ = 1;
    player1_->setRoundsWon(0);
    player2_->setRoundsWon(0);
    updateScoreDisplay();
}

void MainWindow::handleRoundOver(int winner)
{
    Player* winning_player = (winner == 1) ? player1_ : player2_;
    winning_player->setRoundsWon(winning_player->getRoundsWon() + 1);

    QMessageBox::information(this, "Round Over",
                             QString("%1 wins Round %2!").arg(winning_player->getName()).arg(current_round_));


    //check if game is over (someone won 2 rounds or hit max rounds)
    if (player1_->getRoundsWon() >= 2 || player2_->getRoundsWon() >= 2 || current_round_ >= MAX_ROUNDS_) {
        endGame();
    } else {
        current_round_++;
        updateScoreDisplay();
        board_->resetRound();
    }
}

void MainWindow::handleTimeExpired()
{
    status_label_->setText("Time expired! Turn skipped.");
}


void MainWindow::updateScoreDisplay()
{
    score_label_->setText(QString("Round %1 of %2 | %3: %4 - %5: %6")
                              .arg(current_round_).arg(MAX_ROUNDS_)
                              .arg(player1_->getName()).arg(player1_->getRoundsWon())
                              .arg(player2_->getName()).arg(player2_->getRoundsWon()));
}
//end the game and update stats
void MainWindow::endGame()
{
    Player* winner = (player1_->getRoundsWon() > player2_->getRoundsWon()) ? player1_ : player2_;
    Player* loser = (winner == player1_) ? player2_ : player1_;

    winner->setGamesPlayed(winner->getGamesPlayed() + 1);
    winner->setGamesWon(winner->getGamesWon() + 1);
    winner->updateWinPercentage();

    loser->setGamesPlayed(loser->getGamesPlayed() + 1);
    loser->updateWinPercentage();

    QMessageBox::information(this, "Game Over",
                             QString("%1 wins the game %2-%3!")
                                 .arg(winner->getName())
                                 .arg(winner->getRoundsWon())
                                 .arg(loser->getRoundsWon()));


    saveLeaderboard();

    int choice = QMessageBox::question(this, "Play Again?", "Would you like to play again?",
                                       QMessageBox::Yes | QMessageBox::No);
    if (choice == QMessageBox::Yes) {
        delete player1_;
        delete player2_;
        startNewGame();
    } else {
        close();
    }
}

void MainWindow::showLeaderboard()
{
    QString leaderboard_text = "=== LEADERBOARD ===\n\n";

    QString csv_path = getProjectDirectory() + "/leaderboard.csv";

    QFile file(csv_path);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString line = in.readLine();  //skip header

        int count = 0;
        while (!in.atEnd() && count < 20) {
            line = in.readLine();
            if (!line.isEmpty()) {
                QStringList parts = line.split(",");
                if (parts.size() >= 4) {
                    leaderboard_text += QString("%1. %2 - Games: %3, Wins: %4, Win%: %5\n")
                    .arg(count + 1)
                        .arg(parts[0])  //name
                        .arg(parts[1])  //games played
                        .arg(parts[2])  //games won
                        .arg(parts[3]); //win percentage
                    count++;
                }
            }
        }
        file.close();

        if (count == 0) {
            leaderboard_text += "No games played yet.\n";
        }

        leaderboard_text += QString("\n(CSV file location: %1)").arg(csv_path);
    } else {
        leaderboard_text += "No leaderboard data yet.\n";
        leaderboard_text += QString("\n(CSV will be created at: %1)").arg(csv_path);
    }

    QMessageBox::information(this, "Leaderboard", leaderboard_text);
}


//show powerup menu with per-player availability
void MainWindow::showPowerUps()
{
    Player* current = board_->getCurrentPlayer();
    if (!current) return;

    QStringList options;

    //only show powerups that current player hasn't used
    if (current->getClearRowColAvail()) {
        options << "Clear Row/Column";
    }
    if (current->getReplOppColorAvail()) {
        options << "Swap Opponent Disk Color";
    }
    options << "Cancel";

    if (options.size() == 1) {
        QMessageBox::information(this, "Power-Ups",
                                 QString("%1 has used all power-ups this round!").arg(current->getName()));
        return;
    }

    bool ok;
    QString choice = QInputDialog::getItem(this, "Power-Ups",
                                           QString("%1's Power-Ups:").arg(current->getName()),
                                           options, 0, false, &ok);

    if (!ok || choice == "Cancel") return;

    if (choice == "Clear Row/Column") {
        bool isRow = QMessageBox::question(this, "Row or Column?", "Clear a ROW?\n(No = clear a column)",
                                           QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes;
        board_->activateClearPowerUp(isRow);
        QMessageBox::information(this, "Power-Up Activated",
                                 QString("Click any tile on the board to clear its %1")
                                     .arg(isRow ? "row" : "column"));
    } else if (choice == "Swap Opponent Disk Color") {
        board_->activateSwapPowerUp();
        QMessageBox::information(this, "Power-Up Activated",
                                 "Click any opponent disk on the board to swap its color");
    }
}

void MainWindow::quitGame()
{
    int choice = QMessageBox::question(this, "Quit Game",
                                       "Are you sure you want to quit? (Current game will be forfeited)",
                                       QMessageBox::Yes | QMessageBox::No);
    if (choice == QMessageBox::Yes) {
        close();
    }
}


//save player stats to CSV file in ConnectN directory
void MainWindow::saveLeaderboard()
{
    QString csv_path = getProjectDirectory() + "/leaderboard.csv";

    QFile file(csv_path);

    //check if file exists to determine if we need to write header
    bool file_exists = file.exists();

    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);

        //if file is new or empty, write header
        if (!file_exists || file.size() == 0) {
            out << "Name,Games Played,Games Won,Win %\n";
        }

        //write both players' stats
        out << player1_->getName() << ","
            << player1_->getGamesPlayed() << ","
            << player1_->getGamesWon() << ","
            << QString::number(player1_->getWinPercentage(), 'f', 2) << "\n";

        out << player2_->getName() << ","
            << player2_->getGamesPlayed() << ","
            << player2_->getGamesWon() << ","
            << QString::number(player2_->getWinPercentage(), 'f', 2) << "\n";

        file.close();

        qDebug() << "Leaderboard saved to:" << csv_path;
    } else {
        qDebug() << "Failed to open leaderboard file for writing:" << csv_path;
    }
}

void MainWindow::loadLeaderboard()
{
    QString csv_path = getProjectDirectory() + "/leaderboard.csv";
    QFile file(csv_path);

    if (!file.exists()) {
        //create the file with header if it doesn't exist
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << "Name,Games Played,Games Won,Win %\n";
            file.close();
            qDebug() << "Created new leaderboard file at:" << csv_path;
        }
    } else {
        qDebug() << "Leaderboard file exists at:" << csv_path;
    }
}
