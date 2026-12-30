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


module CPU_module
{
    parameters:
        @signal[service_time](type=long);
        @statistic[mean_service_time](source=service_time; record=mean);
        int job_num=default(0);
        int N=default(1); //numero di processori

    gates:
      input in;
      output out;

    submodules:
        scheduler: CPU_scheduler{ N = parent.N; };
        processors[N]: Processor;

    connections:
        in --> scheduler.from_CPU;
        scheduler.to_CPU --> out;
        for i=0..N-1
        {
            scheduler.to_processors++ --> processors[i].in;
			processors[i].out --> scheduler.from_processors++;

        }

}
