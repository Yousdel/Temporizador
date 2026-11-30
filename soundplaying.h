#ifndef SOUNDPLAYING_H
#define SOUNDPLAYING_H


#include <QSound>


class SoundPlaying : public QObject
{

private:
    QSound *sound;
    QString audio;


public:
    explicit SoundPlaying(const QString &audio = {}, QObject *parent = nullptr);

    void playTheSound(){
        sound->play(audio.isEmpty()? ":/Alarm.wav" : audio);
    }

    void setAudio(const QString &newAudio);
    void stopTheSound();
    QString getAudio() const;
};

#endif // SOUNDPLAYING_H
