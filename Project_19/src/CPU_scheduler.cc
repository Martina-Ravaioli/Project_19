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

}

void CPU_scheduler::handleMessage(cMessage *msg)
{
    if(auto *processo = dynamic_cast<Process*>(msg)){
        if(strcmp(processo->getArrivalGate()->getBaseName(), "from_CPU") == 0){ //se viene dal gate della CPU
            int business = std::accumulate(processor_business.begin(),processor_business.end(), 0); //numero di processori occupati
            if(business==N){ //tutti i processori occupati
                process_queue.insert(processo); //mette il messaggio in coda
            } else {
                int free_processor = free_processor_index();
                send(processo, "to_processors", free_processor);
                //mandi il processo al processore libero
            }

        } else { //se viene da uno dei gate dei processori
            if(processo->getBurst_executed()==processo->getProcess_class())
            {
                //il processo può uscire (delete) e si salva il turn around time (sim time - creation time)
                //si libera il processore idx = msg->getArrivalGate()->getIndex() mettendo false nel vettore
                //poi prendi un evento dalla queue salvando il waiting time
                //(sim time - last entered queue/creation time dipende da se IO o CPU bound)

            }else{
                //da mandare attraverso to_CPU che va a IO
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
