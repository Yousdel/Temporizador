#ifndef SETTINGS_H
#define SETTINGS_H

#include "settingsfiles.h"

#include <QObject>

class Settings : public QObject
{
    Q_OBJECT
public:
    Settings(QObject *parent = nullptr);
    Settings(const Settings &s, QObject *parent = nullptr);

    QString audio() const;
    void setAudio(const QString &newAudio);

    bool operator == (const Settings s){
        return m_audio == s.m_audio;
    }

    Settings &operator =(const Settings &s) {
        m_audio = s.m_audio;
        return (*this);
    }

    int view() const;
    void setView(int newView);

    void saveToFile(){
        SettingsFiles f(this);
        f.setAudio(m_audio);
        f.setView(m_view);
        f.saveToFile();
    }

    void readFromFile(){
        SettingsFiles f(this);
        f.readFromFile();
        m_audio = f.audio();
        m_view = f.view();
    }

private:
    QString m_audio;
    int m_view=1;

signals:
};

#endif // SETTINGS_H
