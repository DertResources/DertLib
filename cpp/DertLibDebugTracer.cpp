#include "../include/DertLibDebugTracer.h"
#include "wpi/system/Errors.hpp"
#include <stdexcept>
#include <wpi/util/Logger.hpp>

#ifdef DERT_DEBUG_TRACER_FLAG
#if DERT_DEBUG_TRACER_FLAG == 0

    namespace dlib
    {
        TracerScopeInfo::TracerScopeInfo(std::string _scopeName, uint32_t _lineNumber, std::string _filename)
        : scopeName{_scopeName}
        , lineNumber{_lineNumber}
        {
            static std::string rootDirName = "src";

            std::string::size_type pos1 = _filename.find('\\' + rootDirName + '\\');
            if(pos1 != std::string::npos)
            {
                uint32_t startlen = pos1 + rootDirName.size() + 2;
                filename = _filename.substr(startlen, _filename.size()-startlen);
                return;
            };

            std::string::size_type pos2 = _filename.find('/' + rootDirName + '/');
            if(pos2 != std::string::npos)
            {
                uint32_t startlen = pos2 + rootDirName.size() + 2;
                filename = _filename.substr(startlen, _filename.size()-startlen);
                return;
            }

            std::cout << "DEBUG TRACER FAILURE: Root directory not found" << std::endl;
        }

        std::string TracerScopeInfo::ToString()
        {
            return scopeName + ": line=" + std::to_string(lineNumber) + " File=" + filename;
        }

        std::string TracerScopeInfo::GetFilename()
        {
            return filename;
        }

        uint32_t TracerScopeInfo::GetLine()
        {
            return lineNumber;
        }

        DebugTracer::DebugTracer()
        {
            scopeStack.reserve(reservedStackDepth);
        }

        void DebugTracer::ThrowError(std::string errorMessage)
        {
            std::string message;
            for(TracerScopeInfo* curScope : scopeStack)
            {
                if(curScope)
                    message += "> " + curScope->ToString() + '\n';
                else
                    throw std::runtime_error("invalid ptr");
            }
        #ifdef _IS_SIMULATION
            std::cout << message + errorMessage << std::endl;
        #else
            WPILIB_ReportError(wpi::warn::Warning, "{}", message+errorMessage);
        #endif
            // wpi::ReportError(wpi::err::Error, scopeStack.back()->GetFilename().c_str(), scopeStack.back()->GetLine(), "", "{}", message+errorMessage);

            throw std::runtime_error(errorMessage);
        }

        bool DebugTracer::PrintWarning(std::string warningMessage)
        {
            std::string message;
            for(TracerScopeInfo* curScope : scopeStack)
            {
                if(curScope)
                    message += "> " + curScope->ToString() + '\n';
                else
                    return false;
            }
        #ifdef _IS_SIMULATION
            std::cout << message + warningMessage << std::endl;
        #else
            WPILIB_ReportError(wpi::warn::Warning, "{}", message);
        #endif
            return true;
        }

        bool DebugTracer::PrintDebug(std::string debugMessage)
        {
        #ifdef _IS_SIMULATION
            std::cout << debugMessage << std::endl;
        #else
            wpi::util::print("{}", debugMessage);
        #endif
            return true;
        }

        void DebugTracer::AddScope(TracerScopeInfo* ptr)
        {
            scopeStack.push_back(ptr);
        }

        void DebugTracer::RemoveLastScope()
        {
            scopeStack.pop_back();
        }

        DebugTracer& DebugTracer::GetInstance()
        {
            static DebugTracer Instance;
            return Instance;
        }

        TracerScope_Guard::TracerScope_Guard(std::unique_ptr<TracerScopeInfo>& ptr)
        {
            DebugTracer::GetInstance().AddScope(ptr.get());
        }

        TracerScope_Guard::~TracerScope_Guard()
        {
            DebugTracer::GetInstance().RemoveLastScope();
        }

    } // namespace: dlib

#endif
#endif