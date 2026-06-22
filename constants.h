#pragma once

namespace Config {
    // window
    int const SCREEN_WIDTH  { 1280 };
    int const SCREEN_HEIGHT { 720  };
    unsigned int const FPS  { 60   };

    // grid
    int const TILE { 24    };
    int const COLS { SCREEN_WIDTH  / TILE };
    int const ROWS { SCREEN_HEIGHT  / TILE };

    // gameplay
    float const STEP { 0.12f };
}