#ifndef __PLAYER_H__
#define __PLAYER_H__

#include <SDL_mixer.h>
#include "gfc_audio.h"
#include "simple_json.h"
#include "gfc_types.h"
#include "gfc_vector.h"
#include "gfc_matrix.h"
#include "gfc_text.h"
#include "entity.h"

typedef struct {
	float			cameraFollowDistance;
	GFC_Vector2D	cameraRotation;
	float			speed;
	int				gameOver;
	//other player specific data, such as xp, level, strength, etc.
}PlayerEntityData;

Entity* player_spawn(GFC_Vector3D position);

#endif