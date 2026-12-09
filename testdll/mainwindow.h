#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "can.h"
#include "mux.h"
#include <QMainWindow>
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    Ui::MainWindow *ui;
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void SelectionnerCarte();

    //classe
    MUX mux;
    CAN can;
    QTimer *timerCAN;

    int CarteChoisie = -1;          // initialisation
    unsigned short wbus = 0;

    void on_pushButton_clicked();
    void on_pushButton_clicked_2();
    void on_pushButton_clicked_3();

private slots:
    void on_pushButton_4_clicked();
    void on_pushButton_5_clicked();
    void on_Allumer_Conteur_clicked();
    void on_pushButton_12_clicked();
};
#endif // MAINWINDOW_H
