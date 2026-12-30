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
}

void CPU_scheduler::handleMessage(cMessage *msg)
{
    if(auto *processo = dynamic_cast<Process*>(msg)){
        if(strcmp(processo->getArrivalGate()->getBaseName(), "from_CPU") == 0){ //se viene dalla CPU
            int business = std::accumulate(processor_business.begin(),processor_business.end(), 0); //numero di processori occupati (il terzo parametro è il valore iniziale della somma)
            if(business==N){ //tutti i processori occupati
                //metti il messaggi in coda
            } else {
                int free_processor = free_processor_index();
                //mandi il processo al processore libero
            }
        } else { //se viene dai processori (ha due gate)
            if(processo->getBurst_executed()==processo->getTot_burst())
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

int CPU_scheduler::free_processor_index()
{
    for (int i = 0; i < (int)processor_business.size(); i++) {
        if (!processor_business[i]) {
            return i;
        }
    }
    throw cRuntimeError("nessun processore libero, non ha funzionato il check nello scheduler della CPU");
}

} //namespace
