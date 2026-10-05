#include "changeaudiodialog.h"
#include "ui_changeaudiodialog.h"
#include<QFileDialog>


ChangeAudioDialog::ChangeAudioDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::ChangeAudioDialog)
{
    ui->setupUi(this);
}

ChangeAudioDialog::~ChangeAudioDialog()
{
    delete ui;
}

void ChangeAudioDialog::on_cancelbtn_clicked()
{
    reject();
}

void ChangeAudioDialog::on_radioButton1_clicked()
{
    audio_=":/Alarm.wav";
    accept();
}

void ChangeAudioDialog::on_radioButton_2_clicked()
{
    audio_=":/Alarm2.wav";
    accept();
}

void ChangeAudioDialog::on_radioButton_3_clicked()
{
    audio_=":/Alarm3.wav";
    accept();
}

void ChangeAudioDialog::on_other_clicked()
{
    audio_=
            QFileDialog::getOpenFileName(this,
                                 "Busca y elije un audio",
                                 QString(),"*.wav");
    accept();
}
