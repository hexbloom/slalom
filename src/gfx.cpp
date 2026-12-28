#include "gfx.h"
#include "platform.h"

namespace Game {

constexpr char VERTEX_SHADER[] =
R"( #version 300 es

    layout(location = 0) in vec2 aPosition;

    void main() {
        gl_Position = vec4(aPosition, 0.0, 1.0);
    }
)";

constexpr char FRAGMENT_SHADER[] = 
R"( #version 300 es

    precision highp float;

    out vec4 outColor;

    void main()
    {
        outColor = vec4(1.0, 0.2, 0.1, 1.0);
    }
)";

void Gfx::init() {
    platformGfxClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    GfxHandle vertShader = platformGfxCreateShader(GfxShaderType::Vertex, VERTEX_SHADER);
    GfxHandle fragShader = platformGfxCreateShader(GfxShaderType::Fragment, FRAGMENT_SHADER);
    if (vertShader == GFX_HANDLE_INVALID || fragShader == GFX_HANDLE_INVALID) {
        return;
    }

    mProgram = platformGfxCreateProgram(vertShader, fragShader);

    constexpr float TRIANGLE_VERTICES[] = {
         0.0f,  0.7f,
        -0.7f, -0.7f,
         0.7f, -0.7f
    };
    mBuffer = platformGfxCreateBuffer(TRIANGLE_VERTICES, sizeof(TRIANGLE_VERTICES) / sizeof(float));
}

void Gfx::render() {
    platformGfxClear(); 
    platformGfxDraw(mProgram, mBuffer, 3);
}

}
