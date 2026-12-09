#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QLibrary>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Chargement de la DLL
    static QLibrary lib("MuxDLL");

    if (!lib.load())
    {
        qDebug() << "Erreur chargement DLL :" << lib.errorString();
        return;
    }

    qDebug() << "DLL chargée";

    // Recuperer les cartes dans la comboBox
    mux.rechercherCartes();

    ui->comboBox->clear();

    for (int i = 0; i < mux.nombreCartes; i++)
    {
        ui->comboBox->addItem(
            mux.listeCartes[i].numeroSerie,
            mux.listeCartes[i].wCard
            );
    }

    // Connexion des boutons
    connect(ui->pushButton, &QPushButton::clicked,this, &MainWindow::on_pushButton_clicked);
    connect(ui->pushButton_2, &QPushButton::clicked,this, &MainWindow::on_pushButton_clicked_2);
    connect(ui->pushButton_3, &QPushButton::clicked,this, &MainWindow::on_pushButton_clicked_3);

    // Création du timer CAN
    timerCAN = new QTimer(this);

    //connecter le timer pour la reseption du message
    connect(timerCAN, &QTimer::timeout, this, &MainWindow::on_pushButton_clicked_3);
}

void MainWindow::SelectionnerCarte()
{
    if (ui->comboBox->currentIndex() < 0)
    {
        CarteChoisie = -1;
        return;
    }

    CarteChoisie = ui->comboBox->currentData().toInt();

    qDebug() << "Carte choisie :" << CarteChoisie;
}

void MainWindow::on_pushButton_clicked()
{
    // Récupération de la sélection
    SelectionnerCarte();

    if (CarteChoisie < 0)
    {
        qDebug() << "Aucune carte sélectionnée";
        return;
    }

    InfosCarte infos;

    // Carte sélectionnée dans la ComboBox
    infos.wCard = CarteChoisie;
    infos.wbus = wbus;

    qDebug() << "Carte et bus transmis à CAN";
}

void MainWindow::on_pushButton_5_clicked()
{
    SelectionnerCarte();
    if (CarteChoisie < 0)
    {
        qDebug() << "Aucune carte sélectionnée";
        return;
    }

    can.configurerBusCANHS(CarteChoisie, wbus);
}

void MainWindow::on_pushButton_12_clicked()
{
    SelectionnerCarte();
    if (CarteChoisie < 0)
    {
        qDebug() << "Aucune carte sélectionnée";
        return;
    }

    can.configurerBusCANLS(CarteChoisie, wbus);
}


void MainWindow::on_pushButton_clicked_2()
{
    SelectionnerCarte();
    if (CarteChoisie < 0)
    {
        qDebug() << "Aucune carte sélectionnée";
        return;
    }

    can.envoyerMessagePeriodic(CarteChoisie, wbus);
}

void MainWindow::on_pushButton_clicked_3()
{
    SelectionnerCarte();
    if (CarteChoisie < 0)
    {
        qDebug() << "Aucune carte sélectionnée";
        return;
    }

    can.recevoirMessages(CarteChoisie, wbus);
    // Démarrage de la réception automatique
    timerCAN->start(1000);
}

void MainWindow::on_pushButton_4_clicked()
{
    mux.fermerComCarte(CarteChoisie);
}

void MainWindow::on_Allumer_Conteur_clicked()
{
    can.startCompteur(CarteChoisie, wbus);
}


MainWindow::~MainWindow()
{
    delete ui;
}



