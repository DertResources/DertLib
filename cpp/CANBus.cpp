    #include "../include/CANBus.h"
    
    dlib::CANBus::CANBus(std::string _IN_CANBusName)
    : CANBusName{std::move(_IN_CANBusName)}
    , CTRE_CanBus{std::make_shared<ctre::phoenix6::CANBus>(_IN_CANBusName)}
    {
        SCOPE_TRACE("CANBus::CANBus");
    }
    
    dlib::CANBus::CANBus(const dlib::CANBus &obj)
    : CANBusName{obj.CANBusName}
    , CTRE_CanBus{obj.CTRE_CanBus}
    {
        SCOPE_TRACE("CANBus::CANBus");
    }

    dlib::CANBus::operator ctre::phoenix6::CANBus&() const
    {
        SCOPE_TRACE("CANBus::operator");
        return *CTRE_CanBus;
    }
