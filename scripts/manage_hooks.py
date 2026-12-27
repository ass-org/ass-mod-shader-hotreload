# This file is part of ASS.
#
# ASS is free software: you can redistribute it and/or modify it under the terms of the Affero GNU
# General Public License as published by the Free Software Foundation, either version 3 of the
# License, or (at your option) any later version.
#
# ASS is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even
# the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the Affero GNU
# General Public License for more details.
#
# You should have received a copy of the Affero GNU General Public License along with ASS.
# If not, see <https://www.gnu.org/licenses/>
#
# Copyright 2026 ludolpif <ludolpif@ass-project.org> and ASS contributors.

# ASS Mod Shader Hot-Reload - manage.py per-project hooks
import logging
import shutil
import subprocess
from pathlib import Path

from manage_lib.ass.mods import configure_mod_project, stage_mod_package
from manage_lib.builders.build_helpers import (
    doctor_native_project,
    find_built_artifact,
    get_project_install_dir,
    install_distro_project,
    make_native_project,
)
from manage_lib.builders.external_libs import external_platform_dir

logger = logging.getLogger(__name__)


def _resolve_shadercross_root(context, proj_dir: Path) -> Path:
    plat = context.host.sys_platform
    os_sub = external_platform_dir(context)
    candidates = [
        proj_dir / "external" / os_sub / "sdl3_shadercross",
        context.paths.prebuilt_dir / "external" / ("linux" if plat == "steamrt" else plat) / "sdl3_shadercross",
        context.paths.workspace_dir / "ass-desktop" / "external" / os_sub / "sdl_shadercross",
    ]
    return next((c for c in candidates if c.is_dir()), candidates[0])


def _stage_shadercross_runtime(context, proj_dir: Path, dst_dir: Path) -> None:
    if context.options.dist == "distro":
        return
    sc_root = _resolve_shadercross_root(context, proj_dir)
    if not sc_root.is_dir():
        return
    dst_dir.mkdir(parents=True, exist_ok=True)
    plat = context.host.sys_platform
    if plat in ("linux", "steamrt"):
        patterns = ("libSDL3_shadercross*.so*", "libspirv-cross*.so*", "libdxcompiler*.so*", "libdxil*.so*", "libvkd3d*.so*")
    elif plat == "darwin":
        patterns = ("libSDL3_shadercross*.dylib", "libspirv-cross*.dylib", "libdxcompiler*.dylib", "libdxil*.dylib")
    elif plat == "win32":
        patterns = ("SDL3_shadercross.dll", "spirv-cross-c-shared.dll", "dxcompiler.dll", "dxil.dll")
    else:
        return
    for pat in patterns:
        for lib in sc_root.rglob(pat):
            if not (lib.is_file() or lib.is_symlink()):
                continue
            dst = dst_dir / lib.name
            if dst.exists() or dst.is_symlink():
                dst.unlink()
            shutil.copy2(lib, dst, follow_symlinks=False)
    if plat == "darwin":
        # Prebuilt libSDL3_shadercross links @rpath/libSDL3.0.dylib, whereas ASS bundles SDL3.framework.
        # Rewrite the dylib dependency on real files (not symlinks) and re-apply an adhoc signature.
        for dylib in sorted(dst_dir.glob("libSDL3_shadercross*.dylib")):
            if dylib.is_symlink() or not dylib.is_file():
                continue
            subprocess.run(
                [
                    "install_name_tool",
                    "-change",
                    "@rpath/libSDL3.0.dylib",
                    "@rpath/SDL3.framework/Versions/A/SDL3",
                    str(dylib),
                ],
                check=False,
            )
            subprocess.run(["codesign", "-f", "-s", "-", str(dylib)], check=False)


def do_doctor(context, proj, proj_dir: Path) -> None:
    doctor_native_project(context, proj)


def do_setup(context, proj, proj_dir: Path) -> None:
    # sdl3_shadercross is declared in meta/externals.toml and staged by manage.py setup.
    pass


def do_configure(context, proj, proj_dir: Path) -> None:
    sc_root = _resolve_shadercross_root(context, proj_dir)
    configure_mod_project(
        context,
        proj,
        proj_dir,
        extra_include_dirs=[str(sc_root / "include")],
        extra_lib_dirs=[str(sc_root / "lib")],
    )


def do_make(context, proj, proj_dir: Path) -> None:
    make_native_project(context, proj, proj_dir)
    mod_lib = find_built_artifact(context, proj_dir, "mod_shader_hotreload", kind="shared_lib")
    if mod_lib.is_file():
        _stage_shadercross_runtime(context, proj_dir, mod_lib.parent)


def do_install(context, proj, proj_dir: Path) -> None:
    if install_distro_project(context, proj, proj_dir):
        return
    inst_dir = get_project_install_dir(context, proj.name)
    mod_lib = find_built_artifact(context, proj_dir, "mod_shader_hotreload", kind="shared_lib")
    stage_mod_package(context, proj_dir, inst_dir, "mod_shader_hotreload", built_lib=mod_lib)
    _stage_shadercross_runtime(context, proj_dir, inst_dir)
