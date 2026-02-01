#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec2 TexCoords;

void main() {
  vec3 color = vec3(TexCoords, 0.0);
  FragColor = vec4(color, 1.0);
}
