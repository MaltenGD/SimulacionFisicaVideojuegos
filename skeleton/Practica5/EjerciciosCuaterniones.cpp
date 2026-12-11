#include <ctype.h>
#include <cmath>
#include <iostream>
#include "EjerciciosCuaterniones.h"

EjerciciosCuaterniones::EjerciciosCuaterniones()
{
	_activa = false;
	_physics = nullptr;
	_scene = nullptr;
}

EjerciciosCuaterniones::~EjerciciosCuaterniones()
{
}

void EjerciciosCuaterniones::init(PxPhysics* physics, PxScene* scene)
{
	_physics = physics;
	_scene = scene;
}

void EjerciciosCuaterniones::cleanup()
{
	limpiar();
}

void EjerciciosCuaterniones::limpiar()
{
	for (auto m : _marcadores) delete m;
	_marcadores.clear();
}

// Coloca una flecha en la orientacion "respuesta". Verde si coincide con "esperado", rojo si no (recordad
// que un cuaternion y su opuesto representan la misma rotacion). Si esta mal, añade una flecha
// semitransparente en la orientacion correcta para poder comparar. A partir del ejercicio 2, todos parten
// del mismo punto y tambien se dibuja su orientacion inicial (identidad) en gris, para comparar antes/despues.
void EjerciciosCuaterniones::comprobarRotacion(int numero, int subindice, PxQuat respuesta, PxQuat esperado)
{
	PxQuat r = respuesta.getNormalized();
	PxQuat e = esperado.getNormalized();
	bool correcto = fabsf(r.dot(e)) > 0.999f;

	// El ejercicio 1 muestra sus tres sub-casos (1a/1b/1c) a la vez, cada uno en su propio hueco por
	// subindice. Del 2 en adelante, todos usan el mismo punto: la escena se resetea entre teclas, asi que
	// no hace falta separarlos, y usar siempre el mismo sitio hace mas facil comparar.
	Vector3 base = (numero == 1) ? Vector3(5.0f, 5.0f + subindice * 3.0f, 0.0f) : Vector3(0.0f, 10.0f, 0.0f);
	Vector4 color = correcto ? Vector4(0.0f, 1.0f, 0.0f, 1.0f) : Vector4(1.0f, 0.0f, 0.0f, 1.0f);

	if (numero != 1) {
		crearFlecha(base, PxQuat(PxIdentity), Vector4(0.6f, 0.6f, 0.6f, 1.0f));
	}

	crearFlecha(base, r, color);

	if (!correcto) {
		crearFlecha(base, e, Vector4(0.0f, 0.0f, 1.0f, 0.35f));
	}
}

void EjerciciosCuaterniones::crearFlecha(Vector3 pos, PxQuat orientacion, Vector4 color)
{
	PxTransform poseVara(pos, orientacion.getNormalized());

	PxRigidStatic* vara = _physics->createRigidStatic(poseVara);
	PxShape* formaVara = CreateShape(PxBoxGeometry(0.15f, 0.15f, 1.5f));
	vara->attachShape(*formaVara);
	_scene->addActor(*vara);
	_marcadores.push_back(new SolidoRigido(vara, new RenderItem(formaVara, vara, color), "flecha"));

	PxTransform poseAleta = poseVara.transform(PxTransform(Vector3(0.35f, 0.0f, 1.1f)));
	PxRigidStatic* aleta = _physics->createRigidStatic(poseAleta);
	PxShape* formaAleta = CreateShape(PxBoxGeometry(0.5f, 0.12f, 0.3f));
	aleta->attachShape(*formaAleta);
	_scene->addActor(*aleta);
	_marcadores.push_back(new SolidoRigido(aleta, new RenderItem(formaAleta, aleta, color), "flecha_aleta"));
}

// Igual que comprobarRotacion pero comparando una posicion (Actividad 4, ejercicio 9).
void EjerciciosCuaterniones::comprobarPosicion(int numero, int subindice, Vector3 respuesta, Vector3 esperado)
{
	bool correcto = (respuesta - esperado).magnitude() < 0.1f;
	Vector4 color = correcto ? Vector4(0.0f, 1.0f, 0.0f, 1.0f) : Vector4(1.0f, 0.0f, 0.0f, 1.0f);
	Vector3 offset(numero * 5.0f, 0.0f, subindice * 8.0f);

	PxRigidStatic* actor = _physics->createRigidStatic(PxTransform(respuesta + offset));
	PxShape* forma = CreateShape(PxSphereGeometry(0.5f));
	actor->attachShape(*forma);
	_scene->addActor(*actor);
	_marcadores.push_back(new SolidoRigido(actor, new RenderItem(forma, actor, color), "ejercicio"));

	if (!correcto) {
		PxRigidStatic* fantasma = _physics->createRigidStatic(PxTransform(esperado + offset));
		PxShape* formaFantasma = CreateShape(PxSphereGeometry(0.5f));
		fantasma->attachShape(*formaFantasma);
		_scene->addActor(*fantasma);
		_marcadores.push_back(new SolidoRigido(fantasma, new RenderItem(formaFantasma, fantasma, Vector4(0.0f, 0.0f, 1.0f, 0.35f)), "esperado"));
	}
}

void EjerciciosCuaterniones::keyPress(unsigned char key)
{
	const PxQuat ROT_30_X(PxPi / 6.0f, Vector3(1.0f, 0.0f, 0.0f));

	switch (toupper(key)) {
	case 'C':
		_activa = !_activa;
		std::cout << "Escena Cuaterniones: " << (_activa ? "Activada" : "Desactivada") << std::endl;
		break;

	case '1':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(1, 0, ejercicio1a(), PxQuat(PxPi / 6.0f, Vector3(1.0f, 0.0f, 0.0f)));
		comprobarRotacion(1, 1, ejercicio1b(), PxQuat(PxPi / 3.0f, Vector3(0.0f, 1.0f, 0.0f)));
		comprobarRotacion(1, 2, ejercicio1c(), PxQuat(PxPi, Vector3(0.0f, 0.0f, 1.0f)));
		break;

	case '2':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(2, 0, ejercicio2(), ROT_30_X);
		break;

	case '3':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(3, 0, ejercicio3(), ROT_30_X);
		break;

	case '4':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(4, 0, ejercicio4(), ROT_30_X);
		break;

	case '5':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(5, 0, ejercicio5(), ROT_30_X);
		break;

	case '6':
		if (!_activa) break;
		limpiar();
		comprobarRotacion(6, 0, ejercicio6(), PxQuat(PxPi / 4.0f, Vector3(0.0f, 0.0f, 1.0f)));
		break;

	case '7':
	{
		if (!_activa) break;
		limpiar();
		PxQuat esperado7 = PxQuat(50.0f * PxPi / 180.0f, Vector3(1.0f, 0.0f, 0.0f)) * PxQuat(25.0f * PxPi / 180.0f, Vector3(0.0f, 1.0f, 0.0f));
		comprobarRotacion(7, 0, ejercicio7(), esperado7);
		break;
	}

	case '8':
	{
		if (!_activa) break;
		limpiar();
		PxQuat esperado8 = PxQuat(50.0f * PxPi / 180.0f, Vector3(1.0f, 0.0f, 0.0f)) * PxQuat(25.0f * PxPi / 180.0f, Vector3(0.0f, 1.0f, 0.0f));
		comprobarRotacion(8, 0, ejercicio8(), esperado8);
		break;
	}

	case '9':
	{
		if (!_activa) break;
		limpiar();
		PxQuat q(0.0f, 0.22f, 0.0f, 0.98f); // x,y,z,w segun el constructor de PxQuat
		Vector3 esperado9_1 = q.getNormalized().rotate(Vector3(10.0f, 20.0f, 30.0f));
		comprobarPosicion(9, 0, ejercicio9_1(), esperado9_1);
		comprobarPosicion(9, 1, ejercicio9_2(), Vector3(0.0f, 0.0f, 0.0f));
		break;
	}

	default:
		break;
	}
}

// ------------------------------------------------------------------
// Resolucion de los ejercicios de cuaterniones
// ------------------------------------------------------------------

PxQuat EjerciciosCuaterniones::ejercicio1a()
{
	// rotacion de 30 grados respecto a X
	float a = PxPi / 6.0f;
	PxMat33 m(Vector3(1.0f, 0.0f, 0.0f), Vector3(0.0f, cosf(a), sinf(a)), Vector3(0.0f, -sinf(a), cosf(a)));
	return PxQuat(m);
}

PxQuat EjerciciosCuaterniones::ejercicio1b()
{
	// rotacion de 60 grados respecto a Y
	float b = PxPi / 3.0f;
	PxMat33 m(Vector3(cosf(b), 0.0f, -sinf(b)), Vector3(0.0f, 1.0f, 0.0f), Vector3(sinf(b), 0.0f, cosf(b)));
	return PxQuat(m);
}

PxQuat EjerciciosCuaterniones::ejercicio1c()
{
	// rotacion de 180 grados respecto a Z
	float c = PxPi;
	PxMat33 m(Vector3(cosf(c), sinf(c), 0.0f), Vector3(-sinf(c), cosf(c), 0.0f), Vector3(0.0f, 0.0f, 1.0f));
	return PxQuat(m);
}

PxQuat EjerciciosCuaterniones::ejercicio2()
{
	// euler intrinsecos z-x-z para rotar 30 grados en X
	float z1 = 0.0f, x = PxPi / 6.0f, z2 = 0.0f;
	PxQuat qz1(z1, Vector3(0.0f, 0.0f, 1.0f));
	PxQuat qx(x, Vector3(1.0f, 0.0f, 0.0f));
	PxQuat qz2(z2, Vector3(0.0f, 0.0f, 1.0f));
	return qz1 * qx * qz2;
}

PxQuat EjerciciosCuaterniones::ejercicio3()
{
	// par eje-angulo (30 grados sobre X)
	return PxQuat(PxPi / 6.0f, Vector3(1.0f, 0.0f, 0.0f));
}

PxQuat EjerciciosCuaterniones::ejercicio4()
{
	// formula del angulo mitad: q = [sin(ang/2)*eje, cos(ang/2)]
	float halfAngle = (PxPi / 6.0f) * 0.5f;
	return PxQuat(sinf(halfAngle), 0.0f, 0.0f, cosf(halfAngle));
}

PxQuat EjerciciosCuaterniones::ejercicio5()
{
	// euler z-y-z: rotamos -90 en z para alinear con y, giramos en y y deshacemos con +90 en z
	float z1 = -PxHalfPi, y = PxPi / 6.0f, z2 = PxHalfPi;
	PxQuat qz1(z1, Vector3(0.0f, 0.0f, 1.0f));
	PxQuat qy(y, Vector3(0.0f, 1.0f, 0.0f));
	PxQuat qz2(z2, Vector3(0.0f, 0.0f, 1.0f));
	return qz1 * qy * qz2;
}

PxQuat EjerciciosCuaterniones::ejercicio6()
{
	// matriz de 45 grados en Z convertida con angulo mitad
	float halfAngle = (PxPi / 4.0f) * 0.5f;
	return PxQuat(0.0f, 0.0f, sinf(halfAngle), cosf(halfAngle));
}

PxQuat EjerciciosCuaterniones::ejercicio7()
{
	// rotacion extrinseca: R' = Rx(50) * Ry(25)
	float angY = 25.0f * PxPi / 180.0f;
	float angX = 50.0f * PxPi / 180.0f;
	PxMat33 m1(Vector3(cosf(angY), 0.0f, -sinf(angY)), Vector3(0.0f, 1.0f, 0.0f), Vector3(sinf(angY), 0.0f, cosf(angY)));
	PxMat33 m2(Vector3(1.0f, 0.0f, 0.0f), Vector3(0.0f, cosf(angX), sinf(angX)), Vector3(0.0f, -sinf(angX), cosf(angX)));
	PxMat33 mTotal = m2 * m1;
	return PxQuat(mTotal);
}

PxQuat EjerciciosCuaterniones::ejercicio8()
{
	// equivalente al 7 multiplicando cuaterniones directamente: qx * qy
	PxQuat qy(25.0f * PxPi / 180.0f, Vector3(0.0f, 1.0f, 0.0f));
	PxQuat qx(50.0f * PxPi / 180.0f, Vector3(1.0f, 0.0f, 0.0f));
	return qx * qy;
}

Vector3 EjerciciosCuaterniones::ejercicio9_1()
{
	// rotamos el punto con el cuaternion Q
	PxQuat q(0.0f, 0.22f, 0.0f, 0.98f);
	return q.getNormalized().rotate(Vector3(10.0f, 20.0f, 30.0f));
}

Vector3 EjerciciosCuaterniones::ejercicio9_2()
{
	// el origen no se desplaza al rotar sobre el
	PxQuat q(0.0f, 0.22f, 0.0f, 0.98f);
	return q.getNormalized().rotate(Vector3(0.0f, 0.0f, 0.0f));
}
