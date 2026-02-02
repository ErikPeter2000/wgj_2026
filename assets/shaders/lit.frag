#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 objectColor;
uniform vec3 viewPos;
uniform float ambientStrength;
uniform float diffuseStrength;
uniform float specularStrength;
uniform float shininess;

const int MAX_LIGHTS = 16;

struct PointLight {
  vec3 position;
  vec3 color;
  float intensity;
};

uniform int numLights;
uniform PointLight lights[MAX_LIGHTS];

vec3 calculatePointLight(PointLight light, vec3 norm, vec3 fragPos, vec3 viewDir) {
  // Ambient
  vec3 ambient = ambientStrength * light.color;
  
  // Diffuse
  vec3 lightDir = normalize(light.position - fragPos);
  float diff = max(dot(norm, lightDir), 0.0);
  vec3 diffuse = diffuseStrength * diff * light.color;
  
  // Specular
  vec3 reflectDir = reflect(-lightDir, norm);
  float spec = pow(max(dot(viewDir, reflectDir), 0.0), shininess);
  vec3 specular = specularStrength * spec * light.color;
  
  // Attenuation based on distance
  float distance = length(light.position - fragPos);
  float attenuation = 1.0 / (1.0 + 0.09 * distance + 0.032 * distance * distance);
  
  return (ambient + diffuse + specular) * light.intensity * attenuation;
}

void main() {
  vec3 norm = normalize(Normal);
  vec3 viewDir = normalize(viewPos - FragPos);
  
  vec3 result = vec3(0.0);
  
  // Apply all lights
  for (int i = 0; i < numLights; ++i) {
    result += calculatePointLight(lights[i], norm, FragPos, viewDir);
  }
  
  vec3 finalColor = objectColor * result;
  FragColor = vec4(finalColor, 1.0);
}
