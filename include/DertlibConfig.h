#pragma once

// check if has systemcode include
#if __has_include(<wpi/framework/RobotBase.hpp>)
    // Make "_WPILIB_CODE"
    #ifndef WPILIB_CODE
        #define _WPILIB_CODE
    #endif
    #include <wpi/framework/RobotBase.hpp>
    //check if is frc simulation
    #ifndef __FIRST_SYSTEMCORE__
        #ifndef _IS_SIMULATION
            #define _IS_SIMULATION
        #endif
    #else
        #ifndef _NOT_SIMULATION
            #define _NOT_SIMULATION
        #endif
    #endif
#else
    #ifndef _ROS2_Code
        #define _ROS2_Code
    #endif
#endif