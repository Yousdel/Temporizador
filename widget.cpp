#include "widget.h"
#include "ui_widget.h"

#include "myfiles.h"

#include <QCloseEvent>
#include <QDebug>
//app
#include "EncryptDecryptTextFiles/AboutWidget/aboutwidget.h"
#include "EncryptDecryptTextFiles/YouCrypt/textfilescrypt.h"
#include "changeaudiodialog.h"
#include "soundplaying.h"

void Widget::showCompletedWindowTitle(){
    setWindowTitle(tr("Tiempo Completado"));
}

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    countingSecsWidget = new CountingSecondsWidget(0, this);

    connect(countingSecsWidget, &CountingSecondsWidget::timeCompleted,
            this, &Widget::showCompletedWindowTitle);
    connect(countingSecsWidget, &CountingSecondsWidget::complete30SecsFinalTimeFinished,
            this, &Widget::showBeginButton);

    d1.setPath(QDir::homePath() + "/tempoSettings/");
#ifndef QUIT_DEBUG
    qDebug() << "d1.path:" << d1.path();
#endif
    d1.mkdir(d1.path());
    filename = d1.path()+"/tempo_settings.txt";
    audiofilename = d1.path()+"/audio.txt";

    f = new TextFilesCrypt(32,-12,5);
    f->decrypt(filename, filename);
    openFile();
    f->encrypt(filename, filename);

    f=new TextFilesCrypt(22,-10,7);
    f->decrypt(audiofilename, audiofilename);
    openFile(true);
    f->encrypt(audiofilename, audiofilename);

    setWindowTitle(tr("Temporizador"));
    setFont(QFont("Calibri",14));
    setStyleSheet("QWidget{"
                  "color:white;"
                  "background-color:darkblue;}");
    setMaximumSize(390,200);
    setMinimumSize(390,200);

    ui->horizontalLayout_2->addWidget(countingSecsWidget);
}

Widget::~Widget()
{
    delete ui;
}


void
Widget::on_spinBox_editingFinished()
{
    showBeginButton();    
}


void
Widget::on_pushButton_clicked()
{
    if (ui->spinBox->value() == 0x0 && ui->secsSpinBox->value() == 0x0)
        return;

    // clic en Detener --------------------------------------------------------------
    if (ui->pushButton->text() == tr("Detener"))  // si se da clic en Detener
    {
        //detener todo
        countingSecsWidget->stop();
        showBeginButton();
        setWindowTitle(tr("Temporizador"));
        return;
    }

    // si se da clic en Comenzar -----------------------------------------------------
    int mi = ui->spinBox->value(); // cantidad de minutos
    int secs = mi*60 + ui->secsSpinBox->value(); // cantidad de segundos
    countingSecsWidget->setSecs(secs);
    countingSecsWidget->start();
    ui->pushButton->setText(tr("Detener"));
}


void Widget::showBeginButton()
{
    ui->pushButton->setText(tr("Comenzar"));
    setWindowTitle(tr("Temporizador"));
}


void Widget::on_about_pushButton_clicked()
{
    AboutWidget *w=new AboutWidget(this);
    w->setIconFilename(":/images/icon.ico");
    w->setAppNameString("Temporizador v.2.1");

    w->show();
}

void Widget::closeEvent(QCloseEvent *event)
{
    f = new TextFilesCrypt(32,-12,5);
    saveFile();
    f->encrypt(filename, filename);

    f = new TextFilesCrypt(22,-10,7);
    saveFile(true);
    f->encrypt(audiofilename, audiofilename);
    countingSecsWidget->stop();

    event->accept();
}

void Widget::openFile(bool audio_)
{
    qDebug() << "Widget::openFile("<< audio_ <<");";
    MyFiles f_;
    f_.setAudiofilename(audiofilename);
    f_.setFilename(filename);
    f_.setMinutes(0);
    f_.openFile(audio_);

    // reflejar lo leido en GUI
    if (audio_==false){
        ui->spinBox->setValue(f_.getMinutes());
        ui->secsSpinBox->setValue(f_.getSeconds());
    }
    else
    {
        countingSecsWidget->setAudio(f_.getAudio());
    }
}

void Widget::saveFile(bool audio_)
{
    MyFiles f;
    f.setAudiofilename(audiofilename);
    f.setFilename(filename);
    f.setMinutes(ui->spinBox->value());
    f.setSeconds(ui->secsSpinBox->value());
    f.setAudio(countingSecsWidget->getAudio());
    f.saveFile(audio_);
}

void Widget::on_changeAudioBtn_clicked()
{
    ChangeAudioDialog *d=
            new ChangeAudioDialog(this);
    if (!d->exec()) return;
    countingSecsWidget->setAudio(d->audio());
}
