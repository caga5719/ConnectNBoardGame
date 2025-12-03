#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QScreen>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui_(new Ui::MainWindow)
    , ed_(new EnterDiskCountDialog())
{
    //to set mainWindow to center of the screen upon creation
    move(screen()->availableGeometry().center() - frameGeometry().center());

    ui_->setupUi(this);

    ed_->setModal(true);
    connect(ed_,&EnterDiskCountDialog::signal_diskCountPushButton_clicked,this, &MainWindow::WinningDiskCountSubmitted);
    ed_->exec();

    //creating view for the board
    board_view_ = ui_->connectNGraphicsView;

    //Create Scene for the board
    board_scene_ = new QGraphicsScene;

    //Create Board object for testing purposes---needs to be singleton so no more than 1 board can be created
    board_ = new ConnectBoard(board_scene_, board_view_);


}

MainWindow::~MainWindow()
{
    delete ui_;
}

void MainWindow::WinningDiskCountSubmitted(int winning_disk_count){
    winning_disk_count_ = winning_disk_count;
    qDebug()<<"Winning Disk Count is :"<<winning_disk_count_;
}
