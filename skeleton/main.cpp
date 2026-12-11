#if defined(_DEBUG) && defined(NDEBUG)
#pragma message("⚠️ ¡ALERTA! Ambas macros (_DEBUG y NDEBUG) están definidas a la vez.")
#elif defined(_DEBUG)
#pragma message("ℹ️ Solo _DEBUG está definida.")
#elif defined(NDEBUG)
#pragma message("ℹ️ Solo NDEBUG está definida.")
#else
#pragma message("⚠️ ¡ALERTA! Ninguna macro está definida.")
#endif


#include <ctype.h>

#include <PxPhysicsAPI.h>
#include <vector>

#include "core.hpp"
#include "RenderUtils.hpp"
#include "callbacks.hpp"

#include <iostream>
#include "SceneManager.h"
#include "Practica0Axes.h"
#include "Practica5/EscenaSolidosRigidos.h"
#include "Practica5/EjerciciosCuaterniones.h"
#include "Practica5/EscenaJoints.h"

Practica0Axes* gAxes = nullptr;
EscenaSolidosRigidos gEscenaP5;
EjerciciosCuaterniones gEjerciciosP5;
EscenaJoints gJointsP5;

#include <foundation/PxSimpleTypes.h>
#include <PxPhysicsVersion.h> // <- Macros for PhysX version checking

#define PVD_HOST "127.0.0.1" // IP localhost for PVD connection


std::string display_text = "This is a test";


using namespace physx;

PxDefaultAllocator		gAllocator;
PxDefaultErrorCallback	gErrorCallback;

PxFoundation*			gFoundation = NULL;
PxPhysics*				gPhysics	= NULL;


PxMaterial*				gMaterial	= NULL;

PxPvd*                  gPvd        = NULL;

PxDefaultCpuDispatcher*	gDispatcher = NULL;
PxScene*				gScene      = NULL;
ContactReportCallback gContactReportCallback;

// Global variables for physics timing. We use a fixed timestep for physics simulation, and accumulate time to determine when to step the physics simulation.
double gPhysicsTimeAccumulator = 0.0;
const double gFixedTimestep = 1.0 / 60.0;


void initPhysics(bool interactive)
{
	PX_UNUSED(interactive);

	gFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, gAllocator, gErrorCallback);

	if (!gFoundation)
	{
		std::cerr << "PxCreateFoundation failed!" << std::endl;
		exit(1);
	}

	gPvd = PxCreatePvd(*gFoundation);
	PxPvdTransport* transport = PxDefaultPvdSocketTransportCreate(PVD_HOST, 5425, 10);
	
	if(transport){
		gPvd->connect(*transport, PxPvdInstrumentationFlag::eALL);
	}
	

	gPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *gFoundation, PxTolerancesScale(),true,gPvd);

	if (!gPhysics)
	{
		std::cerr << "PxCreatePhysics failed!" << std::endl;
		exit(1);
	}

	PxInitExtensions(*gPhysics, gPvd);

	gMaterial = gPhysics->createMaterial(0.5f, 0.5f, 0.6f);

	PxSceneDesc sceneDesc(gPhysics->getTolerancesScale());
	sceneDesc.gravity = PxVec3(0.0f, -9.8f, 0.0f);

	gDispatcher = PxDefaultCpuDispatcherCreate(2);
	sceneDesc.cpuDispatcher = gDispatcher;
	
	
	sceneDesc.filterShader = contactReportFilterShader;
	sceneDesc.simulationEventCallback = &gContactReportCallback;
	gScene = gPhysics->createScene(sceneDesc);

	gEscenaP5.init(gPhysics, gScene);
	gEjerciciosP5.init(gPhysics, gScene);
	gJointsP5.init(gPhysics, gScene);

	gAxes = new Practica0Axes();

	std::cout << "Practica 5 - Solidos Rigidos" << std::endl;
	std::cout << "Y: solidos rigidos (1: gravedad, 2: caja, 3: suelo, 4: generador, 7/9: inercia, 8: par, V: viento, T: torbellino)" << std::endl;
	std::cout << "C: ejercicios cuaterniones (1-9: probar ejercicios)" << std::endl;
	std::cout << "U: escena joints" << std::endl;
	std::cout << "X: alternar ejes (blanco=origen, rojo=X, verde=Y, azul=Z)" << std::endl;
	std::cout << "R: resetear camara (WASD y raton para mover)" << std::endl;
}


// Function to configure what happens in each step of physics
// interactive: true if the game is rendering, false if it offline
void stepPhysics(bool interactive, double t)
{
	PX_UNUSED(interactive);
	
	if (!gScene) return;

	// Accumulate time and step the physics simulation in fixed timesteps
	gPhysicsTimeAccumulator += t;

	// Step the physics simulation in fixed timesteps
	// This loop allows for multiple physics steps if the accumulated time exceeds the fixed timestep
	while (gPhysicsTimeAccumulator >= gFixedTimestep)
	{
		gEscenaP5.update(static_cast<float>(gFixedTimestep));
		gJointsP5.update(static_cast<float>(gFixedTimestep));
		gScene->simulate(static_cast<PxReal>(gFixedTimestep));
		gScene->fetchResults(true);

		gPhysicsTimeAccumulator -= gFixedTimestep;
	}
	SceneManager::instance().update(t);
}


// Add custom code to the begining of the function
void cleanupPhysics(bool interactive)
{
	PX_UNUSED(interactive);
	 
	if (gAxes) {
		delete gAxes;
		gAxes = nullptr;
	}

	gEscenaP5.cleanup();
	gEjerciciosP5.cleanup();
	gJointsP5.cleanup();

	// Clean scene and dispatcher first to avoid memory leaks
	if (gScene) {
		gScene->release();
		gScene = nullptr;
	}
	if (gDispatcher) {
		gDispatcher->release();
		gDispatcher = nullptr;
	}
	
	//Clean extensions before releasing physics
	PxCloseExtensions();
	
	// Clean material and physics
	if (gMaterial) {
		gMaterial->release();
		gMaterial = nullptr;
	}
	if (gPhysics) {
		gPhysics->release();
		gPhysics = nullptr;
	}

	// Clean PVD and transport
	if (gPvd) {
		PxPvdTransport* transport = gPvd->getTransport();
		gPvd->release();
		gPvd = nullptr;
		if (transport) {
			transport->release();
		}
	}

	// Clean foundation
	if (gFoundation) {
		gFoundation->release();
		gFoundation = nullptr;
	}
}

// Function called when a key is pressed
void keyPress(unsigned char key, Camera* camera)
{
	if (toupper(key) == 'R' && camera)
	{
		camera->setEye(PxVec3(35.0f, 25.0f, 40.0f));
		camera->setDir(PxVec3(-35.0f, -15.0f, -40.0f));
		std::cout << "Camara reenfocada al centro" << std::endl;
	}

	if (toupper(key) == 'X')
	{
		if (gAxes) {
			delete gAxes;
			gAxes = nullptr;
			std::cout << "Ejes de coordenadas ocultados" << std::endl;
		}
		else {
			gAxes = new Practica0Axes();
			std::cout << "Ejes de coordenadas mostrados (Blanco=Origen, Rojo=+X, Verde=+Y, Azul=+Z)" << std::endl;
		}
	}

	gEscenaP5.keyPress(key);
	gEjerciciosP5.keyPress(key);
	gJointsP5.keyPress(key);

	SceneManager::instance().keyPress(key, camera);
}

void onCollision(physx::PxActor* actor1, physx::PxActor* actor2)
{
	PX_UNUSED(actor1);
	PX_UNUSED(actor2);
}


int main(int, const char*const*)
{
#ifndef OFFLINE_EXECUTION 
	extern void renderLoop();
	renderLoop();
#else
	static const PxU32 frameCount = 100;
	initPhysics(false);
	for(PxU32 i=0; i<frameCount; i++)
		stepPhysics(false);
	cleanupPhysics(false);
#endif

	return 0;
}