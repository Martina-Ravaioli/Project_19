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

package project_19.simulations;

import project_19.IO_module;
import project_19.CPU_module;
import project_19.JOB_generator;


network System
{
    @display("bgb=462,140");
    submodules:
        CPU: CPU_module {
            @display("p=176,69;is=vl");
        }
        IO: IO_module {
            @display("p=381,85");
        }
        GEN: JOB_generator {
            @display("p=59,46.8");
        }
    connections: //per ora non ho messo delay, poi ci pensiamo
        GEN.out --> CPU.in;
        CPU.out --> IO.in;
        IO.out --> CPU.in;

}
