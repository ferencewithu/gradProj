#ifndef TRAILER_H
#define TRAILER_H

#include <QDialog>

namespace Ui {
class trailer;
}

class trailer : public QDialog
{
    Q_OBJECT

public:
    explicit trailer(QWidget *parent = nullptr);
    ~trailer();

private:
    Ui::trailer *ui;
};

#endif // TRAILER_H
