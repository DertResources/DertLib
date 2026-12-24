#pragma once
// Just so intelisense can see the header and highlight correctly
#include "../../include/TalonFX/TalonFXPidHandler.h"

namespace dlib::TalonFX
{

template<PidControlType CtrlObj, class ControlCreateInfo>
PidHandler<CtrlObj, ControlCreateInfo>::PidHandler(
        ctre::phoenix6::configs::TalonFXConfigurator& _talonConfigurator,
        std::vector<SlotContainer<ControlCreateInfo>>& _slotConfigs,
        std::variant<int, double*> _selectedSlot,
        CtrlObj& _obj)
    : talonConfigurator{_talonConfigurator}
    , slotConfigs{_slotConfigs}
    , updatePidSlot(std::visit(overloads{
            [&](int i){_obj.WithSlot(i);  return false;},
            [&](double* i){slotUpdatePtr = i; return true;}
        },_selectedSlot))
    ,m_ctrlObj(_obj)
{
    SCOPE_TRACE("PidHandler::PidHandler");
    for(SlotContainer<ControlCreateInfo> slot : slotConfigs)
    {
        // create slot configuration
        SlotConfigurators.emplace_back();

        // Set up live update mappings
        if(slot.updatePID)
        {
            liveUpdateMapping.emplace_back();
            liveUpdateMapping.back().first = SlotConfigurators.size()-1;
            if(slot.P_Gain.index() == 1)
                liveUpdateMapping.back().second.push_back(
                    [this](size_t idx){SetPGain(idx);});
            
            if(slot.I_Gain.index() == 1)
                liveUpdateMapping.back().second.push_back(
                    [this](size_t idx){SetIGain(idx);});

            if(slot.D_Gain.index() == 1)
                liveUpdateMapping.back().second.push_back(
                    [this](size_t idx){SetDGain(idx);});

            if(liveUpdateMapping.back().second.size() == 0)
                liveUpdateMapping.pop_back();
        }

        // first initalization
        SetPGain(SlotConfigurators.size()-1);
        SetIGain(SlotConfigurators.size()-1);
        SetDGain(SlotConfigurators.size()-1);

        int slotIdx = slot.slotIndex;
        if(slotIdx < 0 || slotIdx > 2)
        {
            THROW_ERROR("DLIB::ERROR: TalonFX Pid slots must be [0,2]");
        }
        SlotConfigurators.back().SlotNumber = slotIdx;
        talonConfigurator.Apply(SlotConfigurators.back());
    }
}

template<PidControlType CtrlObj, class ControlCreateInfo>
double PidHandler<CtrlObj, ControlCreateInfo>::resolveGain(std::variant<double, double*> gain)
    {
        SCOPE_TRACE("PidHandler::resolveGain");
        return std::visit(overloads{
            [](double  gain){return gain;},
            [](double* gain){return *gain;},
            },
            gain
        );
    }

template<PidControlType CtrlObj, class ControlCreateInfo>
void PidHandler<CtrlObj, ControlCreateInfo>::SetPGain(size_t configuratorIndex)
{
    SCOPE_TRACE("PidHandler::SetPGain");
    SlotConfigurators[configuratorIndex]
        .WithKP(resolveGain(slotConfigs[configuratorIndex].P_Gain));
}

template<PidControlType CtrlObj, class ControlCreateInfo>
void PidHandler<CtrlObj, ControlCreateInfo>::SetIGain(size_t configuratorIndex)
{
    SCOPE_TRACE("PidHandler::SetIGain");
    SlotConfigurators[configuratorIndex]
        .WithKI(resolveGain(slotConfigs[configuratorIndex].I_Gain));
}

template<PidControlType CtrlObj, class ControlCreateInfo>
void PidHandler<CtrlObj, ControlCreateInfo>::SetDGain(size_t configuratorIndex)
{
    SCOPE_TRACE("PidHandler::SetDGain");
    SlotConfigurators[configuratorIndex]
        .WithKD(resolveGain(slotConfigs[configuratorIndex].D_Gain));
}

template<PidControlType CtrlObj, class ControlCreateInfo>
void PidHandler<CtrlObj, ControlCreateInfo>::PollPidUpdate()
{
    SCOPE_TRACE("PidHandler::PollPidUpdate");
    if(updatePidSlot)
        m_ctrlObj.WithSlot(static_cast<int>(*slotUpdatePtr));

    for(std::pair<int, std::vector<std::function<void(size_t)>>>& slot : liveUpdateMapping)
    {
        if(*slotConfigs[slot.first].updatePID != 0)
        {
            for(std::function<void(size_t)>& updateGain : slot.second)
            {
                updateGain(slot.first);
            }
            talonConfigurator.Apply(SlotConfigurators[slot.first]);
        }
    }
}


template <class Derived>
PidCreateInfo<Derived>::PidCreateInfo(const PidCreateInfo& other)
{
    SCOPE_TRACE("PidHandler::PidCreateInfo");
    slotList = other.slotList;
    selectedSlot = other.selectedSlot;
    Derived* selfPtr = static_cast<Derived*>(this);
    for (SlotContainer<Derived>& S : slotList)
        S.parentPtr = selfPtr;
}

template <class Derived>
PidCreateInfo<Derived>::PidCreateInfo(PidCreateInfo&& other) noexcept
{
    SCOPE_TRACE("PidHandler::PidCreateInfo");
    slotList = std::move(other.slotList);
    selectedSlot = std::move(other.selectedSlot);
    Derived* selfPtr = static_cast<Derived*>(this);
    for (SlotContainer<Derived>& S : slotList)
        S.parentPtr = selfPtr;
}

template <class Derived>
PidCreateInfo<Derived>& PidCreateInfo<Derived>::operator=(const PidCreateInfo& other)
{
    SCOPE_TRACE("PidHandler::operator=");
    if (this == &other) return *this;
    slotList = other.slotList;
    selectedSlot = other.selectedSlot;
    Derived* selfPtr = static_cast<Derived*>(this);
    for (SlotContainer<Derived>& S : slotList)
        S.parentPtr = selfPtr;
    return *this;
}

template <class Derived>
PidCreateInfo<Derived>& PidCreateInfo<Derived>::operator=(PidCreateInfo&& other) noexcept
{
    SCOPE_TRACE("PidHandler::operator=");
    if (this == &other) return *this;
    slotList = std::move(other.slotList);
    selectedSlot = std::move(other.selectedSlot);
    Derived* selfPtr = static_cast<Derived*>(this);
    for (SlotContainer<Derived>& S : slotList)
        S.parentPtr = selfPtr;
    return *this;
}


}; //namespace: dlib::TalonFX
