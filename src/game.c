#include <SDL.h>            
#include <SDL_mixer.h>

#include "simple_json.h"
#include "simple_logger.h"

#include "gfc_input.h"
#include "gfc_config_def.h"
#include "gfc_vector.h"
#include "gfc_matrix.h"
#include "gfc_audio.h"
#include "gfc_string.h"
#include "gfc_actions.h"

#include "gf2d_sprite.h"
#include "gf2d_font.h"
#include "gf2d_actor.h"
#include "gf2d_mouse.h"

#include "gf3d_vgraphics.h"
#include "gf3d_pipeline.h"
#include "gf3d_swapchain.h"
#include "gf3d_model.h"
#include "gf3d_camera.h"

#include "entity.h"
#include "player.h"
#include "obstacle.h"
#include "goo.h"
#include "liquid_particle.h"

extern int __DEBUG;

static int _done = 0;
static Uint32 frame_delay = 33;
static float fps = 0;
static int _offLandScreen = 0;

void parse_arguments(int argc,char *argv[]);
void game_frame_delay();

void exitGame()
{
    _done = 1;
}

void startGame()
{
    _offLandScreen = 1;
}


int main(int argc,char *argv[])
{
    //local variables
    Sprite *bg;
    Model *dino;
    //initializtion    
    parse_arguments(argc,argv);
    init_logger("gf3d.log",0);
    slog("gf3d begin");
    //gfc init
    gfc_input_init("config/input.cfg");
    gfc_config_def_init();
    gfc_action_init(1024);
    gfc_audio_init(10, 1, 1);
    //gf3d init
    gf3d_vgraphics_init("config/setup.cfg");
    gf2d_font_init("config/font.cfg");
    gf2d_actor_init(1000);
    
    //game init
    srand(SDL_GetTicks());
    slog_sync();
    bg = gf2d_sprite_load_image("images/bg_flat.png");
    // vgraphics has the model init
    slog("pre-loading the dino..."); //For debug
    
    // For the entity

    Entity *player;
    player = player_spawn(gfc_vector3d(0, 0, 0));
    GFC_String* playerPos = gfc_string_new();
    PlayerEntityData* tempPlayerData = player->data;

    Entity* wallDino1;
    Entity* wallDino2;
    Entity* wallDino3;
    Entity* wallDino4;
    wallDino1 = wall_spawn(gfc_vector3d(-150, 0, 0), gfc_vector3d(2, 400, 1));
    wallDino2 = wall_spawn(gfc_vector3d(0, 150, 0), gfc_vector3d(400, 2, 1));
    wallDino3 = wall_spawn(gfc_vector3d(150, 0, 0), gfc_vector3d(2, 400, 1));
    wallDino4 = wall_spawn(gfc_vector3d(0, -150, 0), gfc_vector3d(400, 20, 1));

    Entity* collDino;
    collDino = wall_spawn(gfc_vector3d(0, 30, 0), gfc_vector3d(10, 10, 10));

    Entity* gooDinoFast;
    Entity* gooDinoSlow;
    Entity* gooDinoKill;
    gooDinoFast = goo_spawn(gfc_vector3d(0, 60, 0), gfc_vector3d(30, 30, 10), GOOCAT_SPEED);
    gooDinoSlow = goo_spawn(gfc_vector3d(0, 90, 0), gfc_vector3d(20, 20, 10), GOOCAT_SLOW);
    gooDinoKill = goo_spawn(gfc_vector3d(0, -60, 0), gfc_vector3d(20, 20, 10), GOOCAT_ACID);

    // For the dinosaur model

    dino = model_load("models/dino.model");
    GFC_Matrix4 dinoMat = { 0};
    gfc_matrix4_identity(dinoMat);
    slog("dino loaded"); //For debug
    if (!dino) slog("There is no dino to print"); //For debug

    gf2d_mouse_load("actors/mouse.actor");

    // For the music
    if (SDL_Init(SDL_INIT_AUDIO) != 0) {
        slog("The audio won't initialize");
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) != 0) {
        slog("The audio won't open");
    }
    Mix_Init(MIX_INIT_MP3);
    Mix_Music* backgroundSong = gfc_sound_load_music("SFX/Music/The_Amen_Break,_in_context.ogg.mp3");
    if (!backgroundSong) {
        slog("Couldn't find the song");
    }

    // For the liquid particles (10 of them)
    Entity* liqPart1;
    Entity* liqPart2;
    Entity* liqPart3;
    Entity* liqPart4;
    Entity* liqPart5;
    Entity* liqPart6;
    Entity* liqPart7;
    Entity* liqPart8;
    Entity* liqPart9;
    Entity* liqPart10;
    liqPart1 = liq_part_spawn(gfc_vector3d(90, 90, 0), 5, 20);
    liqPart2 = liq_part_spawn(gfc_vector3d(95, 90, 0), 5, 20);
    liqPart3 = liq_part_spawn(gfc_vector3d(85, 90, 0), 5, 20);
    liqPart4 = liq_part_spawn(gfc_vector3d(90, 95, 0), 5, 20);
    liqPart5 = liq_part_spawn(gfc_vector3d(90, 85, 0), 5, 20);
    liqPart6 = liq_part_spawn(gfc_vector3d(91, 90, 0), 5, 20);
    liqPart7 = liq_part_spawn(gfc_vector3d(95, 93, 0), 5, 20);
    liqPart8 = liq_part_spawn(gfc_vector3d(85, 83, 0), 5, 20);
    liqPart9 = liq_part_spawn(gfc_vector3d(80, 95, 0), 5, 20);
    liqPart10 = liq_part_spawn(gfc_vector3d(95, 85, 0), 5, 20);

    // Landing Screen
    while (!(_offLandScreen) && !(_done)) {
        gfc_input_update();
        gf2d_font_update();

        gf3d_vgraphics_render_start();

        //2D draws
        gf2d_sprite_draw_image(bg,gfc_vector2d(0,0));
        gf2d_font_draw_line_tag("Press 'enter' to go to game", FT_H1, GFC_COLOR_BLACK, gfc_vector2d(400, 400));
        if (gfc_input_command_down("enter")) {
            startGame();
        }
        gf3d_vgraphics_render_end();
        if (gfc_input_command_down("exit"))_done = 1; // exit condition
        game_frame_delay();
    }


    Mix_PlayMusic(backgroundSong, -1);

    // main game loop    
    while(!_done)
    {
        gfc_input_update();
        gf2d_mouse_update();
        gf2d_font_update();

        entity_system_think();
        entity_system_update();

        //camera updaes
        gf3d_vgraphics_render_start();
        //2D draws
        //gf2d_sprite_draw_image(bg,gfc_vector2d(0,0));
        //3D renders
        //slog("game.c: good before matrix view"); // For debug
        //gfc_matrix4_view(*gf3d_vgraphics_get_view_matrix(), gfc_vector3d(15, -30, 10), gfc_vector3d(0, 0, 0), gfc_vector3d(0,0, 1)); //Camera Stuff
        //slog("game.c: good before model_queue render"); // For debug
        gf3d_model_queue_render(dino, dinoMat, GFC_COLOR_GREEN); // Changes the entire model to be GFC_COLOR
        entity_system_draw();
        //slog("game.c: good after model_queue render"); // For debug
        
        // HUD
        gf2d_font_draw_line_tag("ALT+F4 to exit",FT_H1,GFC_COLOR_WHITE, gfc_vector2d(10,10));
        playerPos = gfc_stringf("Position: %f, %f, %f", player->position.x, player->position.y, player->position.z);
        gf2d_font_draw_line_tag(playerPos->buffer,FT_H1, GFC_COLOR_CYAN, gfc_vector2d(10, 50));
        gf2d_mouse_draw();
        // Check for game over
        if (tempPlayerData->gameOver) {
            exitGame();
            slog("There should be a game over here.");
        }

        //if (!Mix_PlayingMusic()) {
        //    slog("No music is playing");
        //}

        gf3d_vgraphics_render_end();
        if (gfc_input_command_down("exit"))_done = 1; // exit condition
        game_frame_delay();
    }    
    vkDeviceWaitIdle(gf3d_vgraphics_get_default_logical_device());    
    //cleanup
    slog("gf3d program end");// This is the output file
    exit(0);
    slog_sync();
    return 0;
}

void parse_arguments(int argc,char *argv[])
{
    int a;

    for (a = 1; a < argc;a++)
    {
        if (strcmp(argv[a],"--debug") == 0)
        {
            __DEBUG = 1;
        }
    }    
}

void game_frame_delay()
{
    Uint32 diff;
    static Uint32 now;
    static Uint32 then;
    then = now;
    slog_sync();// make sure logs get written when we have time to write it
    now = SDL_GetTicks();
    diff = (now - then);
    if (diff < frame_delay)
    {
        SDL_Delay(frame_delay - diff);
    }
    fps = 1000.0/MAX(SDL_GetTicks() - then,0.001);
//     slog("fps: %f",fps);
}
/*eol@eof*/
