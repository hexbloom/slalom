#pragma once

namespace Game {

constexpr char TERRAIN_VERTEX_SHADER[] =
R"( #version 300 es

    layout(location = 0) in vec3 aPos;

    uniform mat4 uView;
    uniform mat4 uViewProj;

    out float vDistance;
    out float vHeight;

    void main() {
        vec4 viewPosition = uView * vec4(aPos, 1.0);

        vDistance = -viewPosition.z;
        vHeight = aPos.y;

        gl_Position = uViewProj * vec4(aPos, 1.0);
    }
)";

constexpr char TERRAIN_FRAGMENT_SHADER[] = 
R"( #version 300 es

    precision highp float;

    in float vDistance;
    in float vHeight;

    out vec4 outColor;

    void main() {
        vec3 skyColor = vec3(0.0, 0.0, 0.0);
        vec3 lowColor = vec3(0.1, 0.2, 0.3);
        vec3 highColor = vec3(0.2, 0.3, 0.2);

        float heightMap = smoothstep(-10.0, 0.0, vHeight);
        float fog = smoothstep(35.0, 200.0, vDistance);
        vec3 terrainColor = mix(lowColor, highColor, heightMap);

        outColor = vec4(mix(terrainColor, skyColor, fog), 1.0);
    }
)";

constexpr char OBJECT_VERTEX_SHADER[] =
R"( #version 300 es

    layout(location = 0) in vec3 aPos;

    uniform mat4 uView;
    uniform mat4 uViewProj;
    uniform mat4 uModel;

    out float vDistance;

    void main() {
        vec4 worldPosition = uModel * vec4(aPos, 1.0);
        vec4 viewPosition = uView * worldPosition;

        vDistance = -viewPosition.z;

        gl_Position = uViewProj * worldPosition;
    }
)";

constexpr char OBJECT_FRAGMENT_SHADER[] =
R"( #version 300 es

    precision highp float;

    in float vDistance;

    out vec4 outColor;

    void main() {
        vec3 skyColor = vec3(0.0, 0.0, 0.0);
        vec3 objectColor = vec3(1.0, 0.0, 0.0);

        float fog = smoothstep(35.0, 200.0, vDistance);
        outColor = vec4(mix(objectColor, skyColor, fog), 1.0);
    }
)";

}
