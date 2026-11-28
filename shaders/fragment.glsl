#version 330 core

in vec3 Normal;
in vec3 FragPos;

out vec4 FragColor;

uniform vec3 lightDirection;
uniform vec3 voxelColor;

void main() {
  vec3 norm = normalize(Normal);

  float ambient = 0.25;

  float diffuse = max(dot(norm, normalize(-lightDirection)), 0.0);

  float lighting = ambient + diffuse * 0.75;

  FragColor = vec4(voxelColor * lighting, 1.0);
}

