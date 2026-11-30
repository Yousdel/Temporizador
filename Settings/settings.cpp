#include "settings.h"

Settings::Settings(QObject *parent)
    : QObject{parent}{}

Settings::Settings(const Settings &s, QObject *parent)
    : QObject{parent}
{
    operator =(s);
}

QString Settings::audio() const
{
    return m_audio;
}

void Settings::setAudio(const QString &newAudio)
{
    m_audio = newAudio;
}

int Settings::view() const
{
    return m_view;
}

void Settings::setView(int newView)
{
    m_view = newView;
}
