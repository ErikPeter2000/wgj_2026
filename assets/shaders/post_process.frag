#version 330 core

out vec4 FragColor;

in vec2 TexCoords;

uniform sampler2D colorTexture;
uniform sampler2D depthTexture;

void main() {
  FragColor = mix(texture(colorTexture, TexCoords), texture(depthTexture, TexCoords), 0.001);
}

