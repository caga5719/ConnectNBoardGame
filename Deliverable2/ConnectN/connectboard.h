#ifndef CONNECTBOARD_H
#define CONNECTBOARD_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QObject>
#include <QDebug>


class ConnectBoard : public QObject
{
    Q_OBJECT
public:
    explicit ConnectBoard(QGraphicsScene* board_scene, QGraphicsView* board_view);

signals:

private:

    QGraphicsScene* board_scene_;

    QGraphicsView* board_view_;

};

#endif // CONNECTBOARD_H
