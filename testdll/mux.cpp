#include "mux.h"
#include "refmux.h"
#include <QDebug>
#include "mainwindow.h"
#include "ui_mainwindow.h"

void MUX::rechercherCartes()
{
    // Code pour rechercher les cartes
    tMuxStatus status;
    unsigned long dwCardsCount;
    status = MuxCountCards(& dwCardsCount);
    qDebug()<<"nombre de Carte :"<<dwCardsCount;

    tMuxConfigMode hMuxConfigMode;
    hMuxConfigMode.eMuxMode=MODE_APPLI;
    hMuxConfigMode.wBusInterface=0x00;

    //Information des carte chercher
    for (unsigned long i=0;i<dwCardsCount;i++)
    {
        qDebug()<<"---------------------------------------------------------";
        qDebug()<<"Carte numero :"<<i;

        status = MuxOpen(i,&hMuxConfigMode);
        char szDescription[16];
        tMuxInformations tInfos;
        status=MuxGetDescription(i,szDescription);

        qDebug()<<"Description :"<<szDescription;
        status = MuxGetInformations(i,&tInfos);
        qDebug()<<"Reference du produit :"<<tInfos.szRefProduct;
        qDebug()<<"Numero de serie :"<<tInfos.szSerialNumber;
        qDebug()<<"---------------------------------------------------------";

        mainWindow->ui->comboBox->addItem(tInfos.szSerialNumber);
    }
}

void MUX::ouvrirComCarte()
{
    // Code pour ouvrir la communication avec la carte
    int Carte = mainWindow->CarteChoisie;
    qDebug() << "Carte choisie :" << Carte;
}

void MUX::fermerComCarte()
{
    // Code pour fermer la communication avec la carte*

}
