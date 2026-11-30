#include "timedisplaylcdnumber.h"

#include <QHBoxLayout>
#include <QDebug>

TimeDisplayLCDNumber::TimeDisplayLCDNumber(QWidget *parent) :
    ITimeDisplayWidget(parent)
{
    QHBoxLayout * l = new QHBoxLayout(this);
    lcdNumber = new QLCDNumber(this);
    lab = new QLabel(this);
    lab->hide();

    l->addWidget(lcdNumber);
    l->addWidget(lab);
}

void TimeDisplayLCDNumber::showMinus()
{
    lcdNumber->display("-");
}

void TimeDisplayLCDNumber::initialize()
{
    showMinus();
    lab->hide();
}

void TimeDisplayLCDNumber::showNextTime()
{
    const int secs = getSecs();

    const
    int m = (int)secs/60;
    const
    int s = secs % 60;
    QString str = QString("%1:%2").arg(m).arg(s);
    qDebug() << str;
    lcdNumber->display(str);
}

void TimeDisplayLCDNumber::showStoppedMessage()
{
    lab->setText("Detenido");
    lab->show();
    showMinus();
}

void TimeDisplayLCDNumber::showTimeCompletedMessage()
{
    lab->setText("Tiempo cumplido");
    lab->show();
    showMinus();
}
