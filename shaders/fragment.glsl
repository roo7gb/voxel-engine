#version 330 core

in vec3 Normal;
in vec3 FragPos;
in vec2 TexCoords;

out vec4 FragColor;

uniform sampler2D textureAtlas;
uniform vec3 lightDirection;

void main() {
  vec4 texColor = texture(textureAtlas, TexCoords);

  vec3 norm = normalize(Normal);

  float ambient = 0.25;

  float diffuse = max(dot(norm, normalize(-lightDirection)), 0.0);

  float lighting = ambient + diffuse * 0.75;

  FragColor = vec4(texColor.rgb * lighting, texColor.a);
}

