#include "tile.h"

Tile::Tile(const int x, const int y, const int scene_width)
    :background_color_(QColor(0, 0, 255)),
    disk_color_(QColor(255, 255, 255)),
    scene_width_(scene_width)
{}

QRectF Tile::boundingRect() const
{
    return QRectF(x_, y_, scene_width_, scene_width_);
}

QPainterPath Tile::shape() const
{
    QPainterPath path;
    //path.addEllipse(x_, y_, width_, width_);
    return path;
}

