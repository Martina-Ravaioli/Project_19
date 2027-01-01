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


simple CPU_scheduler
{
    parameters:
        int N = default(1);
        string policy @enum("fifo","scbf") = default("fifo");
        @signal[turn_around_time](type=double);
        @statistic[mean_turn_around_time](source=turn_around_time; record=mean);
        @signal[waiting_time](type=double);
        @statistic[mean_waiting_time](source=waiting_time; record=mean);

    gates:
        input from_processors[];
        output to_processors[];
        input from_CPU;
        output to_CPU;
}
