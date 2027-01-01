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

#ifndef __PROJECT_19_CPU_SCHEDULER_H_
#define __PROJECT_19_CPU_SCHEDULER_H_

#include <omnetpp.h>

using namespace omnetpp;

namespace project_19 {

/**
 * TODO - Generated class
 */
class CPU_scheduler : public cSimpleModule
{

    std::vector<bool> processor_business; //true se occupato, false se libero
    cQueue process_queue;
    int N;
    simsignal_t turn_around_time;
    simsignal_t waiting_time;

    int free_processor_index();
    static int comparator_SCBF(cObject *a, cObject *b);

  protected:
    virtual void initialize() override;
    virtual void handleMessage(cMessage *msg) override;
};

} //namespace

#endif
