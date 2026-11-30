#include "changeaudiowidget.h"
#include "ui_changeaudiowidget.h"

#include <QFileDialog>


ChangeAudioWidget::ChangeAudioWidget(QWidget *parent)
    : QWidget(parent, Qt::Window)
    , ui(new Ui::ChangeAudioWidget)
{
    ui->setupUi(this);

    connect(ui->cancelbtn, &QPushButton::clicked, this, &ChangeAudioWidget::on_cancelbtn_clicked);
    connect(ui->radioButton1, &QRadioButton::clicked, this, &ChangeAudioWidget::on_radioButton1_clicked);
    connect(ui->radioButton_2, &QRadioButton::clicked, this, &ChangeAudioWidget::on_radioButton_2_clicked);
    connect(ui->radioButton_3, &QRadioButton::clicked, this, &ChangeAudioWidget::on_radioButton_3_clicked);
    connect(ui->other, &QRadioButton::clicked, this, &ChangeAudioWidget::on_other_clicked);

    setWindowTitle(tr("Cambiar Audio"));
    ui->pathLabel->hide();
}

ChangeAudioWidget::~ChangeAudioWidget()
{
    delete ui;
}

void ChangeAudioWidget::on_cancelbtn_clicked()
{
    reject();
}

void ChangeAudioWidget::on_radioButton1_clicked()
{
    audio_=":/Alarm.wav";
    accept();
}

void ChangeAudioWidget::on_radioButton_2_clicked()
{
    audio_=":/Alarm2.wav";
    accept();
}

void ChangeAudioWidget::on_radioButton_3_clicked()
{
    audio_=":/Alarm3.wav";
    accept();
}

void ChangeAudioWidget::on_other_clicked()
{
    audio_=
        QFileDialog::getOpenFileName(this,
                                     "Busca y elije un audio",
                                     QString(),"*.wav");
    if (audio_.isEmpty()) return;
    accept();
}

void ChangeAudioWidget::setAudio(const QString &newAudio)
{
    audio_ = newAudio;
    if (audio_.contains(":/Alarm.wav")){
        ui->radioButton1->setChecked(true);
    } else
    if (audio_.contains(":/Alarm2.wav")){
        ui->radioButton_2->setChecked(true);
    } else
    if (audio_.contains(":/Alarm3.wav")){
        ui->radioButton_3->setChecked(true);
    } else {
        // mostrar el  audio en label
        ui->pathLabel->setText(audio_);
        ui->pathLabel->show();
        ui->other->setChecked(true);
    }
}

