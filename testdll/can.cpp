#include "can.h"
#include "refmux.h"
#include <QDebug>



void CAN::configurerBusCAN()
{
    tMuxStatus status;

    qDebug() << "Configuration du bus CAN";
    tCanOper hCanOper;
    hCanOper.eCanOperMode=CAN_OPER_ANA_FIFO;
    hCanOper.wFifoSize=0x200;
    status = CanConfigOper(wCard,wbus,&hCanOper);

    tCanParam hCanParam;
    hCanParam.dwFiltIdent=0x0000;
    hCanParam.eTypeId=CAN_ID_STD;
    hCanParam.dwFiltMask=0x0000;
    hCanParam.eAckEnable=CAN_TRUE;
    hCanParam.eRxAll=CAN_TRUE;
    hCanParam.wSpecialModes=0x000;
    status = CanConfigParam(wCard,wbus,&hCanParam);

    tCanBus hCanBus;
    hCanBus.wBRP=1;
    hCanBus.wTSEG1=12;
    hCanBus.wTSEG2=3;
    hCanBus.wSJW=1;
    hCanBus.wSPL=1;
    status=CanConfigBus(wCard,wbus,&hCanBus);
}


void CAN::envoyerMessagePeriodic()
{
    tMuxStatus status;
    qDebug() << "Envoi du message CAN periodique";

    status = CanConfigTransceiverHS(wCard,wbus,CAN_SLOPE_HIGH_SPEED);
    status = CanActivate(wCard,wbus);

    tCanMsg hCanMsg;
    hCanMsg.wHandleMsg=0;
    hCanMsg.dwIdent=0x0450;
    hCanMsg.eTypeId=CAN_ID_STD;
    hCanMsg.dwMask=0x0000;
    hCanMsg.eService=CAN_SVC_TRANSMIT_DATA;
    hCanMsg.lPeriod=100;
    hCanMsg.dwReserved1=0x000;
    hCanMsg.dwReserved2=0x000;
    hCanMsg.wDataLen=0x010;
    hCanMsg.bData[0]=0x010;

    status=CanConfigPeriodic(wCard,wbus,0,1,&hCanMsg);


}


void CAN::recevoirMessages()
{
    qDebug() << "Reception des messages CAN";
}
