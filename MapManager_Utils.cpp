#include "pch.h"
#include <plog/Initializers/RollingFileInitializer.h>

#include "MapManager_Utils.h"
#include "MapManagerException.h"
#include "Utils.h"

namespace TheWorld_MapManager
{
    size_t limiter::s_concurrentExecutions = 0;
    std::recursive_mutex limiter::s_mtx;
    std::queue<limiter*> limiter::s_waiting;

    limiter::limiter(size_t maxConcurrentExecutions)
    {
        {
            std::lock_guard<std::recursive_mutex> lock(s_mtx);
            if (s_concurrentExecutions < maxConcurrentExecutions)
            {
                s_concurrentExecutions++;
                return;
            }
            else
                s_waiting.push(this);
        }

        while (true)
        {
            s_mtx.lock();
            while (s_concurrentExecutions >= maxConcurrentExecutions)
            {
                s_mtx.unlock();
                tw_sleep_ms(1);
                s_mtx.lock();
            }
            // s_concurrentExecutions is less than maxConcurrentExecutions and the mutex is locked
            if (s_waiting.front() == this)
            {
                // it's my turn
                s_waiting.pop();
                s_concurrentExecutions++;
                s_mtx.unlock();
                break;
            }
            s_mtx.unlock();
            tw_sleep_ms(1);
        }
    }

    limiter::~limiter()
    {
        //std::lock_guard<std::recursive_mutex> lock(s_mtx);
        //if (s_concurrentExecutions > 0)
            s_concurrentExecutions--;
    }
    
    std::string ToString(GUID* guid)
    {
        return tw_guid_to_string(guid);
    }

    std::string getModuleLoadPath(void)
	{
        return TheWorld_Utils::getModuleLoadPath();
	}

    void MapManagerUtils::staticInit(const char* logPath, plog::Severity sev, plog::IAppender* appender)
    {
        if (appender != nullptr && appender == plog::get())
        {
            // The shared plog logger has already been initialized by the host application.
            plog::get()->setMaxSeverity(sev);
            return;
        }
        if (appender == nullptr)
        {
            if (logPath != nullptr)
                plog::init(sev, logPath, 10000000, 3).setMaxSeverity(sev);
            else
                plog::init(sev).setMaxSeverity(sev);
        }
        else
            plog::init(sev, appender).setMaxSeverity(sev);

        PLOG(plog::get()->getMaxSeverity()) << "***************";
        PLOG(plog::get()->getMaxSeverity()) << "Log initilized!";
        PLOG(plog::get()->getMaxSeverity()) << "***************";
    }

    void MapManagerUtils::staticDeinit(void)
    {
        PLOG(plog::get()->getMaxSeverity()) << "*****************";
        PLOG(plog::get()->getMaxSeverity()) << "Log Terminated!";
        PLOG(plog::get()->getMaxSeverity()) << "*****************";
    }
        
    MapManagerUtils::~MapManagerUtils(void)
    {
        //PLOG_INFO << "*****************";
        //PLOG_INFO << "Log Terminated!";
        //PLOG_INFO << "*****************";
    }
}