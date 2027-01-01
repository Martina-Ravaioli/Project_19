#include "Generator.h"

Define_Module(Generator); // Macro fondamentale per registrare il modulo

void Generator::initialize()
{
    // Registriamo il segnale per le statistiche
    createdSignal = registerSignal("created");
    // TODO: controllare che il nome "created" coincida esattamente con quello dichiarato nel NED con @signal[created].

    // Creaiamo il timer (self-message) che genererà il primo arrivo
    // il timer funziona come un evento (una "sveglia") per avviare il processo 
    // di creazione dei jobs
    timer = new cMessage("timer");

    // Leggiamo i parametri dall'INI
    double lambda = par("lambda");
    double meanInterarrival = 1.0 / lambda; // La media di Exp(λ) è 1/λ

    // Scheduliamo il primo evento di arrivo dopo un tempo esponenziale
    scheduleAt(simTime() + exponential(meanInterarrival), timer);
}

void Generator::handleMessage(cMessage *msg)
{
    // Questo modulo riceve solo i propri timer (self-message)
    if (msg != timer) {
        throw cRuntimeError("ArrivalGenerator: ricevuto un messaggio inatteso");
    }

    // Creiamo un nuovo Job
    Process *process = new Process("process");

    // Registriamo il timestamp di arrivo (arrival_time è double, non simtime_t)
    p->setArrival_time(simTime().dbl());  

    // burst_executed: 0 = nessun burst ancora eseguito
    p->setBurst_executed(0); 

    // Inizializziamo a 0 i campi che verranno valorizzati in seguito,
    p->setBurst_duration(0.0);
    p->setIO_service_time(0.0);
    p->setQueue_entering_time(0.0);

    // Classichifiamo il job: CPU-bound (1) o I/O-bound (2)
    double prob = par("p");
    if (uniform(0, 1) < prob) {
        p->setProcess_class(1); // CPU-bound
    } else {
        p->setProcess_class(2); // I/O-bound
    }

    // Registriamo il timestamp di arrivo per il calcolo del turnaround
    p->setArrivalTime(simTime());

    // Emettiamo il segnale statistico e inviamo il job al modulo successivo
    emit(createdSignal, 1L); // Emette il valore 1 (un job creato)
    send(p, "out");

    // Scheduling del prossimo arrivo
    double lambda = par("lambda");
    double meanInterarrival = 1.0 / lambda;
    scheduleAt(simTime() + exponential(meanInterarrival), timer);
}

void Generator::finish()
{
    // Pulizia: cancelliamo il timer se pendente
    cancelAndDelete(timer);
}