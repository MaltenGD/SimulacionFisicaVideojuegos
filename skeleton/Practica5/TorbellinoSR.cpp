#include "TorbellinoSR.h"

TorbellinoSR::TorbellinoSR(Vector3 centro, float intensidad)
{
	_centro = centro;
	_intensidad = intensidad;
}

void TorbellinoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	Vector3 diff = solido->getPosicion() - _centro;
	// giro en torno a Y mas corriente ascendente
	Vector3 vTorbellino(-diff.z, (25.0f - diff.y) * 0.2f, diff.x);
	vTorbellino *= _intensidad * 0.1f;

	Vector3 diffVel = vTorbellino - d->getLinearVelocity();
	const float k1 = 2.0f;
	d->addForce(diffVel * k1);
}
