#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoords;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in vec3 aTangent;
layout (location = 4) in vec3 aBitangent;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

out vec3 FragPos;
out vec2 TexCoords;
out vec3 WorldNormal;
out vec3 WorldTangent;
out vec3 WorldBitangent;

void main()
{
  vec4 worldPos = model * vec4(aPos, 1.0);
  gl_Position = projection * view * worldPos;
  
  FragPos = worldPos.xyz;
  TexCoords = aTexCoords;
  mat3 normalMatrix = mat3(transpose(inverse(model)));
  WorldNormal = normalize(normalMatrix * aNormal);
  WorldTangent = normalize(normalMatrix * aTangent);
  WorldBitangent = normalize(normalMatrix * aBitangent);
}
