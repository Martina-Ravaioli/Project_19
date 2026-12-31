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

    // Se è l'unico processo in coda va in esecuzione
    if(queue.getLength()==1){
        // Se è il primo processo della simulazione creo l'evento timer
        if(service_timer == nullptr)
            service_timer = new cMessage("IO_Service_Time");

        double service_time = exponential(par("average_service_time").doubleValue());
        scheduleAt(simTime()+service_time, service_timer);
    }
}

// Questa funzione estrae i processi completati e li inoltra al gate in uscita
void IO_module::handleEndBurst(){
    Process* proc = check_and_cast<Process*>(queue.pop());
    send(proc, "out");

    // Se ci sono altri processi in coda mando il prossimo in esecuzione
    if(queue.getLength()!=0){
        double service_time = exponential(par("average_service_time").doubleValue());
        scheduleAt(simTime()+service_time, service_timer);
    }
}

void IO_module::finish(){
    cancelAndDelete(service_timer);
    while(!queue.isEmpty()){
        cMessage *msg=dynamic_cast<cMessage*>(queue.pop());
        delete msg;
    }
}

} //namespace
