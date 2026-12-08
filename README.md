# Dr. Driving PSP

An original PSP homebrew driving prototype inspired by mobile city-driving games. This is not an official port and does not include assets or code from the original Dr. Driving.

## Build

The project targets the PSP SDK (pspdev).

```sh
make
```

The build produces `EBOOT.PBP` in the project root.

## Controls

- D-pad left/right: steer
- Cross: accelerate
- Square: brake
- Start: exit

## Current prototype

- PSP GU/GUM 3D rendering
- Follow camera
- Simple player car made from procedural geometry
- Road, lane markings, sidewalks, and low-poly city buildings
- Basic acceleration, braking, and steering

This is an early prototype. Traffic, missions, parking objectives, car selection, and polished vehicle physics are not implemented yet.

## GitHub Actions

Every push to `main` attempts a PSP SDK build and uploads `EBOOT.PBP` as an artifact when compilation succeeds.


The prototype uses procedural geometry and is still awaiting a successful CI build and real PSP hardware testing.
