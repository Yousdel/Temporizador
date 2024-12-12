#include "widget.h"
#include "ui_widget.h"

#include <QTimer>
#include <QSound>
#include <QCloseEvent>
#include <QDebug>
//app
#include "EncryptDecryptTextFiles/AboutWidget/aboutwidget.h"
#include "EncryptDecryptTextFiles/YouCrypt/textfilescrypt.h"



Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    d1.setPath(QDir::homePath()+"/tempoSettings/");
#ifndef QUIT_DEBUG
    qDebug()<<d1.path();
#endif
    d1.mkdir(d1.path());
    filename=d1.path()+"/tempo_settings.txt";

    f=new TextFilesCrypt(32,-12,5);
    f->decrypt(filename, filename);
    openFile();

    setWindowTitle(tr("Temporizador"));
    setFont(QFont("Calibri",14));
    setStyleSheet("QWidget{"
                  "color:white;"
                  "background-color:darkblue;}");
    setMaximumSize(360,200);
    setMinimumSize(360,200);

    t=new QTimer;
    connect(t, &QTimer::timeout,
            this, &Widget::proceed);
    t2=new QTimer;
    connect(t2, &QTimer::timeout,
            this, &Widget::play);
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
Widget::proceed()
{
    ui->secondsLabel->setText(
                QString(tr("Faltan %1 minutos  y \n"
                        " %2 segundos")).arg(
                QString::number((int)secs/60)).arg(
                    QString::number(secs%60)));
    ui->pushButton->setText("Detener");
    --secs;
    if (secs<=0x0)
    {
        secs=0;
        QSound::play(":/Alarm.wav");
        t->stop();
        ui->secondsLabel->setText(tr("Tiempo Cumplido"));
        setWindowTitle(tr("Tiempo Cumplido"));

        t2->start(1500);
    }
}

void
Widget::on_pushButton_clicked()
{
    if (ui->spinBox->value()==0x0)
        return;
    if (ui->pushButton->text()==tr("Detener"))
    {
        //detener todo
        showBeginButton();
        t->stop();
        t2->stop();
        setWindowTitle(tr("Temporizador"));
        ui->secondsLabel->setText("");
        ui->label_3->setPixmap(QPixmap());
        return;
    }
    //comenzar
    int mi=
            ui->spinBox->value();
    secs= mi*60;
    proceed();
    t->start(1000);
}

void
Widget::play()
{
    ++secs;
    if (secs%0x2==0x1)
        QSound::play(":/Alarm.wav");
    //----------------seleccion de la img a mostrar
    ui->label_3->setText("");
    ui->label_3->setPixmap(
                QIcon(
                    QString(":/images/icon%1.ico").
                    arg(imageNumber<=0x3?
                            QString::number(imageNumber):"")
                    ).pixmap(40, 40));
    ++imageNumber;
    if(imageNumber>0x4){
        imageNumber=1;
    }

    if (secs ==0x1e /*30*/)
    {
        t2->stop();
        ui->label_3->setPixmap(QPixmap());
        showBeginButton();
    }
}

void Widget::showBeginButton()
{
    ui->pushButton->setText(tr("Comenzar"));
}


void Widget::on_about_pushButton_clicked()
{
    AboutWidget *w=new AboutWidget(this);
    w->setIconFilename(":/images/icon.ico");
    w->setAppNameString("Temporizador");

    w->show();
}

void Widget::closeEvent(QCloseEvent *event)
{
    saveFile();

    f->encrypt(filename, filename);

    event->accept();
}

void Widget::openFile()
{
    QFile f1(filename);
    if (f1.open(QIODevice::Text | QIODevice::ReadOnly))
    {
        QByteArray content=f1.readAll();
#ifndef QUIT_DEBUG
        qDebug()<< content <<"es el array leido";
#endif
        ui->spinBox->setValue(
                        content.toInt()
                    );
        f1.close();
    }
}

void Widget::saveFile()
{
    QFile f1(filename);
    if (f1.open(QIODevice::Text | QIODevice::WriteOnly))
    {
        QByteArray content(
                    QByteArray(
                        QString::number(
                                ui->spinBox->value()
                            ).toStdString().c_str()));
#ifndef QUIT_DEBUG
        qDebug()<< content <<"es el array a salvar";
#endif
        f1.write(
                    content);
        f1.close();
    }
}
