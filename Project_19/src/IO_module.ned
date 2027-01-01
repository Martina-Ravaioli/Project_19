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

simple IO_module
{
    parameters:
      double average_service_time @unit(ns)=default(1000 ns);	//E[S]

      //Signals
      @signal[IOWaitingTime](type=double);
      @signal[IOResponseTime](type=double);
      @signal[IOUtilization](type=double);

      //Statistic
      @statistic[IOWaitingTimeStat](source=IOWaitingTime; record=mean;);
      @statistic[IOResponseTimeStat](source=IOResponseTime; record=mean;);
      @statistic[IOUtilizationStat](source=IOUtilization; record=last;); // Registro solo l'ultimo valore, l'unico emesso

    gates:
      input in;
      output out;
}
