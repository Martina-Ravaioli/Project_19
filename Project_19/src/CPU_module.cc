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

#include "CPU_module.h"
#include "IO_process_m.h"
#include "CPU_process_m.h"


namespace project_19 {

Define_Module(CPU_module);

void CPU_module::initialize()
{
    // TODO - Generated method body
}

//dynamic_cast<type*>(var) è la funzione nativa c++ usata in check_and_cast, la differenza è che
//se il tipo non coincide, invece di lanciare un runtime error e bloccare la simulazione ritorna un nullpointer
//più comodo per l'utilizzo nell'if altrimenti avrei dovuto fare il check tramite nome nella condizione e il cast dentro il blocco di codice
void CPU_module::handleMessage(cMessage *msg)
{
    if (auto *ioProc = dynamic_cast<IO_process*>(msg)) {
            //handleIOProcess(ioProc);
        }
        else if (auto *cpuProc = dynamic_cast<CPU_process*>(msg)) {
            //handleCPUProcess(cpuProc);
        }
        else {
            throw cRuntimeError("Tipo di messaggio non riconosciuto: %s", msg->getName());
        }
}

}
