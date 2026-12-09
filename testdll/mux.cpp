#include "mux.h"
#include "refmux.h"
#include <QDebug>

void MUX::rechercherCartes()
{
    qDebug() << "Début de la recherche des Carte";
    tMuxStatus status;
    unsigned long dwCardsCount = 0;
    nombreCartes = 0;

    status = MuxCountCards(&dwCardsCount);

    qDebug() << "Nombre de cartes :" << dwCardsCount;
    if (status != STATUS_OK)
    {
        qDebug() << "MuxCountCards a échoué :" << status;
        return;
    }

    tMuxConfigMode hMuxConfigMode;

    hMuxConfigMode.eMuxMode = MODE_APPLI;
    hMuxConfigMode.wBusInterface = 0x00;

    for (unsigned long i = 0; i < dwCardsCount; i++)
    {
        qDebug() << "-----------------------------";
        qDebug() << "Carte numero :" << i;

        status = MuxOpen(i, &hMuxConfigMode);

        char szDescription[16] = {};
        tMuxInformations tInfos;

        status = MuxGetDescription(i, szDescription);

        qDebug() << "Description :" << szDescription;

        status = MuxGetInformations(i, &tInfos);

        qDebug() << "Reference :" << tInfos.szRefProduct;
        qDebug() << "Numero de serie :" << tInfos.szSerialNumber;

        // Stockage dans la structure
        listeCartes[nombreCartes].wCard = i;

        strcpy(listeCartes[nombreCartes].numeroSerie,tInfos.szSerialNumber);

        nombreCartes++;


        qDebug() << "-----------------------------";
    }
    qDebug() << "Fin de la recherche des Carte";
}

void MUX::ouvrirComCarte(InfosCarte &infos)
{

    // Configuration de la carte
    tMuxConfigMode hMuxConfigMode;
    hMuxConfigMode.eMuxMode = MODE_APPLI;
    hMuxConfigMode.wBusInterface = 0x00;

    // Sélection du bus CAN
    infos.wbus = hMuxConfigMode.wBusInterface;

    qDebug() << "Carte sélectionnée :" << infos.wCard;
    qDebug() << "Bus sélectionné :" << infos.wbus;

    infos.status = MuxOpen(infos.wCard, &hMuxConfigMode);

    qDebug() << "Résultat ouverture carte :" << infos.status;

    // Vérification critique : si l'ouverture échoue, ne pas continuer
    if (infos.status != STATUS_OK)
    {
        qDebug() << "ERREUR : échec de l'ouverture de la carte, code :" << infos.status;
        return;
    }

    qDebug() << "Carte ouverte avec succès";

}

void MUX::fermerComCarte(unsigned short wCard)
{
    tMuxStatus MuxClose(unsigned short wCard);
    qDebug() << "Fermeture de la communication avec la carte"<<wCard;
}

