#ifndef COUNTINGSECONDS_H
#define COUNTINGSECONDS_H

#include "TimeDisplayWidget/itimedisplaywidget.h"
#include "soundplaying.h"

#include <QIcon>
#include <QLabel>
#include <QWidget>
#include <QDebug>

#include <TimeDisplayWidget/timedisplaylabel.h>
#include <TimeDisplayWidget/timedisplaylcdnumber.h>



class CountingSecondsWidget : public QWidget
{
    Q_OBJECT

private:
    QLabel *imageLabel = nullptr;
    ITimeDisplayWidget *timeDisplayWidget = nullptr;

public:
    explicit CountingSecondsWidget(int secs, QWidget *parent = nullptr);
    void start();
    void stop();

    void setSecs(int newSecs);

    QString getAudio(){
        return sound->getAudio();
    }
    void setAudio(const QString &audio)
    {
        sound->setAudio(audio);
    }

    ITimeDisplayWidget *getTimeDisplayWidget() const;
    void setTimeDisplayWidget(ITimeDisplayWidget *newTimeDisplayWidget);

    void updateWidget();

    void setView(int view) {
        qDebug() << "CountingSecondsWidget::setView("<<view<<");";
        switch (view) {
        case 0:
            setTimeDisplayWidget(
                new TimeDisplayLabel(this));
            updateWidget();
            break;
        case 1:
            setTimeDisplayWidget(
                new TimeDisplayLCDNumber(this));
            updateWidget();
            break;
        default:
            break;
        }
    }
private slots:
    void beginTheSecsCount();

    void
    playTheSound();

private:
    QTimer *t;
    int secs=0, imageNumber = 1;
    SoundPlaying *sound;

    void emitTimeCompletedSignal();

    bool signalTimeCompletedEmitted;

signals:
    void timeCompleted();
    void complete30SecsFinalTimeFinished();
};

#endif // COUNTINGSECONDS_H
