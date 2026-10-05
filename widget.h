#ifndef WIDGET_H
#define WIDGET_H

#include "countingseconds.h"

#include <QWidget>
#include <QDir>


QT_BEGIN_NAMESPACE

class SoundPlaying;

namespace Ui { class Widget; }
QT_END_NAMESPACE


class TextFilesCrypt;

class Widget : public QWidget
{
    Q_OBJECT

private:
    QDir d1;
    TextFilesCrypt *f;
    QString filename, audiofilename;

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void on_spinBox_editingFinished();

    void on_pushButton_clicked();

    void showBeginButton();

    void on_about_pushButton_clicked();
    void on_changeAudioBtn_clicked();

    void showCompletedWindowTitle();
protected:
    virtual void closeEvent(QCloseEvent *event) override;

private:
    Ui::Widget *ui;

    CountingSecondsWidget *countingSecsWidget;

    void openFile(bool audio=false);
    void saveFile(bool audio=false);
};
#endif // WIDGET_H
