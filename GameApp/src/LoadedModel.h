#pragma once
#include "OBJ_Loader.h"
#include "Skateboard/Assets/AssetManager.h"

#include <locale>
#include <codecvt>

class LoadedModel
{
public:
	LoadedModel();
	~LoadedModel();

	void loadFromMesh(objl::Mesh mesh);
	void render(CMP203::Renderer203& Renderer);

	void setTransform(float3 translate, float3 rotation, float3 scale);
	void setFolderName(std::string newFolderName) { folderName = newFolderName; }

private:
	std::vector<objl::Mesh> objectMeshes;
	std::vector<CMP203::InstanceData> objectData;

	CMP203::InstanceData masterData;

	std::string folderName;
};

