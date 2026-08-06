# protoanus-tools

A fork of **[ericw-tools](https://github.com/ericw-tools/ericw-tools)** — the modern Quake/Half-Life/Source
map compiler suite (`qbsp` / `vis` / `light`, Embree 4) by Eric Wasylishen, itself descended from Tyrann's
tools and id Software's originals. Maintained by **[ProtoAus](https://github.com/ProtoAus)**
(same author as the [slopbroom](https://github.com/ProtoAus) TrenchBroom fork), primarily to sharpen the
`light` compiler and its ergonomics for the FTEQW workflow.

Repo: <https://github.com/ProtoAus/protoanus-tools>

## What this fork adds over upstream

> **Read this first: the defaults are not upstream's.** `qbsp`/`light` here default to the FTEQW-oriented
> settings listed below, so `qbsp map.map map.bsp && light map.bsp` with no other arguments produces the
> intended output. Pass **`-upstreamdefaults`** to either tool to compile exactly like upstream
> ericw-tools. Every changed default is also printed in the `--- Options Summary ---` of each run's log.
>
> qbsp: `forcegoodtree` on, `wrbrushes` on, `noclip` on, `oldaxis` off.
> light: `sunvis`, `denoise`, `wrnormals`, `novanilla`, `bspxhdr`, `bspxlux` on, `bounce` 2.
>
> **`wrbrushes` + `noclip` is what `-bspxonly` meant, and it means the .bsp has no clip hulls — only an
> engine that reads the BSPX `BRUSHLIST` lump (FTEQW) can collide with it.** For a map aimed at
> Quakespasm/QSS/vkQuake/vanilla, compile with `-noclip 0`. Full table and rationale in `CHANGES.md`.

**Implemented**
- **FTEQW-oriented defaults, with `-upstreamdefaults` to opt out.** See the note above. Also: `qbsp` now
  packs `.wad` textures into the bsp *and* records correct dimensions for loose `.png`/`.tga` without
  needing `-notex` — which used to be the only way to size loose textures, at the cost of silently
  dropping the packed wad textures too. `-notex` now means purely "embed nothing".
- **Non-zero exit code on argument errors.** Upstream `qbsp`/`vis`/`light` printed their help text and
  returned **0** on an unknown/invalid option or wrong operand count — so build front-ends (TrenchBroom
  compile profiles, scripts) saw "success" and silently shipped a map with *no lighting*. These tools now
  return a non-zero status on a genuine argument error (while `-help`/`-h`/`-?` still returns 0), so the
  failure is actually detected. See `CHANGES.md`.
- **`light -denoise` — OIDN lightmap denoising.** An optional Intel Open Image Denoise pass over the baked
  lightmap, so far fewer samples give clean GI / AO / soft shadows (no denoiser exists upstream). The whole
  lightmap is denoised as **one atlas** in a single pass (one consistent exposure + cross-face context, so no
  per-face tiling/grid), not face-by-face. Optional dependency: if OIDN isn't found at build time, `-denoise`
  is a graceful no-op. See `CHANGES.md`.
- **External mesh occluders (Source `-StaticPropPolys`).** `light` casts accurate mesh-shaped shadows from
  real prop meshes (`.obj` / `.iqm`) instead of collision-hull/brush-proxy approximations. Point it at your
  existing props with `-propshadowclasses "prop_static prop_detail ..."` (reads each entity's
  model/origin/angles/scale — no map edits), or place a one-off `_light_mesh` entity. No new dependency
  (minimal in-repo loaders). See `CHANGES.md`.
- **`light -propvertexlight` — static-prop per-vertex lighting (Source `-StaticPropLighting`).** Bakes the
  finished world lighting at every vertex of each placed **IQM** prop — one record *per placement* — into a
  new `RGBPROPLIGHT` BSPX lump, so an engine can light a prop's sunlit top and shadowed underside differently
  instead of sampling one point for the whole model. Uses the same classnames as `-propshadowclasses`.
  Engine-side consumption (e.g. FTEQW multiplying it over live PBR lighting) is a separate step. See `CHANGES.md`.

**Roadmap** (planned; see `CHANGES.md` for design + status)
- **Denoise AOV guide buffers** — feed OIDN albedo/normal guides for sharper edge preservation (the
  whole-atlas denoise already removes the per-face grid without them, using replicated-border gutters).
- **Alpha-tested ("fence") mesh shadows** — foliage/grate props need the occluder mesh on the *filter*
  geometry with per-triangle alpha, rather than as an unconditional occluder.

## Relationship to upstream & license

This fork tracks ericw-tools **2.0.0-alpha** and remains **GPLv2-or-later** (see `COPYING` / `gpl_v3.txt`).
All original copyrights and credits below are retained; the fork's additions are likewise GPL. Upstream is
the authority for what each option *does* (<https://ericw-tools.readthedocs.io>) — but **not for which
options are on**: this fork changes several defaults (see the note at the top), so upstream's docs are
actively wrong about those. `-upstreamdefaults` makes them right again. Build instructions
are unchanged (`build-windows.ps1` / `build-linux.sh`, CMake + Embree 4 + oneTBB — the `light -denoise`
feature adds an optional Open Image Denoise dependency, auto-disabled if absent).

---

## ericw-tools (upstream README follows)
 - Website:         http://ericwa.github.io/ericw-tools
 - Documentation:
   - 2.0.0-alpha: https://ericw-tools.readthedocs.io
   - 0.18: [qbsp](https://ericwa.github.io/ericw-tools/doc/qbsp.html), [vis](https://ericwa.github.io/ericw-tools/doc/vis.html), [light](https://ericwa.github.io/ericw-tools/doc/light.html), [bspinfo](https://ericwa.github.io/ericw-tools/doc/bspinfo.html), [bsputil](https://ericwa.github.io/ericw-tools/doc/bsputil.html)
 - Maintainer:      Eric Wasylishen (AKA ericw)
 - Email:           ewasylishen@gmail.com

### Original tyurtils:

 - Website: http://disenchant.net
 - Author:  Kevin Shanahan (AKA Tyrann)
 - Email:   tyrann@disenchant.net

## About

ericw-tools is a branch of Tyrann's quake 1 tools, focused on
adding lighting features, mostly borrowed from q3map2. There are a few
bugfixes for qbsp as well. Original readme follows:

A collection of command line utilities for building Quake levels and working
with various Quake file formats. I need to work on the documentation a bit
more, but below are some brief descriptions of the tools.

Included utilities:

 - qbsp    - Used for turning a .map file into a playable .bsp file.

 - light   - Used for lighting a level after the bsp stage. This util was previously known as TyrLite

 - vis     - Creates the potentially visible set (PVS) for a bsp.

 - bspinfo - Print stats about the data contained in a bsp file.

 - bsputil - Simple tool for manipulation of bsp file data

See the doc/ directory for more detailed descriptions of the various
tools capabilities.  See changelog.md for a brief overview of recent
changes or https://github.com/ericwa/ericw-tools for the full changelog and
source code.

## Compiling

Required dependencies:
- [Embree 4](https://github.com/RenderKit/embree)
- [oneTBB](https://github.com/uxlfoundation/oneTBB)

Optional dependencies:
- Python, Sphinx (for building manuals)
- Qt 6 (for `lightpreview` GUI)

Bundled dependencies:
- [fmt](https://github.com/fmtlib/fmt)
- [jsoncpp](https://github.com/open-source-parsers/jsoncpp)
- [nanobench](https://github.com/martinus/nanobench)
- [pareto](https://github.com/alandefreitas/pareto)
- [GoogleTest](https://github.com/google/googletest)
- [stb_image](https://github.com/nothings/stb/blob/master/stb_image.h)
- [stb_image_write](https://github.com/nothings/stb/blob/master/stb_image_write.h)

### Ubuntu 24.04

NOTE: Builds using Ubuntu's embree packages produce a significantly slower `light` (i.e. over twice as slow) than ones released on Embree's GitHub. See `build-linux-64.sh` for a better method. 

```bash
sudo apt update
sudo apt install libembree-dev libtbb-dev cmake build-essential g++ qt6-base-dev
git clone --recursive https://github.com/ericwa/ericw-tools
cd ericw-tools
mkdir build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j 8

# run tests
./tests/tests

# print qbsp help
./qbsp/qbsp --help

# launch lightpreview gui
./lightpreview/lightpreview
```

### Windows, obtaining required dependencies via vcpkg

Open a `cmd` window. First, obtain vcpkg and build the dependencies:

```bat
git clone https://github.com/microsoft/vcpkg
cd vcpkg
.\bootstrap-vcpkg.bat
.\vcpkg.exe install embree tbb
cd ..
```

Next, clone the ericw-tools git repository + submodules:

```bat
git clone --recursive https://github.com/ericwa/ericw-tools
```

Open the `ericw-tools` folder in VS2022 (or higher) as a CMake project.

Go to "Project -> CMake Settings". Under "CMake Toolchain File", press the "..." button and browse to `vcpkg\scripts\buildsystems\vcpkg.cmake`. Then press "Save" to save your CMakeSettings.json.

Once CMake finishes, you should be able to select e.g. `qbsp.exe (qbsp\qbsp.exe)` in the "Select Startup Item" dropdown in the toolbar. (I had to restart VS).

#### IDE Tips - CLion

- Modify the "Google Test" run/debug configuration template to have `--gtest_catch_exceptions=0`, otherwise the  
  debugger doesn't stop on exceptions (segfaults etc.)

  (see: https://youtrack.jetbrains.com/issue/CPP-29559/Clion-LLDB-does-not-break-on-SEH-exceptions-within-GTest)

### macOS 10.15+

```
brew install embree tbb qt@6 cmake
python3 -m pip install sphinx_rtd_theme
git clone --recursive https://github.com/ericwa/ericw-tools
cd ericw-tools
mkdir build
cd build
cmake .. -DCMAKE_PREFIX_PATH="$(brew --prefix embree);$(brew --prefix tbb)" -DCMAKE_BUILD_TYPE=Release
make
```

## Credits

- Kevin Shanahan (AKA Tyrann) for the original [tyrutils](http://disenchant.net/utils)
- id Software (original release of these tools is at https://github.com/id-Software/quake-tools) 
- rebb (ambient occlusion, qbsp improvements)
- q3map2 authors (AO, sunlight2, penumbra, deviance are from [q3map2](https://github.com/TTimo/GtkRadiant/tree/master/tools/quake3/q3map2))
- Spike (hexen 2 support, phong shading, various features)
- MH (surface lights based on MHColour)
- mfx, sock, Lunaran (testing)
- Thanks to users at [func_msgboard](http://www.celephais.net/board/forum.php) for feedback and testing

## License

    This program is free software; you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation; either version 2 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program; if not, write to the Free Software
    Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA  02111-1307  USA

Builds using Embree are licensed under GPLv3+ for compatibility with the
Apache license.
