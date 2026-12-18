#ifndef __GOO_H__
#define __GOO_H__

#include "simple_json.h"
#include "gfc_types.h"
#include "gfc_vector.h"
#include "gfc_matrix.h"
#include "gfc_text.h"
#include "entity.h"

enum GooCategory {
	GOOCAT_SPEED,
	GOOCAT_SLOW,
	GOOCAT_ACID
};

typedef struct {
	int gooType;
	//other specific data, such as xp, level, strength, etc.
}GooEntityData;

Entity* goo_spawn(GFC_Vector3D position, GFC_Vector3D dimensions, int gooType);

#endif