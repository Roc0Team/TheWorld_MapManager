#pragma once

#include "framework.h"

#include <string>
#include <exception>

using namespace std;

namespace TheWorld_MapManager
{
	class MapManagerException : public exception
	{
	public:
		THEWORLD_API MapManagerException(const char* function, const char* message = nullptr, const char* message2 = nullptr, int rc = 0)
		{ 
			string f = "";
			if (function != nullptr && strlen(function) > 0)
			{
				f = function;
				f += " - ";
			}

			m_exceptionName = "MapManagerException";
			if (message == nullptr || strlen(message) == 0)
				m_message = f + "MapManager Generic Exception - C++ Exception";
			else
			{
				if (message2 == nullptr || strlen(message2) == 0)
				{
					m_message = f + message;
				}
				else
				{
					m_message = f + message;
					m_message += " - ";
					m_message += message2;
					m_message += " - rc=";
					m_message += to_string(rc);
				}
			}
		};
		THEWORLD_API ~MapManagerException() override {};

		[[nodiscard]] const char* what() const throw () override
		{
			return m_message.c_str();
		}

		[[nodiscard]] const char* exceptionName() const
		{
			return m_exceptionName.c_str();
		}
	private:
		string m_message;
	
	protected:
		string m_exceptionName;
	};

	class MapManagerExceptionWrongInput : public MapManagerException
	{
	public:
		THEWORLD_API MapManagerExceptionWrongInput(const char* function, const char* message = nullptr) : MapManagerException(function, message)
		{
			m_exceptionName = "MapManagerExceptionWrongInput"; 
		};
	};

	class MapManagerExceptionUnexpectedError : public MapManagerException
	{
	public:
		THEWORLD_API MapManagerExceptionUnexpectedError(const char* function, const char* message = nullptr) : MapManagerException(function, message)
		{
			m_exceptionName = "MapManagerExceptionUnexpectedError"; 
		};
	};

	class MapManagerExceptionDuplicate : public MapManagerException
	{
	public:
		THEWORLD_API MapManagerExceptionDuplicate(const char* function, const char* message = nullptr) : MapManagerException(function, message)
		{
			m_exceptionName = "MapManagerExceptionDuplicate"; 
		};
	};

	class MapManagerExceptionDBException : public MapManagerException
	{
	public:
		THEWORLD_API MapManagerExceptionDBException(const char* function, const char* message = nullptr, const char* message2 = nullptr, int rc = 0) : MapManagerException(function, message, message2, rc)
		{
			m_exceptionName = "MapManagerExceptionDBException"; 
		};
	};

	class MapManagerExceptionDBExceptionNotImpl : public MapManagerExceptionDBException
	{
	public:
		THEWORLD_API MapManagerExceptionDBExceptionNotImpl(const char* function) : MapManagerExceptionDBException(function)
		{
			m_exceptionName = "MapManagerExceptionDBExceptionNotImpl";
		};
	};

	class MapManagerExceptionDBExceptionNotInitialized : public MapManagerExceptionDBException
	{
	public:
		THEWORLD_API MapManagerExceptionDBExceptionNotInitialized(const char* function) : MapManagerExceptionDBException(function)
		{
			m_exceptionName = "MapManagerExceptionDBExceptionNotInitialized";
		};
	};
}
