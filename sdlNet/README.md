# SDL_net

SDL_net 3.2.0 from https://github.com/libsdl-org/SDL_net, for connections to other computers, over TCP and UDP. Its
license is in `LICENSE.txt`. Tempra builds it from `project.tempra`. Nothing has to be installed.

```tempra
unsafe import c "SDL3_net/SDL_net.h" as net;
```

[The test](tests/source/main.tempra) is a server and its client at the same time.

It works on Linux, Windows, macOS and Android. On Android, the manifest of the app needs the permission
`android.permission.INTERNET`. **Browsers do not let a page open such connections.** There, all functions exist, but
`net.NET_Init()` says that it failed.

## Where the files are from

`src` and `include` are from SDL_net. Nothing in them was changed. The files for Haiku were left out.
