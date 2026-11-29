#include "LoadedModel.h"

LoadedModel::LoadedModel()
{

}

LoadedModel::~LoadedModel()
{

}

void LoadedModel::loadFromMesh(objl::Mesh mesh)
{
	//Objects are given loaded with reverse indices, fix this.
	std::reverse(mesh.Indices.begin(), mesh.Indices.end());
	//After flipping indices we must also flip normals, and change UV values to VS standards.
	for (int i = 0; i < mesh.Vertices.size(); i++)
	{
		mesh.Vertices.at(i).Normal *= -1;
		mesh.Vertices.at(i).UV.y = 1 - mesh.Vertices.at(i).UV.y;
	}

	objectMeshes.push_back(mesh);
	objectData.push_back(masterData);

	std::string fileLocation;
	if (folderName != "") fileLocation = "./assets/models/" + folderName + "/" + mesh.MeshMaterial.map_Kd;
	else fileLocation = "./assets/models/" + mesh.MeshMaterial.map_Kd;

	// Removes png and replaces it with dds to ensure correct files are loaded.
	for (int i = 0; i < 3; i++)
		fileLocation.pop_back();
	fileLocation = fileLocation + "dds";

	//convert string to Lstring so it reads correctly.
	std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
	std::wstring wide = converter.from_bytes(fileLocation);

	if (AssetManager::LoadTexture(wide.data(), mesh.MeshMaterial.name))
		objectData.at(objectData.size() - 1).TextureIndex = AssetManager::GetTexture(mesh.MeshMaterial.name)->GetViewIndex();
	else
		std::cout << "Failed to load texture" << fileLocation << std::endl;

}

void LoadedModel::setTransform(float3 translate, float3 rotation, float3 scale)
{
	glm::mat4 _transform, _rotationX, _rotationY, _rotationZ, _scale;

	_scale = glm::scale(scale);
	_transform = glm::translate(translate);

	glm::quat rotationQuat = glm::rotate(glm::quat(1, 0, 0, 0), glm::radians(rotation[0]), float3(-1, 0, 0));
	_rotationX = glm::toMat4(rotationQuat);
	rotationQuat = glm::rotate(glm::quat(1, 0, 0, 0), glm::radians(rotation[1]), float3(0, -1, 0));
	_rotationY = glm::toMat4(rotationQuat);
	rotationQuat = glm::rotate(glm::quat(1, 0, 0, 0), glm::radians(rotation[2]), float3(0, 0, -1));
	_rotationZ = glm::toMat4(rotationQuat);

	masterData.World = _transform * _rotationX * _rotationY * _rotationZ * _scale;

	for (int i = 0; i < objectData.size(); i++)
		objectData[i].World = masterData.World;
}

void LoadedModel::render(CMP203::Renderer203 &Renderer)
{
	Renderer.SetTopology(SKTBD_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	for (int i = 0; i < objectMeshes.size(); i++)
		Renderer.DrawVertices(objectMeshes.at(i).Vertices.data(), objectMeshes.at(i).Vertices.size(), objectMeshes.at(i).Indices.data(), objectMeshes.at(i).Indices.size(), &objectData.at(i));
}