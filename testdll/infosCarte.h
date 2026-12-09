#ifndef INFOSCARTE_H
#define INFOSCARTE_H

#include "refmux.h"

struct InfosCarte
{
    unsigned short wCard;
    unsigned short wbus;

    char numeroSerie[32];
    tMuxStatus status;

    //inisiation des trames pour le compteur
    unsigned short trame1 = 0xF6;
    unsigned short trame2 = 0x36;
    unsigned short trame3 = 0x168;
    unsigned short trame4 = 0x128;
    unsigned short trame5 = 0xB6;
    unsigned short trame6 = 0x161;

};

#endif
