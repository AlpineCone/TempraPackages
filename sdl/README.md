# SDL3

SDL 3.4.22 from https://libsdl.org, under the license in `LICENSE.txt`. Tempra builds it from
`project.tempra`, without CMake or other tools.

## What is in it

Everything that SDL has for Linux, Windows and macOS is turned on:

| | Linux | Windows | macOS |
|---|---|---|---|
| Windows | Wayland, X11, KMS/DRM, OpenVR | Windows, OpenVR | Cocoa |
| Drawing | OpenGL, OpenGL ES, Vulkan, GPU | Direct3D 9, 11 and 12, OpenGL, OpenGL ES, Vulkan, GPU | Metal, OpenGL, OpenGL ES, Vulkan, GPU |
| GPU interface | Vulkan | Direct3D 12, Vulkan | Metal, Vulkan |
| Sound | PipeWire, PulseAudio, ALSA, JACK, sndio, OSS | WASAPI, DirectSound | Core Audio |
| Cameras | PipeWire, V4L2 | Media Foundation | Core Media |
| Joysticks and gamepads | evdev, HIDAPI | XInput, DirectInput, Raw Input, Windows.Gaming.Input, HIDAPI | IOKit, Game Controller, HIDAPI |
| Force feedback | evdev, HIDAPI | DirectInput, HIDAPI | IOKit, HIDAPI |
| Sensors | in gamepads | Sensor API, in gamepads | in gamepads |

On all three there are also drawing without a graphics card, windows that nobody sees, sound that
goes into a file, joysticks made by the program, file dialogs, icons next to the clock, the state
of the battery, and the storage of Steam. Linux has input methods (IBus and Fcitx) and io_uring too.

Libraries of the system that not every computer has are loaded when the program starts. If one is
not there, SDL takes the next way that works. Nothing has to be installed to build a program.

## In browsers

For `--target web` there are windows, drawing without a graphics card, sound, cameras, gamepads,
sensors and the state of the battery. Not there: the GPU interface, OpenGL, the clipboard, dialogs for
files, threads, and files that stay.

A program may not wait for the next picture, because the browser shows nothing before the program gives
way. Instead of a loop in `main`, give SDL the functions that it calls: `SDL_EnterAppMainCallbacks` works
on every system, and [the test](tests/web/source/main.tempra) shows how. SDL draws into the element
`#canvas` of the page. If there is no canvas, it makes one.

SDL has pieces of JavaScript in its C code, which become functions when they first run. A page with a
`Content-Security-Policy` has to allow `'unsafe-eval'` for that.

## Turning parts off

A program that needs less gets smaller this way. The names go into `definitions` of the project
that uses the package, and the files of the package stay as they are. The compiled library has all parts, so this
needs the source files, which `tempra add sdl --sources` or `tempra update sdl --sources` gets:

```tempra
Project project = Project
{
    name = "game",
    packages = [Package { name = "sdl", path = "libraries/sdl", hash = "..." }],
    definitions = ["SDL_NO_CAMERA", "SDL_NO_SENSOR", "SDL_NO_TRAY"],
};
```

On macOS, SDL can only show a picture if Metal or OpenGL is there, also for drawing without a graphics
card.

The functions of a part that is off are still there, and report an error when they are called. A name
that is not in these lists changes nothing, so look out for typing mistakes.

**Whole parts**

| Name | What it turns off |
|---|---|
| `SDL_NO_AUDIO` | Sound |
| `SDL_NO_CAMERA` | Cameras |
| `SDL_NO_DIALOG` | Dialogs for files and folders |
| `SDL_NO_GPU` | The GPU interface, and drawing with it |
| `SDL_NO_HAPTIC` | Force feedback |
| `SDL_NO_HIDAPI` | Direct access to USB and Bluetooth devices, which many gamepads use |
| `SDL_NO_JOYSTICK` | Joysticks and gamepads |
| `SDL_NO_POWER` | The state of the battery |
| `SDL_NO_RENDER` | `SDL_Renderer`, with all its ways to draw |
| `SDL_NO_SENSOR` | Sensors of the computer |
| `SDL_NO_STEAM` | The storage of Steam |
| `SDL_NO_TRAY` | Icons next to the clock |
| `SDL_NO_VIDEO` | Windows, and with them drawing, the GPU interface and cameras |

**Ways to draw**

`SDL_NO_DIRECT3D9`, `SDL_NO_DIRECT3D11`, `SDL_NO_DIRECT3D12`, `SDL_NO_METAL`, `SDL_NO_OPENGL` (OpenVR
needs it, and goes too), `SDL_NO_OPENGLES`, `SDL_NO_VULKAN`

**Ways to show windows**

`SDL_NO_KMSDRM`, `SDL_NO_LIBDECOR` (borders of windows on Wayland), `SDL_NO_OFFSCREEN`,
`SDL_NO_OPENVR`, `SDL_NO_WAYLAND`, `SDL_NO_X11`

**Ways to play and record sound**

`SDL_NO_ALSA`, `SDL_NO_DIRECTSOUND`, `SDL_NO_DISKAUDIO`, `SDL_NO_JACK`, `SDL_NO_OSS`,
`SDL_NO_PIPEWIRE` (cameras use it too), `SDL_NO_PULSEAUDIO`, `SDL_NO_SNDIO`, `SDL_NO_WASAPI`

**Other libraries on Linux**

`SDL_NO_DBUS` (also turns off input methods), `SDL_NO_FRIBIDI` and `SDL_NO_LIBTHAI` (Arabic, Hebrew
and Thai in message boxes on X11), `SDL_NO_IBUS`, `SDL_NO_LIBUDEV` (finds devices that are plugged in
later), `SDL_NO_LIBURING`, `SDL_NO_LIBUSB`

## What is left out

- Systems other than Linux, Windows, macOS, Android and browsers.
- GameInput on Windows, because the license of Microsoft does not allow sharing its header. SDL does
  not use it unless it is asked to. It is turned on by itself if `gameinput.h` is in a folder of
  `includeFolders`, in one of its versions 0 to 3.
- Video drivers for graphics chips of the first Raspberry Pis and of Vivante, which need libraries
  that only those devices have. KMS/DRM works on newer ones.
- `SDL_test`, with which SDL tests itself.

## Where the files are from

- `src` and `include` are from SDL. Nothing in them was changed.
- `config` has the settings. Those for Windows, macOS and Android are from SDL.
- `parts` has small files around those of SDL that do not look at the settings.
- `android/org` has the part of SDL that is Java. An app needs it, together with a manifest and the
  library that `tempra build --target arm64-android` makes. `android/library.cpp` was written for this
  package.
- `web/sdl.js` was written for this package. It has the functions of Emscripten that SDL calls, and
  `web/include` has their headers.
- `wayland` was made by `wayland-scanner` 1.22 from the files in `wayland-protocols` of SDL.
- `linux` has the headers of other libraries that SDL needs on Linux, from Ubuntu 24.04. Only
  `ibus.h` was written for this package. The libraries themselves are not in here. Their licenses
  are in `linux/licenses`.
