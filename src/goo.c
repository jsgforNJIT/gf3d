#include "simple_logger.h"
#include "gfc_input.h"
#include "gf3d_vgraphics.h"
#include "goo.h"
#include "gfc_matrix.h"
#include "gfc_text.h"
#include "entity.h"


// Forward declarations
void goo_free(Entity* self);

Entity* goo_spawn(GFC_Vector3D position, GFC_Vector3D dimensions, int gooType) {
	Entity* self;
	GooEntityData* tempData;

	self = entity_new();
	if (!self) return NULL;
	self->model = model_load("models/dino.model");
	if (!self->model) {
		slog("obstacle_spawn: model didn't load");
	}

	// Setting up position

	self->scale = gfc_vector3d(dimensions.x / 10, dimensions.y / 10, dimensions.z / 10);
	gfc_matrix4_identity(self->mat);
	self->colorMod = GFC_COLOR_WHITE;

	self->free = goo_free;

	self->position = position;
	self->velocity = gfc_vector3d(0, 0, 0);
	self->category = CATEG_GOO;
	self->collWith = gfc_list_new(); // Currently unused

	self->bounds.x = -(dimensions.x / 2);
	self->bounds.y = -(dimensions.y / 2);
	self->bounds.z = -(dimensions.z / 2);
	self->bounds.w = dimensions.x;
	self->bounds.h = dimensions.y;
	self->bounds.d = dimensions.z;

	tempData = gfc_allocate_array(sizeof(GooEntityData), 1);

	//// Data
	tempData->gooType = gooType;

	self->data = tempData;
	slog("goo_spawn: goo is spawned");
	return self;
}

void goo_free(Entity* self) {
	GooEntityData* data;
	if ((!self) || (!self->data)) return;
	data = (GooEntityData*)self->data;
	free(data);
	self->data = NULL;
}
/**/