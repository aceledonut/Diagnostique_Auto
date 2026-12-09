#ifndef MUX_H
#define MUX_H
#include "infoscarte.h"
class MainWindow;

class MUX
{
public:

    InfosCarte listeCartes[20];
    int nombreCartes = 0;

    void ouvrirComCarte(InfosCarte &infos);
    void rechercherCartes();
    void fermerComCarte(unsigned short wCard);
};

#endif
