#pragma once // includiamo il file .h una volta sola per evitare errori
#include <omnetpp.h>
#include "Process_m.h"

using namespace omnetpp; // importiamo namespace intero
using namespace project_19;

class Generator : public cSimpleModule 
{
  private:
    simsignal_t createdSignal; // ID del segnale per le statistiche
    cMessage *timer;           // Il timer che scandisce gli arrivi

  protected:
    // virtual = si può sovrascrivere nelle classi derivate
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
    virtual void finish() override;
};