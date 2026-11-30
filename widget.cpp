#include "widget.h"
#include "ui_widget.h"

#include "myfiles.h"


#include "mainmenuwidget.h"
#include "TimeDisplayWidget/timedisplaylabel.h"
#include "TimeDisplayWidget/timedisplaylcdnumber.h"

#include <QCloseEvent>
#include <QDebug>
//app
#include "EncryptDecryptTextFiles/AboutWidget/aboutwidget.h"
#include "EncryptDecryptTextFiles/YouCrypt/textfilescrypt.h"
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
    countingSecsWidget->setTimeDisplayWidget(
        // new TimeDisplayLabel(this)
        new TimeDisplayLCDNumber(this)
        );
    countingSecsWidget->updateWidget();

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

    MainMenuWidget *mainMenu = new MainMenuWidget(this);
    connect(mainMenu, &MainMenuWidget::settingsChanged, [this, mainMenu](){
        countingSecsWidget->setAudio(mainMenu->getSettings()->audio());
        countingSecsWidget->setView(mainMenu->getSettings()->view());
    });

    ui->horizontalLayout_2->addWidget(countingSecsWidget);
    ui->horizontalLayout_3->addWidget(mainMenu);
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
    qDebug() << "clic en Comenzar";
    qDebug() << mi << ":" << secs;
    countingSecsWidget->setSecs(secs);
    countingSecsWidget->start();
    ui->pushButton->setText(tr("Detener"));
}


void Widget::showBeginButton()
{
    ui->pushButton->setText(tr("Comenzar"));
    setWindowTitle(tr("Temporizador"));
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


