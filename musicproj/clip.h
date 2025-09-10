#ifndef CLIP_H
#define CLIP_H

#include <QDialog>
#include <QDebug>
#include <QTimer>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QMessageBox>
#include <QStringListModel>
#include <QProcess>
#include <QTemporaryFile>

#include "trailer.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
#include <libavdevice/avdevice.h>
#include <libavformat/version.h>
#include <libavutil/time.h>
#include <libavutil/mathematics.h>
}

namespace Ui {
class clip;
}

class clip : public QDialog
{
    Q_OBJECT

public:
    explicit clip(QWidget *parent = nullptr);
    ~clip();

private slots:

    //void on_playProgressSlider_sliderMoved(int position);

    void setSliderValue();

    void on_playBtn_clicked(bool checked);

    void on_pauseBtn_clicked(bool checked);

    void getDuration();

    void getClipCode();

    void on_addBtn_clicked();

    void on_saveBtn_clicked();

    void on_pushButton_clicked();

    void slider_progress_moved();

    void slider_progress_released();

    //void on_previewButton_clicked();

private:
    Ui::clip *ui;

    QTimer *timer1;

    QMediaPlayer *musicPlayer;
    QAudioOutput *output;

    qint64 playTime  = 0;
    qint64 fullSecs  = 0;
    qint64 fullMins  = 0;
    qint64 curtSecs  = 0;
    qint64 curtMins  = 0;
    qint64 dur       = 0;
    qint64 sliderMax = 0;
    bool playStatus  = false;

    QVector<QVector<QString>> clipTimeVector = {};

    QString timeText =  "原始音频 0:00 / 0:00";
    QString startTime, endTime;
    QString saveFormat, savePath;
    QString clipCode;

    qint64 fullTimeSeconds;

    QStringList addList;
    QStringList clipCmdCode;

    QStringListModel *clipTimeListModel;

    QProcess *clipProcess;

    trailer *trailer_ui = nullptr;

};

#endif // CLIP_H
