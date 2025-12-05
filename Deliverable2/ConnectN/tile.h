#ifndef TILE_H
#define TILE_H

#include <QObject>
#include <QGraphicsItem>
#include <QPainter>
#include <QColor>
#include <QGraphicsSceneMouseEvent>

class Tile : public QObject, public QGraphicsItem {
    Q_OBJECT
    Q_INTERFACES(QGraphicsItem)

public:
    Tile(const int x, const int y, const int scene_width, const int scene_height, int row, int col);

    //prototype pattern - clone method
    Tile* clone(int x, int y, int row, int col) const;

    QRectF boundingRect() const override;
    QPainterPath shape() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *item, QWidget *widget) override;

    void setDiskColor(QColor color);
    void setOwner(int player);
    int getOwner() const { return owner_; }
    int getRow() const { return row_; }
    int getCol() const { return col_; }
    void highlight(bool on);


signals:
    void tileClicked(int row, int col);  //emit both row and col

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent *event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent *event) override;

private:
    int x_, y_;
    int scene_width_, scene_height_;
    int row_, col_;
    int owner_;  //which player owns this tile (0=empty, 1=p1, 2=p2)
    bool highlighted_;
    QColor background_color_;
    QColor disk_color_;
};

#endif // TILE_H
