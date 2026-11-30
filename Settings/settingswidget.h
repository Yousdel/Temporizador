#ifndef SETTINGSWIDGET_H
#define SETTINGSWIDGET_H

#include <QWidget>


class Settings;

namespace Ui {
class SettingsWidget;
}

class SettingsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsWidget(QWidget *parent = nullptr);
    ~SettingsWidget();

    Settings *getSettings() const;

private slots:
    void on_closePushButton_clicked();

    void on_changeAudioPushButton_clicked();

    void on_changeCountingSecondsViewPushButton_clicked();

private:
    Ui::SettingsWidget *ui;
    Settings *settings;

signals:
    void settingsChanged();
};

#endif // SETTINGSWIDGET_H
