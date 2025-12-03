#ifndef ENTERDISKCOUNTDIALOG_H
#define ENTERDISKCOUNTDIALOG_H

#include <QDialog>

namespace Ui {
class EnterDiskCountDialog;
}

class EnterDiskCountDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EnterDiskCountDialog(QWidget *parent = nullptr);
    ~EnterDiskCountDialog();

    int get_number_of_disks_to_win() const {return winning_disk_count_;};

private slots:

    //void on_winningDiskCountSpinBox_textChanged(const QString &arg1);

    //void on_pushButton_clicked();

    void on_diskCountPushButton_clicked();

signals:
    void signal_diskCountPushButton_clicked(int winning_disk_count);

private:
    Ui::EnterDiskCountDialog *ui;

    int winning_disk_count_;
};

#endif // ENTERDISKCOUNTDIALOG_H
