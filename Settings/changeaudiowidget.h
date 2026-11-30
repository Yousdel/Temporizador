#ifndef CHANGEAUDIOWIDGET_H
#define CHANGEAUDIOWIDGET_H

#include <QWidget>

namespace Ui {
class ChangeAudioWidget;
}

class ChangeAudioWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChangeAudioWidget(QWidget *parent = nullptr);
    ~ChangeAudioWidget();

private:
    Ui::ChangeAudioWidget *ui;

public:
    const QString &audio() const
    {
        return audio_;
    }

    void setAudio(const QString &newAudio);

private slots:
    void on_cancelbtn_clicked();

    void on_radioButton1_clicked();

    void on_radioButton_2_clicked();

    void on_radioButton_3_clicked();

    void on_other_clicked();

private:
    QString audio_;

    void accept(){
        emit widgetAccepted();
        close();
    }
    void reject(){
        close();
    }

signals:
    void widgetAccepted();

};

#endif // CHANGEAUDIOWIDGET_H
