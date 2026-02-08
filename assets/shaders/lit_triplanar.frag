#version 330 core
out vec4 FragColor;

in vec3 FragPos;
in vec2 TexCoords;
in vec3 WorldNormal;

uniform vec3 baseColor;
uniform sampler2D baseColorTexture;
uniform bool hasBaseColorTexture;

uniform sampler2D metallicRoughnessTexture;
uniform bool hasMetallicRoughnessTexture;
uniform float metallicFactor;
uniform float roughnessFactor;

uniform sampler2D normalTexture;
uniform bool hasNormalTexture;

uniform vec3 viewPos;

uniform float triplanarScale = 1.0;
uniform float triplanarSharpness = 4.0;

const int MAX_LIGHTS = 16;

struct Light {
  int type;
  vec3 position;
  vec3 color;
  float intensity;
  float range;
  float innerAngle;
  float outerAngle;
  vec3 direction;
};

uniform int numLights;
uniform Light lights[MAX_LIGHTS];

vec3 calculateLight(Light light, vec3 norm, vec3 fragPos, vec3 viewDir, vec3 albedo, float metallic, float roughness) {
  vec3 lightDir = normalize(light.position - fragPos);
  
  // Attenuation
  float distance = length(light.position - fragPos);
  if (distance > light.range) return vec3(0.0);
  
  float attenuation = 1.0 / (1.0 + 0.09 * distance + 0.032 * distance * distance);
  // Smoothly fade out near the range limit
  attenuation *= clamp(1.0 - (distance / light.range), 0.0, 1.0);

  // Spotlight effect
  if (light.type == 1) {
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.innerAngle - light.outerAngle;
    float spotIntensity = clamp((theta - light.outerAngle) / epsilon, 0.0, 1.0);
    attenuation *= spotIntensity;
  }
  
  // Diffuse
  float diff = max(dot(norm, lightDir), 0.0);
  vec3 diffuse = (1.0 - metallic) * diff * light.color * albedo;
  
  // Specular
  vec3 reflectDir = reflect(-lightDir, norm);
  float specPower = mix(256.0, 2.0, roughness);
  float spec = pow(max(dot(viewDir, reflectDir), 0.0), specPower);
  vec3 specular = spec * light.color * mix(vec3(0.04), albedo, metallic);
  
  return (diffuse + specular) * light.intensity * attenuation;
}

void main() {
  // Blending weights
  vec3 weights = pow(abs(WorldNormal), vec3(triplanarSharpness));
  weights /= (weights.x + weights.y + weights.z);

  // Albedo
  vec3 albedo = baseColor;
  if (hasBaseColorTexture) {
    vec3 colX = texture(baseColorTexture, FragPos.zy * triplanarScale).rgb;
    vec3 colY = texture(baseColorTexture, FragPos.xz * triplanarScale).rgb;
    vec3 colZ = texture(baseColorTexture, FragPos.xy * triplanarScale).rgb;
    albedo *= (colX * weights.x + colY * weights.y + colZ * weights.z);
  }

  // NormalMapping
  vec3 norm;
  if (hasNormalTexture) {
    vec3 tNormalX = texture(normalTexture, FragPos.zy * triplanarScale).rgb * 2.0 - 1.0;
    vec3 tNormalY = texture(normalTexture, FragPos.xz * triplanarScale).rgb * 2.0 - 1.0;
    vec3 tNormalZ = texture(normalTexture, FragPos.xy * triplanarScale).rgb * 2.0 - 1.0;

    // Swizzle to world space
    vec3 axisSign = sign(WorldNormal);
    tNormalX.z *= axisSign.x;
    tNormalY.z *= axisSign.y;
    tNormalZ.z *= axisSign.z;
    
    vec3 worldNormalX = vec3(tNormalX.z, tNormalX.y, tNormalX.x);
    vec3 worldNormalY = vec3(tNormalY.x, tNormalY.z, tNormalY.y);
    vec3 worldNormalZ = vec3(tNormalZ.x, tNormalZ.y, tNormalZ.z);
    
    norm = normalize(worldNormalX * weights.x + worldNormalY * weights.y + worldNormalZ * weights.z);
  } else {
    norm = WorldNormal;
  }

  // Metallic & Roughness
  float metallic = metallicFactor;
  float roughness = roughnessFactor;
  if (hasMetallicRoughnessTexture) {
    vec3 mrX = texture(metallicRoughnessTexture, FragPos.zy * triplanarScale).rgb;
    vec3 mrY = texture(metallicRoughnessTexture, FragPos.xz * triplanarScale).rgb;
    vec3 mrZ = texture(metallicRoughnessTexture, FragPos.xy * triplanarScale).rgb;
    vec3 mr = mrX * weights.x + mrY * weights.y + mrZ * weights.z;
    metallic *= mr.b;
    roughness *= mr.g;
  }

  vec3 viewDir = normalize(viewPos - FragPos);
  vec3 result = vec3(0.0);
  
  // Ambient
  result += 0.1 * albedo;

  // Apply all lights
  for (int i = 0; i < numLights; ++i) {
    result += calculateLight(lights[i], norm, FragPos, viewDir, albedo, metallic, roughness);
  }
  
  FragColor = vec4(result, 1.0);
}
