/*
 * This file is part of ASS.
 *
 * ASS is free software: you can redistribute it and/or modify it under the terms of the Affero GNU
 * General Public License as published by the Free Software Foundation, either version 3 of the
 * License, or (at your option) any later version.
 *
 * ASS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
 * the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the Affero GNU
 * General Public License for more details.
 *
 * You should have received a copy of the Affero GNU General Public License along with ASS.
 * If not, see <https://www.gnu.org/licenses/>
 *
 * Copyright 2026 ludolpif <ludolpif@ass-project.org> and ASS contributors.
 */

#include <SDL3/SDL.h>
#include <SDL3_shadercross/SDL_shadercross.h>
#include "ass/ass_sdk.h"
#include "mod_version.h"

ASS_MOD_API uint32_t ass_mod_get_version(void)
{
    return ASS_VERSION_NUM(ASS_MOD_VERSION_MAJOR, ASS_MOD_VERSION_MINOR, ASS_MOD_VERSION_PATCH);
}

ASS_MOD_API uint32_t ass_mod_get_abi_version(void)
{
    return ASS_SDK_ABI_VERSION;
}

ASS_MOD_API uint32_t ass_mod_init(ecs_world_t* world, ecs_entity_t mod_entity, const char* mod_dir)
{
    (void)world;
    (void)mod_entity;
    (void)mod_dir;
    if (!SDL_ShaderCross_Init()) {
        return ASS_MOD_FAILURE;
    }
    return ASS_MOD_SUCCESS;
}

ASS_MOD_API void ass_mod_shutdown(ecs_world_t* world)
{
    (void)world;
    SDL_ShaderCross_Quit();
}
