/********************************************************************************
** Form generated from reading UI file 'trailer.ui'
**
** Created by: Qt User Interface Compiler version 6.10.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_TRAILER_H
#define UI_TRAILER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>

QT_BEGIN_NAMESPACE

class Ui_trailer
{
public:
    QPushButton *playBtn;
    QPushButton *pauseBtn;
    QSlider *playProgressSlider;
    QLabel *timeLabel;

    void setupUi(QDialog *trailer)
    {
        if (trailer->objectName().isEmpty())
            trailer->setObjectName("trailer");
        trailer->resize(345, 207);
        playBtn = new QPushButton(trailer);
        playBtn->setObjectName("playBtn");
        playBtn->setGeometry(QRect(80, 120, 80, 18));
        pauseBtn = new QPushButton(trailer);
        pauseBtn->setObjectName("pauseBtn");
        pauseBtn->setGeometry(QRect(190, 120, 80, 18));
        playProgressSlider = new QSlider(trailer);
        playProgressSlider->setObjectName("playProgressSlider");
        playProgressSlider->setGeometry(QRect(60, 90, 221, 16));
        playProgressSlider->setOrientation(Qt::Orientation::Horizontal);
        timeLabel = new QLabel(trailer);
        timeLabel->setObjectName("timeLabel");
        timeLabel->setGeometry(QRect(110, 70, 51, 16));

        retranslateUi(trailer);

        QMetaObject::connectSlotsByName(trailer);
    } // setupUi

    void retranslateUi(QDialog *trailer)
    {
        trailer->setWindowTitle(QCoreApplication::translate("trailer", "Dialog", nullptr));
        playBtn->setText(QCoreApplication::translate("trailer", "\346\222\255\346\224\276", nullptr));
        pauseBtn->setText(QCoreApplication::translate("trailer", "\346\232\202\345\201\234", nullptr));
        timeLabel->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class trailer: public Ui_trailer {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_TRAILER_H
