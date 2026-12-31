//
// Generated file, do not edit! Created by opp_msgtool 6.5 from Process.msg.
//

// Disable warnings about unused variables, empty switch stmts, etc:
#ifdef _MSC_VER
#  pragma warning(disable:4101)
#  pragma warning(disable:4065)
#endif

#if defined(__clang__)
#  pragma clang diagnostic ignored "-Wshadow"
#  pragma clang diagnostic ignored "-Wconversion"
#  pragma clang diagnostic ignored "-Wunused-parameter"
#  pragma clang diagnostic ignored "-Wc++98-compat"
#  pragma clang diagnostic ignored "-Wunreachable-code-break"
#  pragma clang diagnostic ignored "-Wold-style-cast"
#elif defined(__GNUC__)
#  pragma GCC diagnostic ignored "-Wshadow"
#  pragma GCC diagnostic ignored "-Wconversion"
#  pragma GCC diagnostic ignored "-Wunused-parameter"
#  pragma GCC diagnostic ignored "-Wold-style-cast"
#  pragma GCC diagnostic ignored "-Wsuggest-attribute=noreturn"
#  pragma GCC diagnostic ignored "-Wfloat-conversion"
#endif

#include <iostream>
#include <sstream>
#include <memory>
#include <type_traits>
#include "Process_m.h"

namespace omnetpp {

// Template pack/unpack rules. They are declared *after* a1l type-specific pack functions for multiple reasons.
// They are in the omnetpp namespace, to allow them to be found by argument-dependent lookup via the cCommBuffer argument

// Packing/unpacking an std::vector
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<T,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++)
        doParsimPacking(buffer, v[i]);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<T,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++)
        doParsimUnpacking(buffer, v[i]);
}

// std::vector<bool> elements are proxy objects (also for const access in libc++), so pack/unpack via a temporary
template<typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::vector<bool,A>& v)
{
    int n = v.size();
    doParsimPacking(buffer, n);
    for (int i = 0; i < n; i++) {
        bool x = v[i];
        doParsimPacking(buffer, x);
    }
}

template<typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::vector<bool,A>& v)
{
    int n;
    doParsimUnpacking(buffer, n);
    v.resize(n);
    for (int i = 0; i < n; i++) {
        bool x;
        doParsimUnpacking(buffer, x);
        v[i] = x;
    }
}

// Packing/unpacking an std::list
template<typename T, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::list<T,A>& l)
{
    doParsimPacking(buffer, (int)l.size());
    for (typename std::list<T,A>::const_iterator it = l.begin(); it != l.end(); ++it)
        doParsimPacking(buffer, (T&)*it);
}

template<typename T, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::list<T,A>& l)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        l.push_back(T());
        doParsimUnpacking(buffer, l.back());
    }
}

// Packing/unpacking an std::set
template<typename T, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::set<T,Tr,A>& s)
{
    doParsimPacking(buffer, (int)s.size());
    for (typename std::set<T,Tr,A>::const_iterator it = s.begin(); it != s.end(); ++it)
        doParsimPacking(buffer, *it);
}

template<typename T, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::set<T,Tr,A>& s)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        T x;
        doParsimUnpacking(buffer, x);
        s.insert(x);
    }
}

// Packing/unpacking an std::map
template<typename K, typename V, typename Tr, typename A>
void doParsimPacking(omnetpp::cCommBuffer *buffer, const std::map<K,V,Tr,A>& m)
{
    doParsimPacking(buffer, (int)m.size());
    for (typename std::map<K,V,Tr,A>::const_iterator it = m.begin(); it != m.end(); ++it) {
        doParsimPacking(buffer, it->first);
        doParsimPacking(buffer, it->second);
    }
}

template<typename K, typename V, typename Tr, typename A>
void doParsimUnpacking(omnetpp::cCommBuffer *buffer, std::map<K,V,Tr,A>& m)
{
    int n;
    doParsimUnpacking(buffer, n);
    for (int i = 0; i < n; i++) {
        K k; V v;
        doParsimUnpacking(buffer, k);
        doParsimUnpacking(buffer, v);
        m[k] = v;
    }
}

// Default pack/unpack function for arrays
template<typename T>
void doParsimArrayPacking(omnetpp::cCommBuffer *b, const T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimPacking(b, t[i]);
}

template<typename T>
void doParsimArrayUnpacking(omnetpp::cCommBuffer *b, T *t, int n)
{
    for (int i = 0; i < n; i++)
        doParsimUnpacking(b, t[i]);
}

// Default rule to prevent compiler from choosing base class' doParsimPacking() function
template<typename T>
void doParsimPacking(omnetpp::cCommBuffer *, const T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimPacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

template<typename T>
void doParsimUnpacking(omnetpp::cCommBuffer *, T& t)
{
    throw omnetpp::cRuntimeError("Parsim error: No doParsimUnpacking() function for type %s", omnetpp::opp_typename(typeid(t)));
}

}  // namespace omnetpp


// Returns the string form of t produced by operator<<, or the given fallback string if there is no operator<<.
// (The fallback should be "" for compound types, whose fields can be displayed, and "(unprintable)" otherwise.)
template<typename T>
std::string toStringIfPrintable(const T& t, const char *fallback) {
    if constexpr (omnetpp::internal::is_printable<T>::value) {
        std::ostringstream os;
        os << t;
        return os.str();
    }
    return fallback;
}

template<typename T>
bool fromStringIfExtractable(T& t, const char *s) {
    if constexpr (omnetpp::internal::is_extractable<T>::value) {
        std::istringstream is(s);
        is >> t;
        return true;
    }
    return false;
}

namespace project_19 {

Register_Class(Process)

Process::Process(const char *name, short kind) : ::omnetpp::cPacket(name, kind)
{
}

Process::Process(const Process& other) : ::omnetpp::cPacket(other)
{
    copy(other);
}

Process::~Process()
{
}

Process& Process::operator=(const Process& other)
{
    if (this == &other) return *this;
    ::omnetpp::cPacket::operator=(other);
    copy(other);
    return *this;
}

void Process::copy(const Process& other)
{
    this->burst_duration = other.burst_duration;
    this->IO_service_time = other.IO_service_time;
    this->burst_executed = other.burst_executed;
    this->process_class = other.process_class;
    this->arrival_time = other.arrival_time;
    this->queue_entering_time = other.queue_entering_time;
}

void Process::parsimPack(omnetpp::cCommBuffer *b) const
{
    ::omnetpp::cPacket::parsimPack(b);
    doParsimPacking(b,this->burst_duration);
    doParsimPacking(b,this->IO_service_time);
    doParsimPacking(b,this->burst_executed);
    doParsimPacking(b,this->process_class);
    doParsimPacking(b,this->arrival_time);
    doParsimPacking(b,this->queue_entering_time);
}

void Process::parsimUnpack(omnetpp::cCommBuffer *b)
{
    ::omnetpp::cPacket::parsimUnpack(b);
    doParsimUnpacking(b,this->burst_duration);
    doParsimUnpacking(b,this->IO_service_time);
    doParsimUnpacking(b,this->burst_executed);
    doParsimUnpacking(b,this->process_class);
    doParsimUnpacking(b,this->arrival_time);
    doParsimUnpacking(b,this->queue_entering_time);
}

double Process::getBurst_duration() const
{
    return this->burst_duration;
}

void Process::setBurst_duration(double burst_duration)
{
    this->burst_duration = burst_duration;
}

double Process::getIO_service_time() const
{
    return this->IO_service_time;
}

void Process::setIO_service_time(double IO_service_time)
{
    this->IO_service_time = IO_service_time;
}

int Process::getBurst_executed() const
{
    return this->burst_executed;
}

void Process::setBurst_executed(int burst_executed)
{
    this->burst_executed = burst_executed;
}

int Process::getProcess_class() const
{
    return this->process_class;
}

void Process::setProcess_class(int process_class)
{
    this->process_class = process_class;
}

double Process::getArrival_time() const
{
    return this->arrival_time;
}

void Process::setArrival_time(double arrival_time)
{
    this->arrival_time = arrival_time;
}

double Process::getQueue_entering_time() const
{
    return this->queue_entering_time;
}

void Process::setQueue_entering_time(double queue_entering_time)
{
    this->queue_entering_time = queue_entering_time;
}

class ProcessDescriptor : public omnetpp::cClassDescriptor
{
  private:
    mutable const char **propertyNames;
    enum FieldConstants {
        FIELD_burst_duration,
        FIELD_IO_service_time,
        FIELD_burst_executed,
        FIELD_process_class,
        FIELD_arrival_time,
        FIELD_queue_entering_time,
    };
  public:
    ProcessDescriptor();
    virtual ~ProcessDescriptor();

    virtual bool doesSupport(omnetpp::cObject *obj) const override;
    virtual const char **getPropertyNames() const override;
    virtual const char *getProperty(const char *propertyName) const override;
    virtual std::string getValueAsString(omnetpp::any_ptr object) const override;
    virtual void setValueAsString(omnetpp::any_ptr object, const char *value) const override;
    virtual int getFieldCount() const override;
    virtual const char *getFieldName(int field) const override;
    virtual int findField(const char *fieldName) const override;
    virtual unsigned int getFieldTypeFlags(int field) const override;
    virtual const char *getFieldTypeString(int field) const override;
    virtual const char **getFieldPropertyNames(int field) const override;
    virtual const char *getFieldProperty(int field, const char *propertyName) const override;
    virtual int getFieldArraySize(omnetpp::any_ptr object, int field) const override;
    virtual void setFieldArraySize(omnetpp::any_ptr object, int field, int size) const override;

    virtual const char *getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const override;
    virtual std::string getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const override;
    virtual omnetpp::cValue getFieldValue(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const override;

    virtual const char *getFieldStructName(int field) const override;
    virtual omnetpp::any_ptr getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const override;
    virtual void setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const override;
};

Register_ClassDescriptor(ProcessDescriptor)

ProcessDescriptor::ProcessDescriptor() : omnetpp::cClassDescriptor(omnetpp::opp_typename(typeid(project_19::Process)), "omnetpp::cPacket")
{
    propertyNames = nullptr;
}

ProcessDescriptor::~ProcessDescriptor()
{
    delete[] propertyNames;
}

bool ProcessDescriptor::doesSupport(omnetpp::cObject *obj) const
{
    return dynamic_cast<Process *>(obj)!=nullptr;
}

const char **ProcessDescriptor::getPropertyNames() const
{
    if (!propertyNames) {
        static const char *names[] = {  nullptr };
        omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
        const char **baseNames = base ? base->getPropertyNames() : nullptr;
        propertyNames = mergeLists(baseNames, names);
    }
    return propertyNames;
}

const char *ProcessDescriptor::getProperty(const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? base->getProperty(propertyName) : nullptr;
}

std::string ProcessDescriptor::getValueAsString(omnetpp::any_ptr object) const
{
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    return ((cObject*)pp)->str();
}

void ProcessDescriptor::setValueAsString(omnetpp::any_ptr object, const char *value) const
{
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    if (!fromStringIfExtractable(*pp, value))
        cClassDescriptor::setValueAsString(object, value);
}

int ProcessDescriptor::getFieldCount() const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    return base ? 6+base->getFieldCount() : 6;
}

unsigned int ProcessDescriptor::getFieldTypeFlags(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeFlags(field);
        field -= base->getFieldCount();
    }
    static unsigned int fieldTypeFlags[] = {
        FD_ISEDITABLE,    // FIELD_burst_duration
        FD_ISEDITABLE,    // FIELD_IO_service_time
        FD_ISEDITABLE,    // FIELD_burst_executed
        FD_ISEDITABLE,    // FIELD_process_class
        FD_ISEDITABLE,    // FIELD_arrival_time
        FD_ISEDITABLE,    // FIELD_queue_entering_time
    };
    return (field >= 0 && field < 6) ? fieldTypeFlags[field] : 0;
}

const char *ProcessDescriptor::getFieldName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldName(field);
        field -= base->getFieldCount();
    }
    static const char *fieldNames[] = {
        "burst_duration",
        "IO_service_time",
        "burst_executed",
        "process_class",
        "arrival_time",
        "queue_entering_time",
    };
    return (field >= 0 && field < 6) ? fieldNames[field] : nullptr;
}

int ProcessDescriptor::findField(const char *fieldName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    int baseIndex = base ? base->getFieldCount() : 0;
    if (strcmp(fieldName, "burst_duration") == 0) return baseIndex + 0;
    if (strcmp(fieldName, "IO_service_time") == 0) return baseIndex + 1;
    if (strcmp(fieldName, "burst_executed") == 0) return baseIndex + 2;
    if (strcmp(fieldName, "process_class") == 0) return baseIndex + 3;
    if (strcmp(fieldName, "arrival_time") == 0) return baseIndex + 4;
    if (strcmp(fieldName, "queue_entering_time") == 0) return baseIndex + 5;
    return base ? base->findField(fieldName) : -1;
}

const char *ProcessDescriptor::getFieldTypeString(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldTypeString(field);
        field -= base->getFieldCount();
    }
    static const char *fieldTypeStrings[] = {
        "double",    // FIELD_burst_duration
        "double",    // FIELD_IO_service_time
        "int",    // FIELD_burst_executed
        "int",    // FIELD_process_class
        "double",    // FIELD_arrival_time
        "double",    // FIELD_queue_entering_time
    };
    return (field >= 0 && field < 6) ? fieldTypeStrings[field] : nullptr;
}

const char **ProcessDescriptor::getFieldPropertyNames(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldPropertyNames(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

const char *ProcessDescriptor::getFieldProperty(int field, const char *propertyName) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldProperty(field, propertyName);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    }
}

int ProcessDescriptor::getFieldArraySize(omnetpp::any_ptr object, int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldArraySize(object, field);
        field -= base->getFieldCount();
    }
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    switch (field) {
        default: return 0;
    }
}

void ProcessDescriptor::setFieldArraySize(omnetpp::any_ptr object, int field, int size) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldArraySize(object, field, size);
            return;
        }
        field -= base->getFieldCount();
    }
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set array size of field %d of class 'Process'", field);
    }
}

const char *ProcessDescriptor::getFieldDynamicTypeString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldDynamicTypeString(object,field,i);
        field -= base->getFieldCount();
    }
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    switch (field) {
        default: return nullptr;
    }
}

std::string ProcessDescriptor::getFieldValueAsString(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValueAsString(object,field,i);
        field -= base->getFieldCount();
    }
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    switch (field) {
        case FIELD_burst_duration: return double2string(pp->getBurst_duration());
        case FIELD_IO_service_time: return double2string(pp->getIO_service_time());
        case FIELD_burst_executed: return long2string(pp->getBurst_executed());
        case FIELD_process_class: return long2string(pp->getProcess_class());
        case FIELD_arrival_time: return double2string(pp->getArrival_time());
        case FIELD_queue_entering_time: return double2string(pp->getQueue_entering_time());
        default: return "";
    }
}

void ProcessDescriptor::setFieldValueAsString(omnetpp::any_ptr object, int field, int i, const char *value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValueAsString(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    switch (field) {
        case FIELD_burst_duration: pp->setBurst_duration(string2double(value)); break;
        case FIELD_IO_service_time: pp->setIO_service_time(string2double(value)); break;
        case FIELD_burst_executed: pp->setBurst_executed(string2long(value)); break;
        case FIELD_process_class: pp->setProcess_class(string2long(value)); break;
        case FIELD_arrival_time: pp->setArrival_time(string2double(value)); break;
        case FIELD_queue_entering_time: pp->setQueue_entering_time(string2double(value)); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'Process'", field);
    }
}

omnetpp::cValue ProcessDescriptor::getFieldValue(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldValue(object,field,i);
        field -= base->getFieldCount();
    }
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    switch (field) {
        case FIELD_burst_duration: return pp->getBurst_duration();
        case FIELD_IO_service_time: return pp->getIO_service_time();
        case FIELD_burst_executed: return pp->getBurst_executed();
        case FIELD_process_class: return pp->getProcess_class();
        case FIELD_arrival_time: return pp->getArrival_time();
        case FIELD_queue_entering_time: return pp->getQueue_entering_time();
        default: throw omnetpp::cRuntimeError("Cannot return field %d of class 'Process' as cValue -- field index out of range?", field);
    }
}

void ProcessDescriptor::setFieldValue(omnetpp::any_ptr object, int field, int i, const omnetpp::cValue& value) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldValue(object, field, i, value);
            return;
        }
        field -= base->getFieldCount();
    }
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    switch (field) {
        case FIELD_burst_duration: pp->setBurst_duration(value.doubleValue()); break;
        case FIELD_IO_service_time: pp->setIO_service_time(value.doubleValue()); break;
        case FIELD_burst_executed: pp->setBurst_executed(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_process_class: pp->setProcess_class(omnetpp::checked_int_cast<int>(value.intValue())); break;
        case FIELD_arrival_time: pp->setArrival_time(value.doubleValue()); break;
        case FIELD_queue_entering_time: pp->setQueue_entering_time(value.doubleValue()); break;
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'Process'", field);
    }
}

const char *ProcessDescriptor::getFieldStructName(int field) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructName(field);
        field -= base->getFieldCount();
    }
    switch (field) {
        default: return nullptr;
    };
}

omnetpp::any_ptr ProcessDescriptor::getFieldStructValuePointer(omnetpp::any_ptr object, int field, int i) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount())
            return base->getFieldStructValuePointer(object, field, i);
        field -= base->getFieldCount();
    }
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    switch (field) {
        default: return omnetpp::any_ptr(nullptr);
    }
}

void ProcessDescriptor::setFieldStructValuePointer(omnetpp::any_ptr object, int field, int i, omnetpp::any_ptr ptr) const
{
    omnetpp::cClassDescriptor *base = getBaseClassDescriptor();
    if (base) {
        if (field < base->getFieldCount()){
            base->setFieldStructValuePointer(object, field, i, ptr);
            return;
        }
        field -= base->getFieldCount();
    }
    Process *pp = omnetpp::fromAnyPtr<Process>(object); (void)pp;
    switch (field) {
        default: throw omnetpp::cRuntimeError("Cannot set field %d of class 'Process'", field);
    }
}

}  // namespace project_19

namespace omnetpp {

}  // namespace omnetpp

