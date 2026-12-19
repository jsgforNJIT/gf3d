#include <SDL_mixer.h>
#include "gfc_audio.h"
#include "simple_json.h"
#include "simple_logger.h"
#include "gfc_types.h"
#include "gfc_vector.h"
#include "gfc_matrix.h"
#include "gfc_text.h"
#include "entity.h"
#include "player.h"
#include "liquid_particle.h"
#include "goo.h"

// Forward declarations
int liq_part_think(Entity* self);
void liq_part_free(Entity* self);
void liq_part_update(Entity* self);

Entity* liq_part_spawn(GFC_Vector3D position, float radRepel, float radAttract) {
	Entity* self;
	LiqPartEntityData* tempData;

	self = entity_new();
	if (!self) return NULL;
	self->model = model_load("models/dino.model");
	if (!self->model) {
		slog("liq_part_spawn: model didn't load");
	}
	gfc_matrix4_identity(self->mat);
	self->colorMod = GFC_COLOR_WHITE;

	self->position = position;
	self->velocity = gfc_vector3d(0, 0, 0);
	self->free = liq_part_free;
	self->think = liq_part_think;
	self->update = liq_part_update;
	self->category = CATEG_GOO;
	self->collWith = gfc_list_new(); // Currently unused

	self->bounds.x = -1;
	self->bounds.y = -1;
	self->bounds.z = -1;
	self->bounds.w = 2;
	self->bounds.h = 2;
	self->bounds.d = 2;

	tempData = gfc_allocate_array(sizeof(LiqPartEntityData), 1);

	// Data
	tempData->speed = 0; // Change to be not hard-coded
	tempData->radiusAttract = radAttract;
	tempData->radiusRepel = radRepel;
	tempData->force = gfc_vector3d(0, 0, 0);
	tempData->gooType = GOOCAT_SLOW;

	self->data = tempData;
	slog("liq_part_spawn: player is spawned");
	return self;
}

void liq_part_free(Entity* self) {
	LiqPartEntityData* data;
	if ((!self) || (!self->data)) return;
	data = (LiqPartEntityData*)self->data;
	free(data);
	self->data = NULL;
}

int liq_part_think(Entity* self) {
	EntityManager* entSys = entity_system_get();
	GFC_Vector3D tempForce = gfc_vector3d(0, 0, 0);
	GFC_Vector3D temperForce;
	LiqPartEntityData* tempData = self->data;

	float dist;
	float constanty = 10;

	for (int i = 0; i < entSys->maxEnts; i++) {
		//slog("liq_part_think: the goo is considering");
		if (!entSys->entityList[i]._inuse) continue;
		if (self->selfInd == i) continue;
		// Only interact with players or goo
		if ((entSys->entityList[i].category != CATEG_PLAYER) && (entSys->entityList[i].category != CATEG_GOO)) continue;
		// Avoid divide by 0
		//slog("liq_part_think: the goo is considering others");
		dist = gfc_vector3d_magnitude_between(self->position, entSys->entityList[i].position);
		if (dist < 1) continue;

		temperForce = gfc_vector3d(0, 0, 0);
		if (entSys->entityList[i].category == CATEG_PLAYER) {
			if (dist < tempData->radiusAttract) {
				gfc_vector3d_sub(temperForce, entSys->entityList[i].position, self->position);
				gfc_vector3d_set_magnitude(&temperForce, (-40 * constanty / (dist)));
			}
		}

		
		if (entSys->entityList[i].category == CATEG_GOO) {
			if (dist < tempData->radiusRepel) {
				gfc_vector3d_sub(temperForce, entSys->entityList[i].position, self->position);
				gfc_vector3d_set_magnitude(&temperForce, (-constanty / (dist)));
			}
			else if (dist < tempData->radiusAttract) {
				gfc_vector3d_sub(temperForce, entSys->entityList[i].position, self->position);
				gfc_vector3d_set_magnitude(&temperForce, (constanty / (dist)));
			}
		}

		gfc_vector3d_add(tempForce, tempForce, temperForce);
	}

	gfc_vector3d_scale(tempForce, tempForce, 0.1);
	tempData->force = tempForce;
	self->data = tempData;
	return 1;
}

void liq_part_update(Entity* self) {
	LiqPartEntityData* tempData = self->data;
	
	gfc_vector3d_add(self->velocity, self->velocity, tempData->force);
	gfc_vector3d_add(self->position, self->position, self->velocity);
	//slog("player_think: current player: %s", self->category); // For debug

	if (gfc_vector3d_magnitude_squared(self->velocity) < 0.01) {
		gfc_vector3d_scale(self->velocity, self->velocity, 0.0);
	}
	else {
		gfc_vector3d_clear(self->velocity);
	}
	
}

/*eol@eof*/
