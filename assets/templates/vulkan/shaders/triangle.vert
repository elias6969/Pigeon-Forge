#version 450

layout(location = 0) out vec3 fragColor;

// Clip-space corners. gl_VertexIndex selects one, so there is no vertex buffer yet.
vec2 positions[3] = vec2[](
    vec2(0.0, -0.5),
    vec2(0.5, 0.5),
    vec2(-0.5, 0.5)
);

vec3 colors[3] = vec3[](
    vec3(0.95, 0.35, 0.30),
    vec3(0.35, 0.85, 0.45),
    vec3(0.30, 0.55, 0.95)
);

void main() {
    gl_Position = vec4(positions[gl_VertexIndex], 0.0, 1.0);
    fragColor = colors[gl_VertexIndex];
}
