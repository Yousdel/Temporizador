#ifndef CHANGEAUDIODIALOG_H
#define CHANGEAUDIODIALOG_H

#include <QDialog>

namespace Ui {
class ChangeAudioDialog;
}

class ChangeAudioDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ChangeAudioDialog(QWidget *parent = nullptr);
    ~ChangeAudioDialog();

    const QString &audio() const
    {
        return audio_;
    }

private slots:
    void on_cancelbtn_clicked();

    void on_radioButton1_clicked();

    void on_radioButton_2_clicked();

    void on_radioButton_3_clicked();

    void on_other_clicked();

private:
    Ui::ChangeAudioDialog *ui;
    QString audio_;
};

#endif // CHANGEAUDIODIALOG_H
