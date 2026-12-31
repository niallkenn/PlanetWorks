#version 330 core

struct Material {
	sampler2D texture_diffuse;
	sampler2D texture_specular;
	sampler2D texture_emission;

	int texture_flags;

	float emission_strength;
	float shininess;
};

struct DirLight {
	vec3 direction;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

struct PointLight {
	vec3 position;

	float constant;
	float linear;
	float quadratic;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;
};

#define MAX_POINT_LIGHTS 64

out vec4 FragColour;

uniform vec3 viewPos;
uniform Material material;
uniform DirLight dirLight;
uniform PointLight pointLights[MAX_POINT_LIGHTS];
uniform int numPointLights = 0;
uniform bool unlit = false;

in vec3 Normal;
in vec3 FragPos;
in vec2 texCoords;

vec3 CalculateDirLight(DirLight light, vec3 normal, vec3 viewDir);
vec3 CalculatePointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalculateUnlit();
bool hasDiffuse();
bool hasSpecular();
bool hasEmission();

void main()
{
	if (unlit)
	{
		FragColour = vec4(CalculateUnlit(), 1.0);
		return;
	}
	vec3 norm = normalize(Normal);
	vec3 viewDir = normalize(viewPos - FragPos);

	vec3 lighting = CalculateDirLight(dirLight, norm, viewDir);

	for (int i = 0; i < numPointLights; i++)
		lighting += CalculatePointLight(pointLights[i], norm, FragPos, viewDir);

	vec3 emission = vec3(0.0);
	if (hasEmission())
	{
		emission = texture(material.texture_emission, texCoords).rgb * material.emission_strength;
	}

	FragColour = vec4(lighting + emission, 1.0);
}

vec3 CalculateDirLight(DirLight light, vec3 normal, vec3 viewDir)
{
	vec3 lightDir = normalize(-light.direction);

	float diff = 0.0;
	float spec = 0.0;
	vec3 reflectDir = vec3(0.0);
	vec3 diffuse = vec3(0.0);
	vec3 specular = vec3(0.0);

	if (hasDiffuse())
	{
		diff = max(dot(normal, lightDir), 0.0);
		diffuse = light.diffuse * diff * vec3(texture(material.texture_diffuse, texCoords));
	}

	if (hasSpecular())
	{
		reflectDir = reflect(-lightDir, normal);
		spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);

		specular = light.specular * spec * vec3(texture(material.texture_specular, texCoords));
	}

	vec3 ambient = light.ambient * vec3(texture(material.texture_diffuse, texCoords));
	return (ambient + diffuse + specular);
}

vec3 CalculatePointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
	vec3 lightDir = normalize(light.position - fragPos);

	float diff = 0.0;
	float spec = 0.0;
	vec3 reflectDir = vec3(0.0);
	vec3 diffuse = vec3(0.0);
	vec3 specular = vec3(0.0);

	if (hasDiffuse())
	{
		diff = max(dot(normal, lightDir), 0.0);
		diffuse = light.diffuse * diff * vec3(texture(material.texture_diffuse, texCoords));
	}

	if (hasSpecular())
	{
		reflectDir = reflect(-lightDir, normal);
		spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
		specular = light.specular * spec * vec3(texture(material.texture_specular, texCoords));
	}

	float distance = length(light.position - fragPos);
	float attenuation = 1.0 / (light.constant + light.linear * distance +
							light.quadratic * (distance * distance));

	vec3 ambient = light.ambient * vec3(texture(material.texture_diffuse, texCoords));

	ambient *= attenuation;
	diffuse *= attenuation;
	specular *= attenuation;
	
	return (ambient + diffuse + specular);
}

bool hasDiffuse()
{
	return (material.texture_flags & (1 << 0)) != 0;
}

bool hasSpecular()
{
	return (material.texture_flags & (1 << 1)) != 0;
}

bool hasEmission()
{
	return (material.texture_flags & (1 << 2)) != 0;
}

vec3 CalculateUnlit()
{
	vec3 returnColour = vec3(0.0);

	if (hasDiffuse())
	{
		returnColour += texture(material.texture_diffuse, texCoords).rgb;
	}

	if (hasEmission())
	{
		returnColour += texture(material.texture_emission, texCoords).rgb * material.emission_strength;
	}

	return returnColour;
}