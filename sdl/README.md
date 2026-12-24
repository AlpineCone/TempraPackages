# SDL for the editor

SDL 3.4.22 from https://libsdl.org, under the license in `LICENSE.txt`. Tempra builds it from
`project.tempra`, without CMake or other tools.

Nothing in `src` and `include` was changed. Left out are systems other than Linux, Windows and
macOS, and what an editor does not need: sound, cameras, joysticks, sensors, the GPU interface,
Vulkan, and all but one way of drawing per system besides the one that needs no graphics card.
`config/SDL_build_config.h` turns these parts off.

`x11` has the headers of the X Window System that SDL needs on Linux, from Debian. Each of them
names its license. The libraries themselves are loaded when the program starts, if they are
there.
