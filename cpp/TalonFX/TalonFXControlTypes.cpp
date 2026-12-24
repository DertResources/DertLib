#include "../../include/TalonFX/TalonFXMotorGroup.h"

namespace dlib::TalonFX 
{

// Duty Cycle Control // // // // // // // // // // // // // // // // // // //

DutyCycleControl::DutyCycleControl(TalonFX::DutyCycleCreateInfo createInfo)
: BaseTalonFXMotor(createInfo, 0)
{
    SCOPE_TRACE("DutyCycleControl::DutyCycleControl");
    ControlObj.WithEnableFOC(createInfo.enableFOC);
}

void DutyCycleControl::UpdateControl()
{
    SCOPE_TRACE("DutyCycleControl::UpdateControl");
    ControlObj.WithOutput(*savedCreateInfo.dutyCycleCallback);
}

// Velocity Control // // // // // // // // // // // // // // // // // // //

VelocityControl::VelocityControl(TalonFX::VelocityCreateInfo createInfo)
: BaseTalonFXMotor(createInfo, AngularVel(0))
, PidHandler(BaseTalonFXMotor::talonConfigurator,
             savedCreateInfo.slotList,
             savedCreateInfo.selectedSlot,
             ControlObj)
{
    SCOPE_TRACE("VelocityControl::VelocityControl");
    isFFEnabled = savedCreateInfo.FF != nullptr;
    ControlObj.WithEnableFOC(savedCreateInfo.enableFOC);
    ControlObj.WithAcceleration(savedCreateInfo.acceleration);
    ControlObj.WithUpdateFreqHz(savedCreateInfo.updateFrequency);
    ControlObj.WithUseTimesync(savedCreateInfo.useTimeSync);


    if(isFFEnabled)
        ControlObj.WithFeedForward(*savedCreateInfo.FF);
}

void VelocityControl::UpdateControl()
{
    SCOPE_TRACE("VelocityControl::UpdateControl");
    PollPidUpdate();
    
    if(isFFEnabled) ControlObj.WithFeedForward(*savedCreateInfo.FF);   

    ControlObj.WithVelocity(AngularVel(*savedCreateInfo.targetVelocity/60));
}

// Follower Control // // // // // // // // // // // // // // // // // // //

FollowerControl::FollowerControl(TalonFX::FollowerCreateInfo createInfo)
: BaseTalonFXMotor(createInfo, createInfo.leaderID)
{
    SCOPE_TRACE("FollowerControl::FollowerControl");
    activeControlLoop = false;
    ControlObj.WithUpdateFreqHz(savedCreateInfo.updateFrequency);
}
// no op
void FollowerControl::UpdateControl()
{
    SCOPE_TRACE("FollowerControl::UpdateControl");
}

}; //namespace dlib::TalonFX