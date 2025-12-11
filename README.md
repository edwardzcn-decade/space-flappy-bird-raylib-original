# Space Flappy Bird (raylib version)

Cross-platform port the original EasyX-based [Space Flappy Bird](https://github.com/edwardzcn-decade/space-flappy-bird-original) to raylib. Logic/function names mirror the legacy project; rendering/input use raylib.

## Layout
- `assets/` — Assets (filenames unchanged).
- `src/` — Main logic
- `scripts/run.sh` — One-command build+run (CMake).
- `CMakeLists.txt` — CMake config with raylib find-or-fetch.


## EasyX → raylib API mapping (used/needed here)
| Purpose | EasyX | raylib |
| --- | --- | --- |
| window init/title | `initgraph`, `SetWindowText` | `InitWindow(width, height, title)` |
| close window | `closegraph` | `CloseWindow()` |
| frame begin/end | `BeginBatchDraw` / `FlushBatchDraw` | `BeginDrawing()` / `EndDrawing()` |
| load image | `loadimage` | `LoadTexture` (or `LoadImage` + `LoadTextureFromImage`) |
| transparent blit | `putimage` + `SRCERASE/SRCINVERT` with mask/real | `DrawTexture` with PNG/GIF alpha |
| text | `settextstyle`, `outtextxy` | `DrawText` / `DrawTextEx` |
| sleep/frame pacing | `Sleep`, busy loop | `SetTargetFPS`, `GetFrameTime`, optional `WaitTime` |
| keyboard (space/esc/menu) | `_kbhit`, `_getch` | `IsKeyPressed`, `GetKeyPressed` |
| username input | `InputBox` | custom UI + `GetCharPressed` text capture |

## Build & run
Prereqs: CMake ≥ 3.21, C++17 compiler; raylib installed or allow CMake to FetchContent it.

```bash
./scripts/run.sh
```
- Build directory: `build/`
- Binary: `build/flappy-bird` (or `.exe` on Windows)

## Notes
- Assets stay in `assets/` with original filenames. Point your loading code to `assets/<name>`.
- Skeleton main currently shows a placeholder window; replace with the ported gameplay.

> [!Notice]
>
> **This project is for reference**. Further features please see another repository.

## License

Code is still licensed under [Apache 2.0](./LICENSE).

All images and graphic assets under `/assets` are licensed under [CC BY 4.0](./SpaceFlappyBirdAssets/LICENSE) and require attribution.
