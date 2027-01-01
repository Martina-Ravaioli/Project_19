
package project_19;

simple Generator
{
    parameters:
        double lambda @unit(1/s);      // rate di arrivo esterno
        double p;                       // probabilità che un processo sia CPU-bound
        @signal[created](type=long);    // segnale emesso a ogni processo creato
    gates:
        output out;                     // verso il CPUPool
}