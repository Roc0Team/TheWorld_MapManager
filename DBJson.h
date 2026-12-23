#pragma once

#include "DBInterface.h"
#include "MapManagerException.h"
#include "json/json.h"

#include <string>
#include <memory>
#include <thread>

namespace TheWorld_MapManager
{
	class DBJson : public DBInterface
	{
	public:
		DBJson(DBType dbt, const char* dataPath, bool consoleDebugMode = false);
		~DBJson();

		std::string readParam(std::string paranName) override;
		void beginTransaction() override;
		void endTransaction(bool commit = true) override;
		int64_t addWDAndVertices(WorldDefiner* pWD, std::vector<GridVertex>& vectGridVertices) override;
		bool eraseWD(int64_t wdRowid) override;
		void updateAltitudeOfVertex(int64_t vertexRowid, float altitude) override;
		void clearVerticesMarkedForUpdate() override;
		void getVertex(int64_t vertexRowid, GridVertex& gridVertex, int level) override;
		void getVertex(GridVertex& gridVertex) override;
		void getVertices(float minX, float maxX, float minZ, float maxZ, std::vector<GridVertex>& vectGridVertices, int level) override;
		size_t eraseVertices(float minX, float maxX, float minZ, float maxZ, int level) override;
		bool getWD(float posX, float posZ, int level, WDType type, WorldDefiner& WD) override;
		bool getWD(int64_t wdRowid, WorldDefiner& WD) override;
		void getWDRowIdForVertex(int64_t vertexRowid, std::vector<int64_t>& vectWDRowId) override;
		bool getFirstModfiedVertex(GridVertex& gridVertex, std::vector<WorldDefiner>& vectWD) override;
		bool getNextModfiedVertex(GridVertex& gridVertex, std::vector<WorldDefiner>& vectWD) override;
		std::string getQuadrantHash(float gridStepInWU, size_t numVerticesPerSize, size_t level, float lowerXGridVertex, float lowerZGridVertex, enum DBInterface::QuadrantStatus& status, enum QuadrantVertexStoreType& vertexStoreType) override;
		bool writeQuadrantToDB(TheWorld_Utils::MeshCacheBuffer& cache, TheWorld_Utils::MeshCacheBuffer::CacheQuadrantData& cacheQuadrantData, std::string strBuffer, enum QuadrantVertexStoreType vertexStoreType, bool& stop) override;
		void readQuadrantFromDB(TheWorld_Utils::MeshCacheBuffer& cache, std::string& meshId, std::string& strBuffer, enum DBInterface::QuadrantStatus& status, enum QuadrantVertexStoreType& vertexStoreType, TheWorld_Utils::TerrainEdit& terrainEdit) override;
		void finalizeDB() override;
		void deleteUnusedFiles(float gridStepInWU, size_t numVerticesPerSize, int level) override;
		void importExternalQuadrants(float gridStepInWU, size_t numVerticesPerSize, int level) override;
		void writeExternalQuadrants(float gridStepInWU, size_t numVerticesPerSize, int level, std::map<TheWorld_Utils::QuadrantPos, TheWorld_Utils::TerrainEdit>& externalQuadrants) override;
		void getAllQuadrants(std::string _cacheDir, std::string mapName, float gridStepInWU, size_t numVerticesPerSize, int level, std::map<TheWorld_Utils::QuadrantPos, TheWorld_Utils::MeshCacheBuffer>& diskCacheMap, std::time_t& fromFileTimeType) override;
		std::chrono::system_clock::time_point getTextureRectTime(TheWorld_Utils::MapTextureRectPos& textureRectPos, size_t numVerticesPerSize, float gridStepInWU) override;
		void setTextureRectTime(std::chrono::system_clock::time_point textureRectTime, TheWorld_Utils::MapTextureRectPos& textureRectPos, size_t numVerticesPerSize, float gridStepInWU) override;

	private:
		bool completeQuadrantDataWithDefaultValues(float gridStepInWU, size_t numVerticesPerSize, int level, Json::Value& root);
		void terrainDataToQuadrant(Json::Value& quadrant, const TheWorld_Utils::QuadrantPos& pos, const TheWorld_Utils::TerrainEdit& terrainEdit);
		std::string getTextureRectDirPath(float gridStepInWU, size_t numVerticesPerSize, size_t level);
		std::string getQuadrantDirPath(float gridStepInWU, size_t numVerticesPerSize, size_t level);
		std::string getQuadrantFilePath(float gridStepInWU, size_t numVerticesPerSize, size_t level, float lowerXGridVertex, float lowerZGridVertex);
		std::string getQuadrantImportDirPath(float gridStepInWU, size_t numVerticesPerSize, size_t level);
		//std::string getQuadrantWorkDirPath(float gridStepInWU, size_t numVerticesPerSize, size_t level);

	private:
		static std::string g_DBDir;
		static std::string g_mapConfFilePath;
		static std::time_t s_deleteUnusedFilesLastTime;
	};
}

