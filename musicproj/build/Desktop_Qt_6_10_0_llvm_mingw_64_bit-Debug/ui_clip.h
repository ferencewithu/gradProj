/********************************************************************************
** Form generated from reading UI file 'clip.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CLIP_H
#define UI_CLIP_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>

QT_BEGIN_NAMESPACE

class Ui_clip
{
public:
    QSlider *playProgressSlider;
    QPushButton *playBtn;
    QPushButton *pauseBtn;
    QPushButton *addBtn;
    QListView *clipTimeList;
    QLabel *label;
    QLabel *label_2;
    QLineEdit *startTimeInput;
    QLineEdit *endTimeInput;
    QPushButton *saveBtn;
    QComboBox *saveFormatBox;
    QLabel *label_3;
    QLabel *timeLabel;

    void setupUi(QDialog *clip)
    {
        if (clip->objectName().isEmpty())
            clip->setObjectName("clip");
        clip->resize(482, 349);
        playProgressSlider = new QSlider(clip);
        playProgressSlider->setObjectName("playProgressSlider");
        playProgressSlider->setGeometry(QRect(90, 70, 221, 16));
        playProgressSlider->setOrientation(Qt::Orientation::Horizontal);
        playBtn = new QPushButton(clip);
        playBtn->setObjectName("playBtn");
        playBtn->setGeometry(QRect(330, 50, 80, 18));
        pauseBtn = new QPushButton(clip);
        pauseBtn->setObjectName("pauseBtn");
        pauseBtn->setGeometry(QRect(330, 70, 80, 18));
        addBtn = new QPushButton(clip);
        addBtn->setObjectName("addBtn");
        addBtn->setGeometry(QRect(70, 210, 101, 18));
        clipTimeList = new QListView(clip);
        clipTimeList->setObjectName("clipTimeList");
        clipTimeList->setGeometry(QRect(220, 110, 191, 111));
        label = new QLabel(clip);
        label->setObjectName("label");
        label->setGeometry(QRect(60, 130, 51, 16));
        label_2 = new QLabel(clip);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(60, 170, 51, 16));
        startTimeInput = new QLineEdit(clip);
        startTimeInput->setObjectName("startTimeInput");
        startTimeInput->setGeometry(QRect(120, 130, 81, 20));
        endTimeInput = new QLineEdit(clip);
        endTimeInput->setObjectName("endTimeInput");
        endTimeInput->setGeometry(QRect(120, 170, 81, 20));
        saveBtn = new QPushButton(clip);
        saveBtn->setObjectName("saveBtn");
        saveBtn->setGeometry(QRect(270, 260, 80, 18));
        saveFormatBox = new QComboBox(clip);
        saveFormatBox->addItem(QString());
        saveFormatBox->addItem(QString());
        saveFormatBox->setObjectName("saveFormatBox");
        saveFormatBox->setGeometry(QRect(200, 260, 61, 22));
        label_3 = new QLabel(clip);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(120, 260, 81, 16));
        timeLabel = new QLabel(clip);
        timeLabel->setObjectName("timeLabel");
        timeLabel->setGeometry(QRect(150, 50, 151, 20));

        retranslateUi(clip);

        QMetaObject::connectSlotsByName(clip);
    } // setupUi

    void retranslateUi(QDialog *clip)
    {
        clip->setWindowTitle(QCoreApplication::translate("clip", "Dialog", nullptr));
        playBtn->setText(QCoreApplication::translate("clip", "\346\222\255\346\224\276", nullptr));
        pauseBtn->setText(QCoreApplication::translate("clip", "\346\232\202\345\201\234", nullptr));
        addBtn->setText(QCoreApplication::translate("clip", "\346\267\273\345\212\240\344\277\235\347\225\231\347\211\207\346\256\265", nullptr));
        label->setText(QCoreApplication::translate("clip", "\345\274\200\345\247\213\346\227\266\351\227\264", nullptr));
        label_2->setText(QCoreApplication::translate("clip", "\347\273\223\346\235\237\346\227\266\351\227\264", nullptr));
        saveBtn->setText(QCoreApplication::translate("clip", "\345\257\274\345\207\272", nullptr));
        saveFormatBox->setItemText(0, QCoreApplication::translate("clip", "mp3", nullptr));
        saveFormatBox->setItemText(1, QCoreApplication::translate("clip", "wav", nullptr));

        label_3->setText(QCoreApplication::translate("clip", "\351\200\211\346\213\251\345\257\274\345\207\272\346\240\274\345\274\217", nullptr));
        timeLabel->setText(QCoreApplication::translate("clip", "\345\216\237\345\247\213\351\237\263\351\242\221 1:03 / 2:50", nullptr));
    } // retranslateUi

};

namespace Ui {
    class clip: public Ui_clip {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CLIP_H
