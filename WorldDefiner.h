#pragma once

#include <cstdint>
#include "Portability.h"
namespace TheWorld_MapManager
{
	enum class WDType
	{
		notSet = -1,
		elevator = 0,
		depressor = 1,
		flattener = 2
	};
	
	enum class WDFunctionType
	{
		notSet = -1,
		MaxEffectOnWD = 0,
		MinEffectOnWD = 1
	};

	class WorldDefiner
	{
	public:
		THEWORLD_API WorldDefiner();
		//WorldDefiner(const WorldDefiner& wd)
		//{
		//	*this = wd;
		//}

		THEWORLD_API WorldDefiner(float posX, float posZ, enum WDType type, enum WDFunctionType functionType, float strength, float AOE, int level = 0, void* fp = nullptr);
		THEWORLD_API ~WorldDefiner();

		THEWORLD_API void setInternalValues(float posX, float posZ, int level, enum WDType type, float radius, float azimuth, float azimuthDegree, float strength, float AOE, enum WDFunctionType functionType, int64_t rowid, void* fp = nullptr);

		[[nodiscard]] THEWORLD_API float getPosX(void) const
		{
			return m_posX;
		};
		[[nodiscard]] THEWORLD_API float getPosZ(void) const
		{
			return m_posZ; 
		};
		[[nodiscard]] THEWORLD_API enum WDType getType(void) const
		{
			return m_type; 
		};
		[[nodiscard]] THEWORLD_API float getStrength(void) const
		{
			return m_strength; 
		};
		[[nodiscard]] THEWORLD_API float getAOE(void) const
		{
			return m_AOE; 
		};
		[[nodiscard]] THEWORLD_API int getLevel(void) const
		{
			return m_level; 
		};
		[[nodiscard]] THEWORLD_API float getRadius(void) const
		{
			return m_radius; 
		};
		[[nodiscard]] THEWORLD_API float getAzimuth(void) const
		{
			return m_azimuth; 
		};
		[[nodiscard]] THEWORLD_API float getAzimuthDegree(void) const
		{
			return m_azimuthDegree; 
		};
		[[nodiscard]] THEWORLD_API enum WDFunctionType getFunctionType(void) const
		{
			return m_functionType; 
		};

		[[nodiscard]] THEWORLD_API int64_t getRowid(void) const
		{
			return m_rowid; 
		};

		// needed to use an istance of GridVertex as a key in a map (to keep the map sorted by m_posZ and by m_posX for equal m_posZ)
		bool operator<(const WorldDefiner& p) const
		{
			if (m_level < p.m_level)
				return true;
			else if (m_level > p.m_level)
				return false;
			else
			{
				if (m_posZ < p.m_posZ)
					return true;
				else if (m_posZ > p.m_posZ)
					return false;
				else
				{
					if (m_posX < p.m_posX)
						return true;
					else if (m_posX > p.m_posX)
						return false;
					else
						return m_type < p.m_type;
				}
			}
		}
		
		//WorldDefiner operator=(const WorldDefiner& wd)
		//{
		//	TODO
		//	return *this;
		//}


	private:
		float m_posX;
		float m_posZ;
		enum WDType m_type;
		float m_strength;
		float m_AOE;
		int m_level;
		float m_radius;
		float m_azimuth;
		float m_azimuthDegree;
		enum WDFunctionType m_functionType;
		int64_t m_rowid;
	};
}


