#pragma once

// Std
#include <optional>
#include <cstdint>

// Frc
#include <wpi/util/Alert.hpp>
#include <wpi/hardware/bus/CANPort.hpp>

// Rev
#include <rev/SparkMax.h>
#include <rev/config/SparkMaxConfig.h>
#include <rev/SparkRelativeEncoder.h>
#include <rev/SparkBase.h>

#include "DertLib/include/DertlibDebugTracer.h"

namespace dlib {
    
/** Create info for SparkMax motor */
struct SparkMaxMotorCreateInfo
{
    // Motor Properties
    wpi::CANPort CANPort = wpi::CANPort::CAN_S0;
    int deviceID = 0;
    std::string displayName;
    bool isReversed = false;
    uint8_t smartCurrentLimit = 15;
    double secondaryCurrentLimit = 15;
    double openLoopRampRate = 0.00000001;
    // Simulink Port Pointers
    double* dutyCycleCallback = nullptr;
    double* velocityCallback = nullptr;
    double* positionCallback = nullptr;
    rev::spark::SparkMax::MotorType motorType = rev::spark::SparkMax::MotorType::kBrushless;

    static SparkMaxMotorCreateInfo getDefaultCreateInfo();

    /** Modify Create Info @param _IN_CANPort New CAN port value @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetCANPort(wpi::CANPort _IN_CANPort);

    /** Modify Create Info @param _IN_deviceID New device ID value @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetDeviceID(int _IN_deviceID);

    /** Modify Create Info @param _IN_isReversed New motor reversal value @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetIsReversed(bool _IN_isReversed);
    

    /** Modify Create Info @param _IN_smartCurrentLimit New smart current limit value @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetSmartCurrentLimit(uint8_t _IN_smartCurrentLimit);


    /** Modify Create Info @param _IN_secondaryCurrentLimit New secondary current limit value @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetSecondaryCurrentLimit(double _IN_secondaryCurrentLimit);


    /** Modify Create Info @param _IN_openLoopRampRate New open loop ramp rate value @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetOpenLoopRampRate(double _IN_openLoopRampRate);
  

    /** Modify Create Info @param _IN_dutyCycleCallback New dutycycle callback pointer @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetDutyCycleCallback(double* _IN_dutyCycleCallback);
  
    
    /** Modify Create Info @param _IN_velocityCallback New angular velocity callback pointer @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetVelocityCallback(double* _IN_velocityCallback);
  
    
    /** Modify Create Info @param _IN_positionCallback New angular position callback pointer @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetPositionCallback(double* _IN_positionCallback);
   
    
    /** Modify Create Info @param _IN_motorType New motor type value @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetMotorType(rev::spark::SparkMax::MotorType _IN_motorType);

    /** Modify Create Info @param _IN_displayName New name of motor for alerts @return Modified copy of create info*/
    SparkMaxMotorCreateInfo SetDisplayName(std::string _IN_displayName);


    
};

/** A single SparkMax motor */
class SparkMaxMotor
{
public:
    /** Constructor for the SparkMax motor */
    SparkMaxMotor(SparkMaxMotorCreateInfo createInfo);

    /** Disable move constructor */
    SparkMaxMotor(SparkMaxMotor&& other) noexcept;

    // // // // // // // // // // // // // //

    /** Callback for getting position of motor */
    void SendPositionToSLCallback();

    /** Callback for getting velocity of motor */
    void SendVelocityToSLCallback();

    /** Callback for setting duty cycle of motor */
    void FetchDutyCycleFromSLCallback();

    // // // // // // // // // // // // // //

    /** Set duty cycle of motor */
    void SetDutyCycle(double DC);  

    /** Set brake mode of motor */
    void SetBrakeMode(bool isBrakeMode);

    /** Stop motor */
    void StopMotor();

    /** Infers if the motor is connected based on errors */
    void UpdateCANConnectionAlert();

    /** Create info for this motor */
    SparkMaxMotorCreateInfo finalCreateInfo{};

private:
    /** Motor controller object
     * @warning This object has its copy and move constructors disabled
     */
    rev::spark::SparkMax sparkMax;

    /** Internal Encode Object
     * @warning This object has its copy and move constructors disabled
     * @warning This object is only filled when either velocityCallback or positionCallback
     * are not nullptr 
     */
    std::optional<rev::spark::SparkRelativeEncoder> sparkRelEncoder;

    /** CAN connection warning */
    wpi::util::Alert disconectedCANAlert;
    
    /** Group name for all SparkMax CAN Alerts */
    static constexpr std::string_view alertGroupName = "CAN Connection Alerts";
};

};