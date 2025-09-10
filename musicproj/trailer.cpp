#include "trailer.h"
#include "ui_trailer.h"

trailer::trailer(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::trailer)
{
    ui->setupUi(this);
}

trailer::~trailer()
{
    delete ui;
}
