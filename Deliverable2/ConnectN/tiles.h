#ifndef TILES_H
#define TILES_H

#include <QWidget>
#include <QPainter>
#include <QDebug>
#include <QGraphicsItem>

class Tiles : public QWidget
{
    Q_OBJECT
public:
    explicit Tiles(QWidget *parent = nullptr);

signals:
};

#endif // TILES_H
