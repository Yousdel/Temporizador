#ifndef MYFILES_H
#define MYFILES_H

#include <QString>


class MyFiles
{
private:
    QString filename, audiofilename, audio;
    int minutes = 0, seconds = 0;

public:
    void openFile(bool audio=false);
    void saveFile(bool audio=false);
    QString getAudiofilename() const;
    void setAudiofilename(const QString &newAudiofilename);
    QString getFilename() const;
    void setFilename(const QString &newFilename);
    void setMinutes(int newMinutes);
    void setAudio(const QString &newAudio);
    int getMinutes() const;
    QString getAudio() const;
    int getSeconds() const;
    void setSeconds(int newSeconds);
};

#endif // MYFILES_H
