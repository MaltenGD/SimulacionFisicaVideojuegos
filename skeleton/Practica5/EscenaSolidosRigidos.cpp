#include <ctype.h>
#include <iostream>
#include "EscenaSolidosRigidos.h"

EscenaSolidosRigidos::EscenaSolidosRigidos()
{
	_activa = false;
	_physics = nullptr;
	_scene = nullptr;
	_sistema = nullptr;
	_suelo = nullptr;
	_bloqueado = nullptr;
	_bloqueadoInerciaManual = nullptr;
}

EscenaSolidosRigidos::~EscenaSolidosRigidos()
{
}

void EscenaSolidosRigidos::init(PxPhysics* physics, PxScene* scene)
{
	_physics = physics;
	_scene = scene;
	_sistema = new SistemaSolidoRigido(physics, scene);
}

void EscenaSolidosRigidos::update(float t)
{
	if (!_activa) return;

	_sistema->update(t);
}

void EscenaSolidosRigidos::cleanup()
{
	delete _sistema; _sistema = nullptr;
	delete _suelo; _suelo = nullptr;
	delete _bloqueado; _bloqueado = nullptr;
	delete _bloqueadoInerciaManual; _bloqueadoInerciaManual = nullptr;
}

void EscenaSolidosRigidos::keyPress(unsigned char key)
{
	switch (toupper(key)) {
	case 'Y':
		_activa = !_activa;
		std::cout << "Escena Solidos Rigidos: " << (_activa ? "Activada" : "Desactivada") << std::endl;
		break;

	case '1':
		if (!_activa) break;
		_sistema->activarGravedad(true);
		std::cout << "Gravedad manual activada" << std::endl;
		break;

	case 'V':
		if (!_activa) break;
		_sistema->activarViento(!_sistema->getVientoActivo());
		std::cout << "Viento: " << (_sistema->getVientoActivo() ? "Activado" : "Desactivado") << std::endl;
		break;

	case 'T':
		if (!_activa) break;
		_sistema->activarTorbellino(!_sistema->getTorbellinoActivo());
		std::cout << "Torbellino: " << (_sistema->getTorbellinoActivo() ? "Activado" : "Desactivado") << std::endl;
		break;

	case '2':
		if (!_activa) break;
		_sistema->agregar(SistemaSolidoRigido::crearCajaDinamica(_physics, _scene, PxTransform(Vector3(0.0f, 20.0f, 0.0f)), Vector3(1.0f, 1.0f, 1.0f), 1.0f, Vector4(0.9f, 0.2f, 0.2f, 1.0f), 8.0f));
		std::cout << "Caja dinamica creada" << std::endl;
		break;

	case '3':
		if (!_activa) break;
		delete _suelo;
		_suelo = SistemaSolidoRigido::crearCajaEstatica(_physics, _scene, PxTransform(Vector3(0.0f, 0.0f, 0.0f)), Vector3(20.0f, 0.5f, 20.0f), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
		std::cout << "Suelo estatico creado" << std::endl;
		break;

	case '4':
		if (!_activa) break;
		_sistema->activarGeneracion(true);
		std::cout << "Generador de solidos activado" << std::endl;
		break;

	case '5':
		if (!_activa) break;
		_sistema->setDensidad(_sistema->getDensidad() * 1.5f);
		std::cout << "Densidad: " << _sistema->getDensidad() << std::endl;
		break;

	case '6':
		if (!_activa) break;
		_sistema->setDensidad(_sistema->getDensidad() / 1.5f);
		std::cout << "Densidad: " << _sistema->getDensidad() << std::endl;
		break;

	case '7':
		if (!_activa) break;
		delete _bloqueado;
		_bloqueado = SistemaSolidoRigido::crearCajaDinamica(_physics, _scene, PxTransform(Vector3(0.0f, 15.0f, 0.0f)), Vector3(3.0f, 0.3f, 1.0f), 1.0f, Vector4(0.2f, 0.9f, 0.2f, 1.0f));
		_bloqueado->bloquearTraslacion();
		std::cout << "Caja bloqueada (inercia PhysX) creada" << std::endl;
		break;

	case '8':
		if (!_activa || !_bloqueado) break;
		_bloqueado->aplicarParPuro(Vector3(0.0f, 300.0f, 0.0f));
		if (_bloqueadoInerciaManual) _bloqueadoInerciaManual->aplicarParPuro(Vector3(0.0f, 300.0f, 0.0f));
		std::cout << "Par de torsion aplicado" << std::endl;
		break;

	case '9':
		if (!_activa) break;
		delete _bloqueadoInerciaManual;
		{
			Vector3 mitades(3.0f, 0.3f, 1.0f);
			float masa = 7.2f;
			Vector3 inercia = SolidoRigido::calcularInerciaCaja(masa, mitades);
			_bloqueadoInerciaManual = SistemaSolidoRigido::crearCajaDinamicaInerciaManual(_physics, _scene, PxTransform(Vector3(10.0f, 15.0f, 0.0f)), mitades, masa, inercia, Vector4(0.9f, 0.9f, 0.2f, 1.0f));
		}
		_bloqueadoInerciaManual->bloquearTraslacion();
		std::cout << "Caja bloqueada (inercia manual) creada" << std::endl;
		break;

	case '0':
		if (!_activa) break;
		delete _sistema;
		delete _suelo;
		delete _bloqueado;
		delete _bloqueadoInerciaManual;
		_sistema = new SistemaSolidoRigido(_physics, _scene);
		_suelo = nullptr;
		_bloqueado = nullptr;
		_bloqueadoInerciaManual = nullptr;
		std::cout << "Escena reseteada" << std::endl;
		break;

	default:
		break;
	}
}
