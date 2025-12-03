#include "enterdiskcountdialog.h"
#include "ui_enterdiskcountdialog.h"

EnterDiskCountDialog::EnterDiskCountDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::EnterDiskCountDialog)
{
    ui->setupUi(this);
}

EnterDiskCountDialog::~EnterDiskCountDialog()
{
    delete ui;
}

void EnterDiskCountDialog::on_diskCountPushButton_clicked()
{
    winning_disk_count_ = ui->winningDiskCountSpinBox->value();
    emit signal_diskCountPushButton_clicked(winning_disk_count_);

    this->close();
}

