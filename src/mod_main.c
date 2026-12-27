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

#if defined(_WIN32)
#define MOD_EXPORT __declspec(dllexport)
#else
#define MOD_EXPORT __attribute__((visibility("default")))
#endif

MOD_EXPORT int ass_mod_init(void *world)
{
    (void)world;
    if (!SDL_ShaderCross_Init()) {
        return -1;
    }
    return 0;
}

MOD_EXPORT void ass_mod_shutdown(void *world)
{
    (void)world;
    SDL_ShaderCross_Quit();
}
