#version 330 core

in vec3 vColor;
out vec4 fragColor;

// Multiplied with the vertex color so there is one uniform to experiment with.
uniform vec4 tint;

void main() {
  fragColor = vec4(vColor, 1.0) * tint;
}
