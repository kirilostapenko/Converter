#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMap>
#include <QString>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_lengthChanged();
    void on_massChanged();
    void on_temperatureChanged();

private:
    Ui::MainWindow *ui;
    QMap<QString, double> lengthFactors;
    QMap<QString, double> massFactors;
    double toCelsius(double value, QString unit);
    double fromCelsius(double value, QString unit);
};

#endif
