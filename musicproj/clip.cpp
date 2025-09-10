#include "clip.h"
#include "mainwindow.h"
#include "ui_clip.h"

clip::clip(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::clip)
{
    ui->setupUi(this);

    ui->startTimeInput->setInputMask("99:99");
    ui->endTimeInput->setInputMask("99:99");
    ui->timeLabel->setText(timeText);

    timer1 = new QTimer();
    // 定时为1s
    timer1->setInterval(1000);
    connect(timer1, SIGNAL(timeout()), this, SLOT(setSliderValue()));

    clipProcess = new QProcess(this);
    clipCmdCode = {};

    clipTimeListModel = new QStringListModel(this);

    output = new QAudioOutput(this);

    musicPlayer = new QMediaPlayer;
    musicPlayer->setAudioOutput(output);
    musicPlayer->setSource(QUrl::fromLocalFile(fileUrl));

    // QMediaPlayer在刚setSource后立即获取可能返回0
    // 检测durationChanged正确获取duration值
    connect(musicPlayer, &QMediaPlayer::durationChanged, this, &clip::getDuration);

    connect(ui->playProgressSlider, &QSlider::sliderMoved,    this, &clip::slider_progress_moved);
    connect(ui->playProgressSlider, &QSlider::sliderReleased, this, &clip::slider_progress_released);

}

clip::~clip()
{
    delete ui;
}

/*
void clip::on_playProgressSlider_sliderMoved(int position)
{

    //根据进度条调整媒体开始帧数
    musicPlayer->setPosition(position);

    int secs=position/1000;
    int mins=secs/60;
    secs=secs%60;

    //currenttime->setText(QString::asprintf("%02d:%02d",mins,secs));
}
*/

void clip::slider_progress_moved()
{
    //暂时停止计时器，在用户拖动过程中不修改slider的值
    timer1->stop();

    //int pos = ui->playProgressSlider->value()*musicPlayer->duration()/100;
    int pos = ui->playProgressSlider->value()*1000;

    musicPlayer->setPosition(pos);

    qInfo() << QString("to positions %1").arg(pos);

    curtSecs = musicPlayer->position()/1000;
    curtMins = curtSecs/60;
    curtSecs = curtSecs%60;

    timeText = QString("原始音频 %1:%2 / %3:%4").arg(curtMins).arg(curtSecs).arg(fullMins).arg(fullSecs);
    ui->timeLabel->setText(timeText);

}

void clip::slider_progress_released()
{
    //用户释放滑块后，重启定时器
    timer1->start();
}

void clip::setSliderValue(){

    //ui->playProgressSlider->setValue(musicPlayer->position()*100/musicPlayer->duration());
    ui->playProgressSlider->setValue(musicPlayer->position()/1000);

    curtSecs = musicPlayer->position()/1000;
    curtMins = curtSecs/60;
    curtSecs = curtSecs%60;

    timeText = QString("原始音频 %1:%2 / %3:%4").arg(curtMins).arg(curtSecs).arg(fullMins).arg(fullSecs);
    ui->timeLabel->setText(timeText);

}

void clip::on_playBtn_clicked(bool checked)
{
    // 播放音乐
    musicPlayer->play();

}

void clip::getDuration(){

    fullSecs = musicPlayer->duration()/1000;
    fullMins = fullSecs/60;

    ui->playProgressSlider->setMaximum(fullSecs);

    qInfo() << ui->playProgressSlider->maximum();

    fullSecs = fullSecs%60;

    timeText = QString("原始音频 0:00 / %1:%2").arg(fullMins).arg(fullSecs);

    qInfo() << QString("duration: %1").arg(musicPlayer->duration());

    ui->timeLabel->setText(timeText);

}

void clip::on_pauseBtn_clicked(bool checked)
{

    musicPlayer->pause();

}

/*
// slider拖动播放
void clip::on_playProgressSlider_sliderReleased()
{
    musicPlayer->pause();

    int pos = ui->playProgressSlider->value()*musicPlayer->duration()/100;

    musicPlayer->setPosition(pos);

    musicPlayer->play();

}
*/



void clip::on_addBtn_clicked()
{

    // 获取输入内容
    startTime = ui->startTimeInput->text();
    endTime   = ui->endTimeInput->text();

    // 正则表达式检测输入内容是否符合时间格式
    QRegularExpression timePattern(R"(^([0-5][0-9]):([0-5][0-9])$)");

    if (timePattern.match(startTime).hasMatch() && timePattern.match(endTime).hasMatch()) {
        QStringList parts = endTime.split(':');
        int minutes = parts[0].toInt();
        int seconds = parts[1].toInt();

        // 计算总秒数
        int totalSeconds = minutes * 60 + seconds;

        if (totalSeconds > fullSecs+fullMins*60){

            QMessageBox::warning(this, "检查结果", "输入时长过长");

        }else {

            // 将输入的开始结束时间存储在数组中
            clipTimeVector.push_back({startTime, endTime});

            QString formattedString = QString("片段%1:开始时间为%2,结束时间为%3")
                                          .arg(clipTimeVector.length())
                                          .arg(startTime)
                                          .arg(endTime);

            addList.push_back(formattedString);

            clipTimeListModel->setStringList(addList);

            ui->clipTimeList->setModel(clipTimeListModel);

        }

    } else {

        QMessageBox::warning(this, "检查结果", "输入的时间格式不正确！");

    }
}

void clip::getClipCode(){

    for (int i = 0; i < clipTimeVector.length(); i++){

        QStringList startParts = clipTimeVector[i][0].split(':');
        QStringList endParts   = clipTimeVector[i][1].split(':');

        // 计算总秒数
        int startSeconds = startParts[0].toInt() * 60 + startParts[1].toInt();

        int endSeconds   = endParts[0].toInt() * 60 + endParts[1].toInt();

        clipCode += QString("[0]atrim=start=%1:end=%2[a%3];")
                        .arg(startSeconds)
                        .arg(endSeconds)
                        .arg(i);
    }

    for (int i = 0; i < clipTimeVector.length(); i++){

        clipCode += QString("[a%1]").arg(i);

    }

    clipCode += QString("concat=n=%1:v=0:a=1").arg(clipTimeVector.length());

}

void clip::on_saveBtn_clicked()
{
    saveFormat = ui->saveFormatBox->currentText();

    if(saveFormat=="mp3"||saveFormat=="wav"||saveFormat=="m4a"||saveFormat=="aac"){

        //先把原先的音频文件复制一遍，避免干扰源文件
        QFile input(fileUrl);

        if(!input.open(QIODevice::ReadOnly)){
            qDebug()<<"不能打开原来的音频文件";
            return ;
        }

        QTemporaryFile tempFile("tempClip."+saveFormat);

        if(!tempFile.open()){
            qDebug()<<"不能开启临时文件";
            return ;
        }
        tempFile.close();

        QByteArray audioData = input.readAll();
        input.close();
        tempFile.open();
        tempFile.write(audioData);

        if(!tempFile.flush()){
            return ;
        }
        tempFile.close();

        savePath =QFileDialog::getSaveFileName(this,"选择保存的位置","C:/Users/86188/Music/output.mp3","mp3(.MP3)");

        clip::getClipCode();

        clipCmdCode << "-i" << tempFile.fileName() << "-filter_complex" << clipCode << savePath;

        clipProcess->start("ffmpeg",clipCmdCode);

        qDebug()<<"1";

        if(!clipProcess->waitForStarted()){

            QMessageBox::warning(this,"警告","保存失败");

            qDebug()<<clipProcess->error();
            return ;

        }
        else {
            clipProcess->waitForFinished();

            //检查ffmpeg命令行指令是否成功执行
            if(clipProcess->exitCode()==0){

                qDebug()<<"音频剪辑成功！";
                //进程解除，删除临时文件避免内存泄露
                QMessageBox::information(this,"恭喜","导出成功");

                clipProcess->close();
                tempFile.remove();

            }
            else {
                return ;
            }
        }
    }
    else {
        QMessageBox::warning(this,"警告","请先选择保存格式");
    }

}

void clip::on_pushButton_clicked()
{
    musicPlayer->play();
}

/*
void clip::on_previewButton_clicked()
{
    QFile input(fileUrl);

    if(!input.open(QIODevice::ReadOnly)){
        qDebug()<<"不能打开原来的音频文件";
        return ;
    }

    QTemporaryFile tempFile("trailer.mp3");

    if(!tempFile.open()){
        qDebug()<<"不能开启临时文件";
        return ;
    }
    tempFile.close();

    clip::getClipCode();

    clipCmdCode << "-i" << input.fileName() << "-filter_complex" << clipCode << tempFile.fileName();

    clipProcess->start("ffmpeg",clipCmdCode);

    if(!clipProcess->waitForStarted()){

        QMessageBox::warning(this,"警告","预览失败");

        qDebug()<<clipProcess->error();

        return ;

    }
    else {
        clipProcess->waitForFinished();

        //检查ffmpeg命令行指令是否成功执行
        if(clipProcess->exitCode()==0){

            qDebug()<<"音频剪辑成功！";

            trailer_ui = new trailer(this);
            trailer_ui->open();

        }
        else {
            return ;
        }
    }
}
*/
