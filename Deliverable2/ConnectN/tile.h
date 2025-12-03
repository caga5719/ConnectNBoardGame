#ifndef TILE_H
#define TILE_H

#include <QObject>
#include <QGraphicsItem>

class Tile : public QObject, public QGraphicsItem
{
    Q_OBJECT
public:
    Tile(const int x, const int y, const int scene_width);

    QRectF boundingRect() const override;

    QPainterPath shape() const override;

signals:

private:
    int x_;
    int y_;
    int scene_width_;

    QColor background_color_;
    QColor disk_color_;
};
#endif // TILE_H
