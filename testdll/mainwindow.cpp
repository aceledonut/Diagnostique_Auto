#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLibrary>
#include "mux.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mux.mainWindow = this;

    QLibrary *lib;
    lib=new QLibrary("MuxDLL");
    lib->load();

    mux.rechercherCartes();
    mux.ouvrirComCarte();

}

void MainWindow::SelectionnerCarte()
{
    CarteChoisie = 0;
}

void MainWindow::on_pushButton_clicked()
{
    CarteChoisie = ui->comboBox->currentIndex();

    qDebug() << "Carte choisie :" << CarteChoisie;
}

MainWindow::~MainWindow()
{
    delete ui;
}
