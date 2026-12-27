/*
 * ASS Mod Shader Hot-Reload - Unit Tests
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
#include <stdio.h>

#define CHECK(cond, msg)                                                                           \
    do {                                                                                           \
        if (!(cond)) {                                                                             \
            fprintf(stderr, "FAIL: %s (%s:%d)\n", (msg), __FILE__, __LINE__);                      \
            return 1;                                                                              \
        }                                                                                          \
    } while (0)

static const char *default_mod_filename(void)
{
#if defined(_WIN32)
    return "mod_shader_hotreload.dll";
#elif defined(__APPLE__)
    return "libmod_shader_hotreload.dylib";
#else
    return "libmod_shader_hotreload.so";
#endif
}

int main(int argc, char **argv)
{
    const char *mod_path = (argc > 1 && argv[1] && argv[1][0] != '\0') ? argv[1] : default_mod_filename();

    SDL_SharedObject *mod_obj = SDL_LoadObject(mod_path);
    if (!mod_obj) {
        fprintf(stderr, "FAIL: SDL_LoadObject('%s'): %s\n", mod_path, SDL_GetError());
        return 1;
    }

    CHECK(SDL_LoadFunction(mod_obj, "ass_mod_get_version") != NULL, "ass_mod_get_version symbol must be exported");
    CHECK(SDL_LoadFunction(mod_obj, "ass_mod_get_abi_version") != NULL, "ass_mod_get_abi_version symbol must be exported");
    CHECK(SDL_LoadFunction(mod_obj, "ass_mod_init") != NULL, "ass_mod_init symbol must be exported");
    CHECK(SDL_LoadFunction(mod_obj, "ass_mod_shutdown") != NULL, "ass_mod_shutdown symbol must be exported");

    SDL_UnloadObject(mod_obj);
    printf("PASS: mod_shader_hotreload contract test (%s)\n", mod_path);
    return 0;
}
