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

#include "CPU_scheduler.h"
#include "Process_m.h"
#include <numeric>
#include <cstring>

namespace project_19 {

Define_Module(CPU_scheduler);

void CPU_scheduler::initialize()
{
    N = getParentModule()->par("N");
    processor_business.assign(N, false);
    process_queue.setName("CPU_scheduler_queue");
    if(par("policy").stdstringValue() == "scbf"){
        process_queue.setup(comparator_SCBF);
    }
    service_time = registerSignal("service_time");
    waiting_time = registerSignal("waiting_time");

}

void CPU_scheduler::handleMessage(cMessage *msg)
{
    if(auto *processo = dynamic_cast<Process*>(msg)){
        if(strcmp(processo->getArrivalGate()->getBaseName(), "from_CPU") == 0){ //se viene dal gate della CPU
            int business = std::accumulate(processor_business.begin(),processor_business.end(), 0); //numero di processori occupati (true)
            if(business==N){ //tutti i processori occupati
                processo->setQueue_entering_time(simTime().dbl()); //salva il momento in cui entra in coda per computare le statistiche
                process_queue.insert(processo); //mette il messaggio in coda
            } else { //se un processore è libero
                int free_processor = free_processor_index();
                send(processo, "to_processors", free_processor); //mandi il processo al processore libero
                processor_business[free_processor] = true; //il processore diventa occupato
            }

        } else { //se viene da uno dei gate dei processori
            int idx = msg->getArrivalGate()->getIndex();
            processor_business[idx] = false; //si libera il processore


            if(processo->getBurst_executed()==processo->getProcess_class()) //se ha completato l'ultimo burst dato dalla classe
            {
                emit(turn_around_time,simTime().dbl() - processo->getCreationTime());// salva statistiche service time totale
                delete processo; //il processo può uscire (delete)
            }else{ //se deve ancora fare il secondo burst (caso IO)
                send(processo, "to_CPU");//da mandare attraverso to_CPU che va a IO
            }

            if(! process_queue.isEmpty()){ // se ci sono processi in coda
                processo = nullptr; //annullo il puntatore per evitare problemi di sovrascrittura
                processo = check_and_cast<Process*>(process_queue.pop()); //prendi un evento dalla queue
                emit(waiting_time,simTime().dbl() - processo->getQueue_entering_time());// salva statistiche: queuing time
                send(processo, "to_processors", idx); //mandi il processo al processore che si è appena liberato
                processor_business[idx] = true; //il processore diventa occupato
            }
        }

    }else {
        throw cRuntimeError("Messaggio non riconosciuto: %s", msg->getName());
    }
}

int CPU_scheduler::free_processor_index() //ritorna l'indice del primo processore libero
{
    for (int i = 0; i < (int)processor_business.size(); i++) {
        if (!processor_business[i]) {
            return i;
        }
    }
    throw cRuntimeError("nessun processore libero, non ha funzionato il check nello scheduler della CPU");
}

int CPU_scheduler::comparator_SCBF(cObject *a, cObject *b){
    Process *pA = check_and_cast<Process*>(a);
    Process *pB = check_and_cast<Process*>(b);

    if (pA->getBurst_duration() < pB->getBurst_duration())
        return -1;
    else if (pA->getBurst_duration() > pB->getBurst_duration())
        return 1;
    else
        return 0;
}

} //namespace
