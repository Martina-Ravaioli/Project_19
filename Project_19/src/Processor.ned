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

package project_19;

simple Processor
{
    parameters:
		double average_CPU_burst_time @unit(ns)=default(1000 ns);	//E[D_c]
		double average_IO_burst_time @unit(ns)=default(1000 ns);	//E[D_io] (il valore atteso non cambia fra primo e secondo burst)

	gates:
	    input in;
	    output out;
}
