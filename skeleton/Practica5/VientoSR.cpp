#include "VientoSR.h"

VientoSR::VientoSR(Vector3 vel)
{
	_vel = vel;
}

void VientoSR::updateForce(SolidoRigido* solido)
{
	PxRigidDynamic* d = solido->comprobarDinamico();
	if (!d) return;

	// fuerza de arrastre por velocidad relativa
	Vector3 vSolido = d->getLinearVelocity();
	Vector3 diff = _vel - vSolido;
	const float k1 = 2.0f;
	d->addForce(diff * k1);
}
