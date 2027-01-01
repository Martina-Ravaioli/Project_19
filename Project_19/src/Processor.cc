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

#include "Processor.h"
#include "Process_m.h"

namespace project_19 {

Define_Module(Processor);

void Processor::initialize()
{
    // TODO - Generated method body
}

void Processor::handleMessage(cMessage *msg)
{
    if(auto *processo = dynamic_cast<Process*>(msg)){
        in_execution_process = processo; //salva il processo in esecuzione
        burst_timer = new cMessage("end_of_burst");
        double exp = 0.0;
        if(processo->getProcess_class()==1){
            exp= par("average_CPU_burst_time").doubleValue();
        } else {
            exp= par("average_IO_burst_time").doubleValue();
        }
        scheduleAt(simTime()+ exponential(exp), burst_timer); //il service time viene generato da una distribuzione esponenziale
    }else if(msg->isSelfMessage()){
        in_execution_process->setBurst_executed(in_execution_process->getBurst_executed()+1);
        send(in_execution_process, "out");
        delete burst_timer;
        burst_timer=nullptr;
        in_execution_process=nullptr;
    }else {
        throw cRuntimeError("Messaggio non riconosciuto: %s", msg->getName());
    }
}

} //namespace
