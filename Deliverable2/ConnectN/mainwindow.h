#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include "enterdiskcountdialog.h"
#include "connectboard.h"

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
    void WinningDiskCountSubmitted(int winning_disk_count);

private:
    Ui::MainWindow* ui_;

    EnterDiskCountDialog* ed_;

    ConnectBoard* board_;

    QGraphicsView* board_view_;

    QGraphicsScene* board_scene_;

    int winning_disk_count_;

    int scene_x_;
    int scene_y_;

};
#endif // MAINWINDOW_H
