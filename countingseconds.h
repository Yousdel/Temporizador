#ifndef COUNTINGSECONDS_H
#define COUNTINGSECONDS_H

#include "soundplaying.h"

#include <QIcon>
#include <QLabel>
#include <QWidget>



class CountingSecondsWidget : public QWidget
{
    Q_OBJECT

private:
    QLabel *secondsLabel, *imageLabel;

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
