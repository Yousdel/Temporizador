#include "settingsfiles.h"



QString SettingsFiles::audio() const
{
    return m_audio;
}

int SettingsFiles::view() const
{
    return m_view;
}

void SettingsFiles::setAudio(const QString &newAudio)
{
    m_audio = newAudio;
}

void SettingsFiles::setView(int newView)
{
    m_view = newView;
}

void SettingsFiles::setPath(const QString &newPath)
{
    m_path = newPath;
}
