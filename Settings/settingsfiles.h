#ifndef SETTINGSFILES_H
#define SETTINGSFILES_H

#include <QObject>
#include <QDebug>
#include <QDataStream>
#include <QFile>
#include <QDir>


class SettingsFiles : public QObject
{
    Q_OBJECT
public:
    explicit SettingsFiles(QObject *parent = nullptr)
        : QObject{parent}
    {
        m_path= QDir::homePath()+ "/tempoSettings/settings.txt";
        qDebug() << "SettingsFiles ctor:";
    }
    void saveToFile(){
        QFile f;
        f.setFileName(m_path);
        f.open(QIODevice::WriteOnly);
        if (!f.isOpen()){
            qWarning() << "   saveToFile(); Error:" << f.errorString();
            return;
        }
        QDataStream ds;
        ds.setDevice(&f);
        ds.setVersion(QDataStream::Qt_5_15);
        ds << m_audio << m_view;
        qDebug() << "   saveToFile(); Listo ....";
        f.flush();
        f.close();
    }

    void readFromFile(){
        QFile f;
        f.setFileName(m_path);
        f.open(QIODevice::ReadOnly);
        if (!f.isOpen()){
            qWarning() << "   readFromFile(); Error:" << f.errorString();
            return;
        }
        QDataStream ds;
        ds.setDevice(&f);
        ds.setVersion(QDataStream::Qt_5_15);
        ds >> m_audio >> m_view;
        qDebug() << "   readFromFile(); Listo ....";
        f.close();
    }
    // getters and setters ----------------------------
    QString audio() const;
    int view() const;
    void setAudio(const QString &newAudio);
    void setView(int newView);
    void setPath(const QString &newPath);

private:
    QString m_audio, m_path;
    int m_view=1;

signals:
};

#endif // SETTINGSFILES_H
