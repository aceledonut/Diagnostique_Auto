#ifndef CAN_H
#define CAN_H


class CAN
{
public:
    void configurerBusCANHS(unsigned short wCard, unsigned short wbus);
    void configurerBusCANLS(unsigned short wCard, unsigned short wbus);
    void envoyerMessagePeriodic(unsigned short wCard, unsigned short wbus);
    void recevoirMessages(unsigned short wCard, unsigned short wbus);
    void startCompteur(unsigned short wCard, unsigned short wbus);
};

#endif
