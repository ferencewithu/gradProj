#include "mainwindow.h"
#include "ui_mainwindow.h"

QString fileUrl;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    fileUrl = "";
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_pushButton_input_clicked()
{
    // 导入文件类型，限定格式为mp3和wav文件
    // getOpenFileName返回值为文件的绝对路径
    fileUrl = QFileDialog::getOpenFileName(this,"选择音频文件",QDir::homePath(),"Audio files(*.mp3 *.wav)");

    if (fileUrl == ""){

        return ;

    }else{

        // 打开剪辑界面
        clip_ui = new clip(this);
        clip_ui->show();

    }
}
