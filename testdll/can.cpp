#include "can.h"
#include "refmux.h"
#include <QDebug>

void CAN::configurerBusCANHS(unsigned short wCard, unsigned short wbus)
{
    tMuxStatus status;

    qDebug() << "Configuration du bus CAN en HS avec la carte" << wCard ;
    tCanOper hCanOper;
    hCanOper.eCanOperMode=CAN_OPER_ANA_FIFO;
    hCanOper.wFifoSize=0x200;
    status = CanConfigOper(wCard,wbus,&hCanOper);
    qDebug() << "CanConfigOper :" << status;

    tCanParam hCanParam;
    hCanParam.dwFiltIdent=0x0000;
    hCanParam.eTypeId=CAN_ID_STD;
    hCanParam.dwFiltMask=0x0000;
    hCanParam.eAckEnable=CAN_TRUE;
    hCanParam.eRxAll=CAN_TRUE;
    hCanParam.wSpecialModes=0x000;
    status = CanConfigParam(wCard,wbus,&hCanParam);
    qDebug() << "CanConfigParam :" << status;

    tCanBus hCanBus;
    hCanBus.wBRP=1;
    hCanBus.wTSEG1=12;
    hCanBus.wTSEG2=3;
    hCanBus.wSJW=1;
    hCanBus.wSPL=1;
    status=CanConfigBus(wCard,wbus,&hCanBus);
    qDebug() << "CanConfigBus :" << status;


    status = CanConfigTransceiverHS(wCard,wbus,CAN_SLOPE_HIGH_SPEED);
    qDebug() << "CanConfigTransceiverHS :" << status;

    status = CanSelectTransceiverHS(wCard,wbus,CAN_HS);
    qDebug() << "CanSelectTransceiverHS :" << status;
}

void CAN::configurerBusCANLS(unsigned short wCard, unsigned short wbus)
{
    tMuxStatus status;

    qDebug() << "Configuration du bus CAN en LS avec la carte" << wCard ;
    tCanOper hCanOper;
    hCanOper.eCanOperMode=CAN_OPER_ANA_FIFO;
    hCanOper.wFifoSize=0x200;
    status = CanConfigOper(wCard,wbus,&hCanOper);
    qDebug() << "CanConfigOper :" << status;

    tCanParam hCanParam;
    hCanParam.dwFiltIdent=0x0000;
    hCanParam.eTypeId=CAN_ID_STD;
    hCanParam.dwFiltMask=0x0000;
    hCanParam.eAckEnable=CAN_TRUE;
    hCanParam.eRxAll=CAN_TRUE;
    hCanParam.wSpecialModes=0x000;
    status = CanConfigParam(wCard,wbus,&hCanParam);
    qDebug() << "CanConfigParam :" << status;

    tCanBus hCanBus;
    hCanBus.wBRP=4;
    hCanBus.wTSEG1=12;
    hCanBus.wTSEG2=3;
    hCanBus.wSJW=1;
    hCanBus.wSPL=1;
    status=CanConfigBus(wCard,wbus,&hCanBus);
    qDebug() << "CanConfigBus :" << status;

    status = CanConfigTransceiverLS(wCard,wbus,0,1,0);
    qDebug() << "CanConfigTransceiverLS :" << status;
    status = CanSelectTransceiverHS(wCard,wbus,CAN_LS);
    qDebug() << "CanConfigTransceiverHS :" << status;
}


void CAN::envoyerMessagePeriodic(unsigned short wCard, unsigned short wbus)
{
    tMuxStatus status;
    tCanPeriodicMsg trames[6] = {};
    qDebug() << "Envoi du message CAN periodique";

    status = CanActivate(wCard,wbus);
    qDebug() << "CanActivate :" << status;

    // Configuration des 6 trames
    for (int i = 0; i < 6; i++)
    {
        trames[i].wOffset = i;
        trames[i].wParam = 0x01;
        trames[i].hCanMsg.wHandleMsg = 0;
        trames[i].hCanMsg.dwIdent = 0x001 + i;
        trames[i].hCanMsg.eTypeId = CAN_ID_STD;
        trames[i].hCanMsg.dwMask = 0x000;
        trames[i].hCanMsg.eService = CAN_SVC_TRANSMIT_DATA;

        trames[i].hCanMsg.lPeriod = 100;
        trames[i].hCanMsg.dwReserved1 = 0x000;
        trames[i].hCanMsg.dwReserved2 = 0x000;

        trames[i].hCanMsg.wDataLen = 0x01;
        trames[i].hCanMsg.bData[0] = 0x01 + i;
    }
    status = CanConfigPeriodicList(wCard,wbus,6,trames);
    qDebug() << "CanConfigPeriodicList :" << status;


}

void CAN::startCompteur(unsigned short wCard, unsigned short wbus)
{
    tMuxStatus status;
    tCanMsg trames[6] = {};

    qDebug() << "Envoi du message CAN Initialisation du compteur";

    status = CanActivate(wCard,wbus);
    qDebug() << "CanActivate :" << status;

    // Configuration des 6 trames

    // Trame 1 : Identifiant 0xF6
    trames[0].dwIdent = 0xF6;
    trames[0].eTypeId = CAN_ID_STD;
    trames[0].eService = CAN_SVC_TRANSMIT_DATA;
    trames[0].wDataLen = 8;
    trames[0].bData[0] = 0xC8;

    // Trame 2 : Identifiant 0x36
    trames[1].dwIdent = 0x36;
    trames[1].eTypeId = CAN_ID_STD;
    trames[1].eService = CAN_SVC_TRANSMIT_DATA;
    trames[1].wDataLen = 8;
    trames[1].bData[3] = 0x3D;
    trames[1].bData[4] = 0x01;

    // Trame 3 : Identifiant 0x168
    trames[2].dwIdent = 0x168;
    trames[2].eTypeId = CAN_ID_STD;
    trames[2].eService = CAN_SVC_TRANSMIT_DATA;
    trames[2].wDataLen = 8;

    // Trame 4 : Identifiant 0x128
    trames[3].dwIdent = 0x128;
    trames[3].eTypeId = CAN_ID_STD;
    trames[3].eService = CAN_SVC_TRANSMIT_DATA;
    trames[3].wDataLen = 8;
    trames[3].bData[5] = 0x80;

    // Trame 5 : Identifiant 0xB6
    trames[4].dwIdent = 0xB6;
    trames[4].eTypeId = CAN_ID_STD;
    trames[4].eService = CAN_SVC_TRANSMIT_DATA;
    trames[4].wDataLen = 8;

    // Trame 6 : Identifiant 0x161
    trames[5].dwIdent = 0x161;
    trames[5].eTypeId = CAN_ID_STD;
    trames[5].eService = CAN_SVC_TRANSMIT_DATA;
    trames[5].wDataLen = 8;

    // Envoi des 6 trames
    status = CanSendMsgList(wCard,wbus,6,trames);
    qDebug() << "CanSendMsgList :" << status;
}


void CAN::recevoirMessages(unsigned short wCard, unsigned short wbus)
{
    tMuxStatus status;
    qDebug() << "Reception des messages CAN";

    // Structure contenant le message reçu
    tCanEvent message = {};

    // Récupération d'un événement CAN
    status = CanGetEvent(wCard, wbus, &message);
    qDebug() << "CanGetEvent :" << status;

    if (status != STATUS_OK)
    {
        qDebug() << "Erreur reception CAN :" << status;
        return;
    }

    // Vérification de la présence d'un message reçu
    if (message.eTypeEvent == EVENT_CAN_MSGRX)
    {
        qDebug() << "========== MESSAGE CAN RECU ==========";

        // Identifiant
        qDebug() << "Identifiant :"<< QString("0x%1").arg(message.dwIdent, 0, 16).toUpper();

        // Type d'identifiant
        qDebug() << "Type ID :" << message.eTypeId;

        // Longueur
        qDebug() << "Longueur :" << message.wDataLen;

        // Données reçues
        for (int i = 0; i < message.wDataLen && i < CAN_MAX_DATA; i++)
        {
            qDebug() << "Data[" << i << "] :" << QString("0x%1").arg(message.bData[i], 2, 16, QChar('0')).toUpper();
        }

        qDebug() << "======================================";
    }
}
