#include "tile.h"

Tile::Tile(const int x, const int y, const int scene_width, const int scene_height, int row, int col)
    : x_(x), y_(y), scene_width_(scene_width), scene_height_(scene_height),
    row_(row), col_(col), owner_(0), highlighted_(false),
    background_color_(QColor(0, 0, 255)),
    disk_color_(QColor(255, 255, 255))
{
    setAcceptHoverEvents(true);
}


//prototype pattern - create a copy of this tile with different position
Tile* Tile::clone(int x, int y, int row, int col) const
{
    Tile* cloned = new Tile(x, y, scene_width_, scene_height_, row, col);
    cloned->background_color_ = this->background_color_;
    cloned->disk_color_ = this->disk_color_;
    return cloned;
}

QRectF Tile::boundingRect() const
{
    return QRectF(x_, y_, scene_width_, scene_height_);
}

QPainterPath Tile::shape() const
{
    QPainterPath path;
    path.addRect(boundingRect());
    return path;
}


void Tile::paint(QPainter *painter, const QStyleOptionGraphicsItem *item, QWidget *widget)
{
    Q_UNUSED(widget);
    Q_UNUSED(item);

    QBrush b = painter->brush();

    //make the tile brighter when mouse hovers over it
    QColor bg = background_color_;
    if (highlighted_) {
        bg = bg.lighter(120);
    }

    painter->setBrush(QBrush(bg));
    painter->drawRect(boundingRect());
    painter->setBrush(QBrush(disk_color_));
    painter->drawEllipse(x_, y_, scene_width_, scene_height_);
    painter->setBrush(b);
}

void Tile::setDiskColor(QColor color)
{
    disk_color_ = color;
    update();  //redraw the tile
}


void Tile::setOwner(int player)
{
    owner_ = player;
}

void Tile::highlight(bool on)
{
    highlighted_ = on;
    update();
}

void Tile::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event);
    emit tileClicked(row_, col_);  //emit both row and column
}

void Tile::hoverEnterEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);
    highlight(true);
}


void Tile::hoverLeaveEvent(QGraphicsSceneHoverEvent *event)
{
    Q_UNUSED(event);
    highlight(false);
}
