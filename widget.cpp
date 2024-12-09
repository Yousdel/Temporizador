#include "widget.h"
#include "ui_widget.h"

#include <QTimer>
#include <QSound>


Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);
    setStyleSheet("QWidget{"
                  "color:white;"
                  "background-color:darkblue;}");
    t=new QTimer;
    connect(t, &QTimer::timeout,
            this, &Widget::proceed);
    t2=new QTimer;
    connect(t2, &QTimer::timeout,
            this, &Widget::play);
    setWindowTitle(tr("Temporizador"));
    setFont(QFont("",14));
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
        QSound::play(":/Alarm03.wav");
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
        QSound::play(":/Alarm03.wav");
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

