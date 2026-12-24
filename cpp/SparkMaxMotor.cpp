#include "../include/SparkMaxMotor.h"

/** constructor for the Kraken Talon */
dlib::SparkMaxMotor::SparkMaxMotor(SparkMaxMotorCreateInfo createInfo)
: sparkMax{createInfo.CANPort, createInfo.deviceID, createInfo.motorType},
  disconectedCANAlert{alertGroupName, createInfo.displayName, wpi::util::Alert::Level::HIGH }
{
    SCOPE_TRACE("SparkMaxMotor::SparkMaxMotor");
    rev::spark::SparkMaxConfig config{};
    config
        .Inverted(createInfo.isReversed)
        .SmartCurrentLimit(createInfo.smartCurrentLimit)
        .SecondaryCurrentLimit(createInfo.secondaryCurrentLimit)
        .OpenLoopRampRate(createInfo.openLoopRampRate);
    sparkMax.Configure(config,
                       rev::ResetMode::kResetSafeParameters,
                       rev::PersistMode::kNoPersistParameters);
    if(createInfo.velocityCallback != nullptr || createInfo.positionCallback != nullptr)
        sparkRelEncoder = sparkMax.GetEncoder();
    finalCreateInfo = createInfo;
}

/** Callback for getting position of motor */
void dlib::SparkMaxMotor::SendPositionToSLCallback()
{
    SCOPE_TRACE("SparkMaxMotor::SendPositionToSLCallback");
    *finalCreateInfo.positionCallback = sparkRelEncoder->GetPosition().Get();
}

/** Callback for getting velocity of motor */
void dlib::SparkMaxMotor::SendVelocityToSLCallback()
{
    SCOPE_TRACE("SparkMaxMotor::SendVelocityToSLCallback");
    *finalCreateInfo.velocityCallback = sparkRelEncoder->GetVelocity().Get();
}

/** Callback for setting duty cycle of motor */
void dlib::SparkMaxMotor::FetchDutyCycleFromSLCallback()
{
    SCOPE_TRACE("SparkMaxMotor::FetchDutyCycleFromSLCallback");
    sparkMax.SetThrottle(*finalCreateInfo.dutyCycleCallback);
}

/** Set brake mode of motor */
void dlib::SparkMaxMotor::SetBrakeMode(bool isBrakeMode)
{
    SCOPE_TRACE("SparkMaxMotor::SetBrakeMode");
    rev::spark::SparkMaxConfig config{};
    config.SetIdleMode((isBrakeMode) ?  rev::spark::SparkBaseConfig::IdleMode::kBrake :  rev::spark::SparkBaseConfig::IdleMode::kCoast );
    sparkMax.Configure(config,
                       rev::ResetMode::kNoResetSafeParameters,
                       rev::PersistMode::kNoPersistParameters);
}

/** Set duty cycle of motor */
void dlib::SparkMaxMotor::SetDutyCycle(double DC)
{
    SCOPE_TRACE("SparkMaxMotor::SetDutyCycle");
    sparkMax.SetThrottle(DC);
}

/** Stop motor */
void dlib::SparkMaxMotor::StopMotor()
{
    SCOPE_TRACE("SparkMaxMotor::StopMotor");
    sparkMax.StopMotor();
}

/** Infers if the motor is connected based on errors */
void dlib::SparkMaxMotor::UpdateCANConnectionAlert()
{
    SCOPE_TRACE("SparkMaxMotor::UpdateCANConnectionAlert");
    sparkMax.GetBusVoltage();
    rev::REVLibError lastError = sparkMax.GetLastError();
    disconectedCANAlert.Set(lastError != rev::REVLibError::kOk);
}

// Create info functions

dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::getDefaultCreateInfo()
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::getDefaultCreateInfo");
    SparkMaxMotorCreateInfo modifiedCreateInfo;
    return modifiedCreateInfo;
}

/** Modify Create Info @param _IN_CANPort New CAN port value @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetCANPort(wpi::CANPort _IN_CANPort)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetCanID");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.CANPort = _IN_CANPort;
    return modifiedCreateInfo;
}

/** Modify Create Info @param _IN_deviceID New device ID value @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetDeviceID(int _IN_deviceID)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetCanID");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.deviceID = _IN_deviceID;
    return modifiedCreateInfo;
}

/** Modify Create Info @param __IN__isReversed New motor reversal value @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetIsReversed(bool __IN__isReversed)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetIsReversed");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.isReversed = __IN__isReversed;
    return modifiedCreateInfo;
}

/** Modify Create Info @param __IN__smartCurrentLimit New smart current limit value @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetSmartCurrentLimit(uint8_t __IN__smartCurrentLimit)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetSmartCurrentLimit");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.smartCurrentLimit = __IN__smartCurrentLimit;
    return modifiedCreateInfo;
}

/** Modify Create Info @param __IN__secondaryCurrentLimit New secondary current limit value @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetSecondaryCurrentLimit(double __IN__secondaryCurrentLimit)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetSecondaryCurrentLimit");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.secondaryCurrentLimit = __IN__secondaryCurrentLimit;
    return modifiedCreateInfo;
}

/** Modify Create Info @param __IN__openLoopRampRate New open loop ramp rate value @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetOpenLoopRampRate(double __IN__openLoopRampRate)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetOpenLoopRampRate");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.openLoopRampRate = __IN__openLoopRampRate;
    return modifiedCreateInfo;
}


/** Modify Create Info @param __IN__dutyCycleCallback New dutycycle callback pointer @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetDutyCycleCallback(double* __IN__dutyCycleCallback)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetDutyCycleCallback");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.dutyCycleCallback = __IN__dutyCycleCallback;
    return modifiedCreateInfo;
}

/** Modify Create Info @param __IN__velocityCallback New angular velocity callback pointer @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetVelocityCallback(double* __IN__velocityCallback)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetVelocityCallback");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.velocityCallback = __IN__velocityCallback;
    return modifiedCreateInfo;
}

/** Modify Create Info @param __IN__positionCallback New angular position callback pointer @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetPositionCallback(double* __IN__positionCallback)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetPositionCallback");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.positionCallback = __IN__positionCallback;
    return modifiedCreateInfo;
}

/** Modify Create Info @param __IN__motorType New motor type value @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetMotorType(rev::spark::SparkMax::MotorType __IN__motorType)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetMotorType");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.motorType = __IN__motorType;
    return modifiedCreateInfo;
}

/** Modify Create Info @param __IN__displayName New name of motor for alerts @return Modified copy of create info*/
dlib::SparkMaxMotorCreateInfo dlib::SparkMaxMotorCreateInfo::SetDisplayName(std::string __IN__displayName)
{
    SCOPE_TRACE("SparkMaxMotorCreateInfo::SetDisplayName");
    SparkMaxMotorCreateInfo modifiedCreateInfo = *this;
    modifiedCreateInfo.displayName = __IN__displayName;
    return modifiedCreateInfo;
}
