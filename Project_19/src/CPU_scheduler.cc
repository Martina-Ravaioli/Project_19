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
#include <numeric>

namespace project_19 {

Define_Module(CPU_scheduler);

void CPU_scheduler::initialize()
{
    // TODO - Generated method body
}

void CPU_scheduler::handleMessage(cMessage *msg)
{
    if(auto *processo = dynamic_cast<Process*>(msg)){
        if(processo->getArrivalGate()->getBaseName()== "from_CPU"){ //se viene dalla CPU
            int business = std::accumulate(processor_business.begin(),processor_business.end(), true); //numero di processori occupati
            if(business==N){ //tutti i processori occupati
                //metti il messaggi in coda
            } else {
                int free_processor = free_processor_index();
            }
        } else { //se viene dai processori (ha due gate)
            //mandi il messaggio alla CPU e prendi un evento dalla queue
        }
    }else {
        throw cRuntimeError("Gate di arrivo non riconosciuto: %s", processo->getArrivalGate()->getBaseName());
    }
}

int free_processor_index()
{
    for (int i = 0; i < (int)processor_buisiness.size(); i++) {
        if (!processor_buisiness[i]) {
            return i;
        }
    }
    throw cRuntimeError("coda piena, non ha funzionato il check nello scheduler della CPU");
}

} //namespace
