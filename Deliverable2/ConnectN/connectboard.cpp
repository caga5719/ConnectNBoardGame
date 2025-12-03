#include "connectboard.h"

ConnectBoard::ConnectBoard(QGraphicsScene *board_scene, QGraphicsView *board_view)
    : board_scene_{board_scene},
    board_view_{board_view}
{
    board_view_->setBackgroundBrush(QBrush(QColor(50,255,0)));

    board_view_->setScene(board_scene_);

    //Setting Scene qRect to the exact size of the board_view_ Qrect to remove scrollbars
    board_view_->setSceneRect(0,0, board_view_->contentsRect().width(), board_view_->contentsRect().height());

    qDebug()<<"Hello World from the Connect Board!";
    qDebug()<<"scene_x_: "<<board_view_->x()<<" scene_y_: "<<board_view->y();
}
