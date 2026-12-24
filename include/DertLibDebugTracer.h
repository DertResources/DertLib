#pragma once

#include <memory>
#include <vector>
#include <string>
#include <iostream>
#include "../include/DertlibConfig.h"
#include <wpi/util/Logger.hpp>
#include <wpi/system/Errors.hpp>
#include <wpi/util/print.hpp>

#ifdef DISABLE_DEBUG_TRACER
    #define DERT_DEBUG_TRACER "DertLib/include/DertLibDebugTracer.h"
    #define DERT_DEBUG_TRACER_FLAG 255
#endif

#ifndef DERT_DEBUG_TRACER
    #define DERT_DEBUG_TRACER "DertLib/include/DertLibDebugTracer.h"
    #define DERT_DEBUG_TRACER_FLAG 0
    namespace dlib
    {

    class TracerScopeInfo
    {
    public:
        TracerScopeInfo(std::string _scopeName, uint32_t _lineNumber, std::string _filename);

        std::string ToString();

        std::string GetFilename();

        uint32_t GetLine();
    private:
        std::string scopeName;
        std::string filename;
        uint32_t lineNumber;
        static std::string rootDirName;
    };

    class DebugTracer
    {
    public:
        DebugTracer();

        void ThrowError(std::string errorMessage);

        bool PrintWarning(std::string warningMessage);

        bool PrintDebug(std::string debugMessage);

        void AddScope(TracerScopeInfo* ptr);
        
        void RemoveLastScope();
        
        wpi::util::Logger logger;

        static DebugTracer& GetInstance();

    private:
        constexpr static uint8_t reservedStackDepth = 10;
        std::vector<TracerScopeInfo*> scopeStack;
    };

    class TracerScope_Guard
    {
    public:
        TracerScope_Guard(std::unique_ptr<TracerScopeInfo>& ptr);

        ~TracerScope_Guard();

        TracerScope_Guard(const TracerScope_Guard& other) = delete;
        TracerScope_Guard(TracerScope_Guard&& other) = delete;
        TracerScope_Guard& operator=(const TracerScope_Guard& other)  = delete;
        TracerScope_Guard& operator=(TracerScope_Guard&& other) = delete;
    };

    #define SCOPE_TRACE(SCOPE_NAME)                                                                                        \
    std::unique_ptr<TracerScopeInfo> _localTraceGuard = std::make_unique<TracerScopeInfo>(SCOPE_NAME, __LINE__, __FILE__); \
    [[maybe_unused]] TracerScope_Guard _traceGuard(_localTraceGuard)

    #define THROW_ERROR(ERROR_MSG) \
    dlib::DebugTracer::GetInstance().ThrowError(ERROR_MSG)

    #define DISPLAY_WARNING(WARNING_MSG) \
    dlib::DebugTracer::GetInstance().PrintWarning(WARNING_MSG)

    #define DISPLAY_DEBUG(DEBUG_MSG) \
    dlib::DebugTracer::GetInstance().PrintDebug(DEBUG_MSG)

    }; // namespace: dlib

#else
    #include DERT_DEBUG_TRACER

    #define SCOPE_TRACE(SCOPE_NAME)

    #define THROW_ERROR(ERROR_MSG)
    
    #define DISPLAY_WARNING(WARNING_MSG)
    
    #define DISPLAY_DEBUG(DEBUG_MSG)

#endif