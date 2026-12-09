#ifndef CAN_H
#define CAN_H

class CAN
{
public:
    void configurerBusCAN();
    void envoyerMessagePeriodic();
    void recevoirMessages();
};

#endif // CAN_H
