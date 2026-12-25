#pragma once

// Frc
#include "wpi/telemetry/Telemetry.hpp"
#include "wpi/tunables/Tunable.hpp"
#include "wpi/tunables/Selectable.hpp"

#include "DertLib/include/DertlibDebugTracer.h"

namespace dlib {

/**
 * This class is not very useful, but the point is to take different data types
 * in and not have to look at documentation to find the setup for it, this should work
 * for most datatypes
 */
class DebugTools
{
public:
    template<typename T>
    typename std::enable_if<std::is_arithmetic<T>::value>::type
    static DebugPrintNumber(std::string_view keyName, T value)
    {
        wpi::telemetry::Log(keyName, std::to_string(value));
    }

    template<typename T>
    typename std::enable_if<std::is_arithmetic<T>::value>::type
    static DebugPrintNumberVector(std::string_view keyName, std::vector<T> vector)
    {
        std::vector<std::string> newVec;
        for(T element : vector)
            newVec.push_back(std::to_string(element));

        wpi::telemetry::LogArray(keyName, std::span<const std::string>(newVec.data(), newVec.size()));
    }
};

};