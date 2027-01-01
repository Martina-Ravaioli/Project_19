//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
// 
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
// 

#include "IO_module.h"

namespace project_19 {

Define_Module(IO_module);

void IO_module::initialize()
{
    queue.setName("Coda_I/O_Device");
    IOWaitingTimeSignal_ = registerSignal("IOWaitingTime");
    IOResponseTimeSignal_ = registerSignal("IOResponseTime");
    IOUtilizationSignal_ = registerSignal("IOUtilization");
}

void IO_module::handleMessage(cMessage *msg)
{
    if(Process* proc = dynamic_cast<Process*>(msg))
        handleNewProcess(proc);
    else if(msg->isSelfMessage())
        handleEndBurst();
    else
        throw cRuntimeError("I/O Device - Unrecognized message type: %s", msg->getName());
}

// Questa funzione inserisce il nuovo processo in coda
void IO_module::handleNewProcess(Process *proc){
    queue.insert(proc);
    // Registro il tempo di arrivo del processo
    proc->setQueue_entering_time(simTime().dbl());

    // Se è l'unico processo in coda va in esecuzione
    if(queue.getLength()==1){
        // Se è il primo processo della simulazione creo l'evento timer
        if(service_timer == nullptr)
            service_timer = new cMessage("IO_Service_Time");

        double service_time = exponential(par("average_service_time").doubleValue());
        scheduleAt(simTime()+service_time, service_timer);
        busy_time = busy_time + service_time;
        // Non passa tempo in coda se va in esecuzione subito
        emit(IOWaitingTimeSignal_, 0);
    }
}

// Questa funzione estrae i processi completati e li inoltra al gate in uscita
void IO_module::handleEndBurst(){
    Process* proc = check_and_cast<Process*>(queue.pop());
    double res_time = simTime().dbl() - proc->getQueue_entering_time();
    // Resetto il campo per i moduli successivi
    proc->setQueue_entering_time(0);
    send(proc, "out");
    emit(IOResponseTimeSignal_, res_time);

    // Se ci sono altri processi in coda mando il prossimo in esecuzione
    if(queue.getLength()!=0){
        proc = check_and_cast<Process*>(queue.front());
        double service_time = exponential(par("average_service_time").doubleValue());
        scheduleAt(simTime()+service_time, service_timer);
        busy_time = busy_time + service_time;

        double w_time = simTime().dbl() - proc->getQueue_entering_time();
        emit(IOWaitingTimeSignal_, w_time);
    }
}

void IO_module::finish(){
    // Se il timer è attivo al termine della simulazione riduco il tempo di utilizzo del server (che supponeva di usarlo tutto)
    double end_time = simTime().dbl();
    if(service_timer->isScheduled()){
        double rim_time = service_timer->getArrivalTime().dbl() - end_time;
        busy_time = busy_time - rim_time;
    }
    cancelAndDelete(service_timer);
    while(!queue.isEmpty()){
        cMessage *msg=dynamic_cast<cMessage*>(queue.pop());
        delete msg;
    }

    // Calcolo l'utilization dell'IO come: tempo di simulazione busy / tempo di simulazione totale
    emit(IOUtilizationSignal_, (busy_time/end_time));
}

} //namespace
