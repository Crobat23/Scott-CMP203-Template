#pragma once
#include "Skateboard/Scene/Scene.h"
#include "Skateboard/Assets/AssetManager.h"
#include "Skateboard/ComponentSystems/Systems/BaseSystem.h"

#include "shapeLibrary.h"
#include "newCamera.h"

#include "Shapes/Cube.h"
#include "Shapes/Cone.h"
#include "Shapes/Cylinder.h"

#include "OBJ_Loader.h"
#include "LoadedModel.h"

class TutorialScene : public Skateboard::Scene {
public:
	explicit TutorialScene(const std::string& name);

	TutorialScene() = delete;

	virtual void OnHandleInput(Skateboard::TimeManager* time) override;
	virtual void OnUpdate(Skateboard::TimeManager* time) override;
	virtual void OnRender() override;
	virtual void OnEvent(Event& e) override;
	virtual void OnImGuiRender() override;


	void renderSkybox();
	void meshSetup(objl::Mesh& mesh, CMP203::InstanceData& data, std::string subFolder);

private:
	shapeLibrary shapeLibrary;
	Cube room;
	Cube crate;
	Cone cone1;
	Cylinder cylinder1;

	Cube skybox;

	newCamera camera1;
	bool enableManualCam;

	std::vector<CMP203::Light> SceneLights;

	objl::Loader objLoader;
	objl::Mesh crateMesh;
	CMP203::InstanceData crateData;

	//Elite	Trio Setup (OBJ data)
	LoadedModel pvtGoomp;
	LoadedModel sgtGuy;
	LoadedModel cplParaplonk;
	bool renderEliteTrio = true;

	bool renderGoomp = true;
	float goompScale = 0.1f;
	float goompRotate[3] = { 0.f,0.f,0.f };
	float goompTransform[3] = { 0.f, 0.f, 0.f };

	bool renderGuy = true;
	float guyScale = 0.1f;
	float guyRotate[3] = { 0.f,0.f,0.f };
	float guyTransform[3] = { 0.f, 0.f, 0.f };

	bool renderPara = true;
	float paraScale = 0.1f;
	float paraRotate[3] = { 0.f,0.f,0.f };
	float paraTransform[3] = { 0.f, 0.f, 0.f };

	bool bWireframe = false;
	CMP203::Renderer203 Renderer;

	int2 MousePosOld = { 0,0 };

	float cameraSpeed = 10.f;
	float cameraRotateSpeed = 15.f;

	SamplerRef samplerClamp;
	SamplerRef samplerRepeat;
	SamplerDesc samplerDesc_Clamp;
	SamplerDesc samplerDesc_Repeat;

	float spotlightPos[3] = { 0.f, -1.f, 0.f };
	float pointLightPos[3] = { 0.f, -1.f, 0.f };

	bool renderTriangle = false;
	float triangleScale= 1.f;
	float triangleRotate = 0.f;
	float triangleTransform[3] = { 0.f, 0.f, 0.f };

	bool renderArm = false;
	float upperArmRotate = 0.f;
	float lowerArmRotate = 0.f;
	float handRotate = 0.f;
	float armTransform[3] = { 0.f,0.f,0.f };

	bool renderCube = false;
	float cubeScale = 1.f;
	float cubeRotate[3] = { 0.f,0.f,0.f };
	float cubeTransform[3] = { 0.f, 0.f, 0.f };

	bool renderCone = false;
	int coneDiscSides = 10;
	float coneHeight = 2.f;
	float coneScale = 1.f;
	float coneRotate[3] = { 0.f, 0.f, 0.f };
	float coneTransform[3] = { 0.f, 0.f, 0.f };

	bool renderCylinder = false;
	float cylinderLength = 3.f;
	int cylinderDiscSides = 5;
	float cylinderScale = 1.f;
	float cylinderRotate[3] = { 0.f, 0.f, 0.f };
	float cylinderTransform[3] = { 0.f, 0.f, 0.f };
};
