#include "myfiles.h"

#include <QFile>
#include <QDebug>


QString MyFiles::getAudiofilename() const
{
    return audiofilename;
}

void MyFiles::setAudiofilename(const QString &newAudiofilename)
{
    audiofilename = newAudiofilename;
}

QString MyFiles::getFilename() const
{
    return filename;
}

void MyFiles::setFilename(const QString &newFilename)
{
    filename = newFilename;
}

void MyFiles::setMinutes(int newMinutes)
{
    minutes = newMinutes;
}

void MyFiles::setAudio(const QString &newAudio)
{
    audio = newAudio;
}

int MyFiles::getMinutes() const
{
    return minutes;
}

QString MyFiles::getAudio() const
{
    return audio;
}



int MyFiles::getSeconds() const
{
    return seconds;
}

void MyFiles::setSeconds(int newSeconds)
{
    seconds = newSeconds;
}

void MyFiles::openFile(bool audio_)
{
    qDebug() << "MyFiles::openFile();";
    qDebug() << "audio_:"<< audio_ <<
        "audiofilename:" << audiofilename <<
        "filename:"<< filename;

    QFile f1(audio_? audiofilename : filename);
    if (f1.open(QIODevice::Text | QIODevice::ReadOnly))
    {
        const
        QByteArray content = f1.readAll();
#ifndef QUIT_DEBUG
        qDebug()<< content << "es el array leido";
#endif
        if (audio_ == false){
            QList<QByteArray> a =
                content.split('\n');
            minutes = a[0].toInt();
            if (a.size() == 0x2)
                seconds = a[1].toInt();
        }
        else
        {
            audio = content.toStdString().c_str();
        }
        f1.close();
    }
}

void MyFiles::saveFile(bool audio_)
{
    qDebug() << "MyFiles::saveFile();";
    qDebug() << "audio_:"<< audio_ <<
        "audiofilename:" << audiofilename <<
        "filename:"<< filename;

    QFile f1(audio_ ? audiofilename : filename);
    if (f1.open(QIODevice::Text | QIODevice::WriteOnly))
    {        
        QByteArray content(
            QByteArray(
                audio_==false?
                    QString::number(minutes).toStdString().c_str() :
                    audio.toStdString().c_str()));
        if (!audio_)
        {
            content.append("\n");
            content.append(QString::number(seconds));
        }

#ifndef QUIT_DEBUG
        qDebug() << content <<"es el array a salvar";
#endif
        f1.write(content);
        f1.flush();
        f1.close();
    }
}
