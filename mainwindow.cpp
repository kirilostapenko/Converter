#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDoubleValidator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QDoubleValidator *validator = new QDoubleValidator(this);
    validator->setNotation(QDoubleValidator::StandardNotation);

    ui->lineEdit->setValidator(validator);
    ui->lineEdit_2->setValidator(validator);
    ui->lineEdit_5->setValidator(validator);
    ui->lineEdit_6->setValidator(validator);
    ui->lineEdit_7->setValidator(validator);
    ui->lineEdit_8->setValidator(validator);

    lengthFactors = {
        {"meters (m)", 1.0},
        {"kilometers (km)", 1000.0},
        {"inches (in)", 0.0254},
        {"feet (ft)", 0.3048},
        {"miles (mi)", 1609.34}
    };

    massFactors = {
        {"kilograms (kg)", 1.0},
        {"pounds (lb)", 0.453592},
        {"ounces (oz)", 0.0283495}
    };

    connect(ui->lineEdit, &QLineEdit::textEdited, this, &MainWindow::on_lengthChanged);
    connect(ui->comboBox, &QComboBox::currentIndexChanged, this, &MainWindow::on_lengthChanged);
    connect(ui->comboBox_2, &QComboBox::currentIndexChanged, this, &MainWindow::on_lengthChanged);

    connect(ui->lineEdit_5, &QLineEdit::textEdited, this, &MainWindow::on_massChanged);
    connect(ui->comboBox_5, &QComboBox::currentIndexChanged, this, &MainWindow::on_massChanged);
    connect(ui->comboBox_6, &QComboBox::currentIndexChanged, this, &MainWindow::on_massChanged);

    connect(ui->lineEdit_7, &QLineEdit::textEdited, this, &MainWindow::on_temperatureChanged);
    connect(ui->comboBox_8, &QComboBox::currentIndexChanged, this, &MainWindow::on_temperatureChanged);
    connect(ui->comboBox_9, &QComboBox::currentIndexChanged, this, &MainWindow::on_temperatureChanged);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_lengthChanged()
{
    bool ok;
    double val = ui->lineEdit->text().replace(",", ".").toDouble(&ok);
    if (!ok) {
        ui->lineEdit_2->clear();
        return;
    }

    double inMeters = val * lengthFactors.value(ui->comboBox->currentText(), 1.0);
    double result = inMeters / lengthFactors.value(ui->comboBox_2->currentText(), 1.0);
    ui->lineEdit_2->setText(QString::number(result, 'g', 10));
}

void MainWindow::on_massChanged()
{
    bool ok;
    double val = ui->lineEdit_5->text().replace(",", ".").toDouble(&ok);
    if (!ok) {
        ui->lineEdit_6->clear();
        return;
    }

    double inKg = val * massFactors.value(ui->comboBox_5->currentText(), 1.0);
    double result = inKg / massFactors.value(ui->comboBox_6->currentText(), 1.0);
    ui->lineEdit_6->setText(QString::number(result, 'g', 10));
}

void MainWindow::on_temperatureChanged()
{
    bool ok;
    double val = ui->lineEdit_7->text().replace(",", ".").toDouble(&ok);
    if (!ok) {
        ui->lineEdit_8->clear();
        return;
    }

    double celsius = toCelsius(val, ui->comboBox_8->currentText());
    double result = fromCelsius(celsius, ui->comboBox_9->currentText());
    ui->lineEdit_8->setText(QString::number(result, 'g', 10));
}

double MainWindow::toCelsius(double value, QString unit)
{
    if (unit.contains("Fahrenheit", Qt::CaseInsensitive)) return (value - 32.0) * 5.0 / 9.0;
    if (unit.contains("Kelvin", Qt::CaseInsensitive)) return value - 273.15;
    return value;
}

double MainWindow::fromCelsius(double value, QString unit)
{
    if (unit.contains("Fahrenheit", Qt::CaseInsensitive)) return (value * 9.0 / 5.0) + 32.0;
    if (unit.contains("Kelvin", Qt::CaseInsensitive)) return value + 273.15;
    return value;
}
