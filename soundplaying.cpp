#include "soundplaying.h"



void SoundPlaying::setAudio(const QString &newAudio)
{
    audio = newAudio;
}

void SoundPlaying::stopTheSound()
{
    sound->stop();
}

QString SoundPlaying::getAudio() const
{
    return audio;
}

SoundPlaying::SoundPlaying(const QString &audio, QObject *parent)  : QObject(parent)
{
    sound = new QSound(audio.isEmpty()? ":/Alarm.wav" : audio, this);
}
