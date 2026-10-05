#include "countingseconds.h"

#include "soundplaying.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QDebug>


CountingSecondsWidget::CountingSecondsWidget(int secs, QWidget *parent)
    : QWidget{parent}
{
    this->secs = secs;
    sound = new SoundPlaying();

    secondsLabel = new QLabel("-", this);
    imageLabel = new QLabel(this);
    QHBoxLayout *l= new QHBoxLayout(this);
    l->addStretch(1);
    l->addWidget(secondsLabel);
    l->addWidget(imageLabel);
    l->addStretch(1);

    t=new QTimer;
    connect(t, &QTimer::timeout,
            this, &CountingSecondsWidget::beginTheSecsCount);
}

void CountingSecondsWidget::start()
{
    t->start(1000);
}

void CountingSecondsWidget::stop()
{
    t->stop();
    imageLabel->setPixmap(QPixmap());
    secondsLabel->setText(tr("Detenido"));
    sound->stopTheSound();
    signalTimeCompletedEmitted = false;
    emit complete30SecsFinalTimeFinished();
}

void CountingSecondsWidget::emitTimeCompletedSignal()
{
    // asegurarme de que se emita 1 sola vez
    if (!signalTimeCompletedEmitted)
        emit timeCompleted();
    signalTimeCompletedEmitted = true;
}

void CountingSecondsWidget::beginTheSecsCount()
{
    qDebug() << "signalTimeCompletedEmitted:"<< signalTimeCompletedEmitted;
    if (!signalTimeCompletedEmitted){
        secondsLabel->setText(
            QString(tr("Faltan %1 minutos  y \n"
                   " %2 segundos")).arg(
                QString::number((int)secs/60)).arg(
                QString::number(secs%60)));
        qDebug() << "secs:"<< secs ;
        --secs;
        if (secs <= 0x0)
        {
            secs=0;
            playTheSound();
            secondsLabel->setText(tr("Tiempo Cumplido"));
            emitTimeCompletedSignal();
        }
    } else {
        playTheSound();
    }
}

void CountingSecondsWidget::playTheSound()
{
    ++secs;
    qDebug() << "playTheSound(); secs:" << secs;
    if (secs % 0x2 == 0x1)
        sound->playTheSound();
    //----------------seleccion de la img a mostrar
    imageLabel->setText("");
    imageLabel->setPixmap(
        QIcon(
            QString(":/images/icon%1.ico").
            arg(imageNumber <= 0x3?
                    QString::number(imageNumber):"")
            ).pixmap(40, 40));
    ++imageNumber;
    if (imageNumber > 0x4) {
        imageNumber = 1;
    }

    // dura 30 segundos el audio  si no es interrumpido por el usuario con stop():
    if (secs == 0x1e /*30*/)
    {
        qDebug() << "como secs == 30, hago stop();";
        stop();
    }
}

void CountingSecondsWidget::setSecs(int newSecs)
{
    secs = newSecs;
}
