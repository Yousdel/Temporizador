#ifndef MAINMENUWIDGET_H
#define MAINMENUWIDGET_H

#include "Settings/settings.h"

#include <QWidget>

namespace Ui {
class MainMenuWidget;
}

class MainMenuWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MainMenuWidget(QWidget *parent = nullptr);
    ~MainMenuWidget();

    Settings *getSettings() const;
    void setSettings(const Settings &newSettings);

private slots:
    void on_settingsButton_clicked();

    void on_aboutBtn_clicked();

    void onSettingsChanged();

private:
    Ui::MainMenuWidget *ui;
    Settings *settings;

signals:
    void settingsChanged();
};

#endif // MAINMENUWIDGET_H
