#include "timedisplaylabel.h"

#include <QHBoxLayout>

TimeDisplayLabel::TimeDisplayLabel(QWidget *parent) :
    ITimeDisplayWidget(parent)
{
    QHBoxLayout * l = new QHBoxLayout(this);
    lab = new QLabel(this);
    lab->setFont(QFont("Calibri", 12));
    l->addWidget(lab);
}

void TimeDisplayLabel::initialize()
{
    lab->setText("-");
}

void TimeDisplayLabel::showNextTime()
{
    const int secs = getSecs();

    lab->setText(
        tr("Faltan %1 minutos  y \n"
                   " %2 segundos").arg(
                QString::number((int)secs/60),
                QString::number(secs%60)));
}

void TimeDisplayLabel::showStoppedMessage()
{
    lab->setText(tr("Detenido"));
}

void TimeDisplayLabel::showTimeCompletedMessage()
{
    lab->setText(tr("Tiempo Cumplido"));
}
