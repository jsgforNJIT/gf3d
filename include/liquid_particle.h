#ifndef __LIQUID_PARTICLE_H__
#define __LIQUID_PARTICLE_H__

#include "simple_json.h"
#include "gfc_types.h"
#include "gfc_vector.h"
#include "gfc_matrix.h"
#include "gfc_text.h"
#include "entity.h"
#include "goo.h"

typedef struct {
	float			radiusRepel;
	float			radiusAttract;
	float			speed;
	GFC_Vector3D	force;
	int				gooType;
	//other player specific data, such as xp, level, strength, etc.
}LiqPartEntityData;

Entity* liq_part_spawn(GFC_Vector3D position, float radRepel, float radAttract);

#endif