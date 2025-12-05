#include "connectboard.h"
#include <QDebug>

//initialize static instance
ConnectBoard* ConnectBoard::instance_ = nullptr;

//singleton getInstance method
ConnectBoard* ConnectBoard::getInstance(QGraphicsView* board_view,
                                        QLabel* timer_label,
                                        QLabel* status_label)
{
    if (instance_ == nullptr) {
        if (board_view == nullptr || timer_label == nullptr || status_label == nullptr) {
            qDebug() << "Error: Cannot create ConnectBoard instance without required parameters";
            return nullptr;
        }
        instance_ = new ConnectBoard(board_view, timer_label, status_label);
    }
    return instance_;
}

ConnectBoard::ConnectBoard(QGraphicsView* board_view, QLabel* timer_label, QLabel* status_label)
    : board_view_(board_view), timer_label_(timer_label), status_label_(status_label),
    current_player_(1), game_over_(false), time_remaining_(7),
    player1_(nullptr), player2_(nullptr),
    clear_powerup_active_(false), swap_powerup_active_(false),
    rows_(0), cols_(0)
{
    board_scene_ = new QGraphicsScene;
    board_view_->setBackgroundBrush(QBrush(QColor(50, 255, 0)));
    board_view_->setScene(board_scene_);
    board_view_->setSceneRect(0, 0, board_view_->contentsRect().width(),
                              board_view_->contentsRect().height());

    turn_timer_ = new QTimer(this);
    connect(turn_timer_, &QTimer::timeout, this, &ConnectBoard::updateTimer);
}


//completely clear the board and remove all tiles
void ConnectBoard::clearBoard()
{
    turn_timer_->stop();

    //remove and delete all tiles from the scene
    for(int i = 0; i < rows_; i++) {
        for(int j = 0; j < cols_; j++) {
            if (board_[i][j]) {
                board_scene_->removeItem(board_[i][j]);
                delete board_[i][j];
                board_[i][j] = nullptr;
            }
        }
    }

    //clear the board vector
    board_.clear();

    rows_ = 0;
    cols_ = 0;
    game_over_ = false;
    current_player_ = 1;
    clear_powerup_active_ = false;
    swap_powerup_active_ = false;
}

//create the board grid based on winning disk count
void ConnectBoard::CreateBoard()
{
    //clear any existing board first
    clearBoard();

    rows_ = winning_disk_count_ + 2;
    cols_ = winning_disk_count_ + 3;
    tile_width_ = board_view_->contentsRect().width() / cols_;
    tile_height_ = board_view_->contentsRect().height() / rows_;

    board_.resize(rows_);
    int track_y = 0;

    //use prototype pattern - create a base tile and clone it
    Tile* prototype = new Tile(0, 0, tile_width_, tile_height_, 0, 0);

    for(int i = 0; i < rows_; i++) {
        board_[i].resize(cols_);
        int track_x = 0;
        for(int j = 0; j < cols_; j++) {
            //clone the prototype tile
            Tile* tile = prototype->clone(track_x, track_y, i, j);
            board_[i][j] = tile;
            board_scene_->addItem(tile);
            connect(tile, &Tile::tileClicked, this, &ConnectBoard::handleTileClick);
            track_x += tile_width_;
        }
        track_y += tile_height_;
    }

    delete prototype;  //clean up the prototype

    startTurnTimer();
}

void ConnectBoard::setPlayers(Player* p1, Player* p2)
{
    player1_ = p1;
    player2_ = p2;
}

Player* ConnectBoard::getCurrentPlayer() const
{
    return (current_player_ == 1) ? player1_ : player2_;
}


void ConnectBoard::WinningDiskCountSubmitted(int winning_disk_count)
{
    winning_disk_count_ = winning_disk_count;
    CreateBoard();
}

void ConnectBoard::handleTileClick(int row, int col)
{
    if (game_over_) return;

    //handle clear powerup - use the exact tile that was clicked
    if (clear_powerup_active_) {
        executeClearPowerUp(row, col);
        return;
    }

    //handle swap powerup
    if (swap_powerup_active_) {
        if (board_[row][col]->getOwner() != 0) {
            executeSwapPowerUp(row, col);
        } else {
            if (status_label_) {
                status_label_->setText("No disk there! Click on a disk.");
            }
        }
        return;
    }

    //normal gameplay - drop disk in the column
    dropDisk(col);
}

//drop the disk down to the lowest available spot in the column
void ConnectBoard::dropDisk(int col)
{
    for(int row = rows_ - 1; row >= 0; row--) {
        if(board_[row][col]->getOwner() == 0) {
            board_[row][col]->setOwner(current_player_);
            QColor color = (current_player_ == 1) ? QColor(255, 0, 0) : QColor(255, 255, 0);
            board_[row][col]->setDiskColor(color);

            if(checkWin(row, col)) {
                game_over_ = true;
                turn_timer_->stop();
                emit roundOver(current_player_);
                return;
            }

            switchPlayer();
            return;
        }
    }
}


//check if current player won after placing a disk
bool ConnectBoard::checkWin(int row, int col)
{
    return checkDirection(row, col, 0, 1) ||   //horizontal
           checkDirection(row, col, 1, 0) ||   //vertical
           checkDirection(row, col, 1, 1) ||   //diagonal down-right
           checkDirection(row, col, 1, -1);    //diagonal down-left
}

bool ConnectBoard::checkDirection(int row, int col, int dRow, int dCol)
{
    int player = board_[row][col]->getOwner();
    int count = 1;

    //check in positive direction
    for(int i = 1; i < winning_disk_count_; i++) {
        int newRow = row + i * dRow;
        int newCol = col + i * dCol;
        if(newRow < 0 || newRow >= rows_ || newCol < 0 || newCol >= cols_) break;
        if(board_[newRow][newCol]->getOwner() != player) break;
        count++;
    }

    //check in negative direction
    for(int i = 1; i < winning_disk_count_; i++) {
        int newRow = row - i * dRow;
        int newCol = col - i * dCol;
        if(newRow < 0 || newRow >= rows_ || newCol < 0 || newCol >= cols_) break;
        if(board_[newRow][newCol]->getOwner() != player) break;
        count++;
    }

    return count >= winning_disk_count_;
}


void ConnectBoard::switchPlayer()
{
    current_player_ = (current_player_ == 1) ? 2 : 1;
    time_remaining_ = 7;
    startTurnTimer();

    Player* current = (current_player_ == 1) ? player1_ : player2_;
    if (current && status_label_) {
        status_label_->setText(QString("%1's Turn").arg(current->getName()));
    }
}

void ConnectBoard::startTurnTimer()
{
    time_remaining_ = 7;
    if (timer_label_) {
        timer_label_->setText(QString("Time: %1s").arg(time_remaining_));
    }
    turn_timer_->start(1000);  //update every second
}


//update the timer every second
void ConnectBoard::updateTimer()
{
    time_remaining_--;
    if (timer_label_) {
        timer_label_->setText(QString("Time: %1s").arg(time_remaining_));
    }

    if (time_remaining_ <= 0) {
        emit timeExpired();
        switchPlayer();  //switch to other player when time runs out
    }
}

void ConnectBoard::resetRound()
{
    game_over_ = false;
    current_player_ = 1;
    time_remaining_ = 7;
    clear_powerup_active_ = false;
    swap_powerup_active_ = false;

    //reset powerups for both players
    if (player1_) player1_->resetPowerUps();
    if (player2_) player2_->resetPowerUps();

    //clear all disks from the board
    for(int i = 0; i < rows_; i++) {
        for(int j = 0; j < cols_; j++) {
            board_[i][j]->setOwner(0);
            board_[i][j]->setDiskColor(QColor(255, 255, 255));
        }
    }

    startTurnTimer();
}


//powerup: activate clear row/column mode
void ConnectBoard::activateClearPowerUp(bool isRow)
{
    clear_powerup_active_ = true;
    clear_is_row_ = isRow;
    swap_powerup_active_ = false;

    if (status_label_) {
        QString msg = clear_is_row_ ? "Click any tile to clear its ROW" : "Click any tile to clear its COLUMN";
        status_label_->setText(msg);
    }
}

void ConnectBoard::executeClearPowerUp(int row, int col)
{
    Player* current = getCurrentPlayer();

    if (clear_is_row_) {
        //clear entire row
        for(int j = 0; j < cols_; j++) {
            board_[row][j]->setOwner(0);
            board_[row][j]->setDiskColor(QColor(255, 255, 255));
        }
    } else {
        //clear entire column
        for(int i = 0; i < rows_; i++) {
            board_[i][col]->setOwner(0);
            board_[i][col]->setDiskColor(QColor(255, 255, 255));
        }
    }

    clear_powerup_active_ = false;

    //mark powerup as used for current player only
    if (current) {
        current->setClearRowColAvail(false);
    }

    if (current && status_label_) {
        status_label_->setText(QString("%1's Turn").arg(current->getName()));
    }
}

//powerup: activate swap disk mode
void ConnectBoard::activateSwapPowerUp()
{
    swap_powerup_active_ = true;
    clear_powerup_active_ = false;

    if (status_label_) {
        status_label_->setText("Click any opponent disk to swap its color");
    }
}

void ConnectBoard::executeSwapPowerUp(int row, int col)
{
    Player* current = getCurrentPlayer();

    int owner = board_[row][col]->getOwner();
    if (owner == 0) return;

    int newOwner = (owner == 1) ? 2 : 1;
    board_[row][col]->setOwner(newOwner);
    QColor color = (newOwner == 1) ? QColor(255, 0, 0) : QColor(255, 255, 0);
    board_[row][col]->setDiskColor(color);

    swap_powerup_active_ = false;

    //mark powerup as used for current player only
    if (current) {
        current->setReplOppColorAvail(false);
    }

    if (current && status_label_) {
        status_label_->setText(QString("%1's Turn").arg(current->getName()));
    }
}
