#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>
#include <QDir>
#include <QMediaPlayer>

#include "clip.h"

extern QString fileUrl;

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
    void on_pushButton_input_clicked();

private:
    Ui::MainWindow *ui;

    clip *clip_ui = nullptr;

};


#endif // MAINWINDOW_H
