
#version 330 core

const int MAX_NUMBER_OF_POINT_LIGHTS = 16;
const int MAX_NUMBER_OF_SPOT_LIGHTS = 16;

uniform sampler2D texture_diffuse;
uniform sampler2D texture_specular;
uniform sampler2D shadowMap;
uniform samplerCube shadowCubeMap;

struct Material
{
    float shininess;
};

struct DirLight
{
    vec3 position;
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

	int shadows;
};

struct PointLight
{
    vec3 position;

    float constant;
    float linear;
    float quadratic;
    
	float scale;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;

	int shadows;
};

struct SpotLight
{
	vec3 position;
	vec3 direction;
	float cutOff;
    float outerCutOff;
    
    float constant;
    float linear;
    float quadratic;
    
    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;
in vec4 FragPosLightSpace;

out vec4 color;

uniform vec3 viewPos;

uniform vec3 lightPos;

uniform float far_plane;

uniform int numberOfPointLights;
uniform int numberOfSpotLights;

uniform DirLight dirLight;
uniform PointLight pointLights[MAX_NUMBER_OF_POINT_LIGHTS];
uniform SpotLight spotLights[MAX_NUMBER_OF_SPOT_LIGHTS];
uniform Material material;

// Function prototypes
float CalcDirShadow(float dotLightNormal);
float CalcPointShadow(vec3 fragPos);

vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir);
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir);

vec3 offsets[25] = vec3[]
(
	vec3(0, 0, 0),		vec3(0, 1,  1),		vec3( 0, -1,  1),
	vec3( 0, -1, -1),	vec3( 0, 1, -1),	vec3(0, 0, -1),
	vec3(0, 0, 1),		vec3(0, -1, 0),		vec3(0, 1, 0),

	vec3(1, 0, 0),							vec3(1, -1, 1),
	vec3(1, -1, -1),	vec3(1, 1, -1),		vec3(1, 0, -1),
	vec3(1, 0, 1),		vec3(1, -1, 0),		vec3(1, 1, 0),

	vec3(-1, 0, 0),		vec3(-1, 1, 1),		vec3(-1, -1, 1),
						vec3(-1, 1, -1),	vec3(-1, 0, -1),
	vec3(-1, 0, 1),		vec3(-1, -1, 0),	vec3(-1, 1, 0)
);



void main()
{
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);
    
	// results for single dir light
    vec3 result = CalcDirLight(dirLight, norm, viewDir);

    // number of point and results
    for (int i = 0; i < numberOfPointLights; i++)
    {
        result += CalcPointLight(pointLights[i], norm, FragPos, viewDir);
    }

    // number of spot and results
    for (int i = 0; i < numberOfSpotLights; i++)
    {
        result += CalcSpotLight(spotLights[i], norm, FragPos, viewDir);
    }

    color = vec4(result, 1.0);
}

// shadow function
float CalcDirShadow(float dotLightNormal)
{
	//changing fragposlightspace to range of [0, 1]
	vec3 pos = FragPosLightSpace.xyz * 0.5 + 0.5;
	// fix the z values which are outside of the rage
	if (pos.z > 1.0)
	{
		pos.z = 1.0;
	}
	// to fix the akne seen 
	float bias = max(0.0025 * (1.0 - dotLightNormal), 0.0005);

	float shadow = 0.0;

	//PCF
	// texel size being 2048x2048
	vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
	for (int x = -1; x <= 1; ++x)
	{
		for (int y = -1; y <= 1; ++y)
		{
			float depth = texture(shadowMap, pos.xy + vec2(x, y) * texelSize).r;
			shadow += (depth + bias) < pos.z ? 0.0 : 1.0;
		}
	}
	return shadow / 9.0;

	// without PCF
	//float depth = texture(shadowMap, pos.xy).r;
	//shadow = (depth + bias) < pos.z ? 0.0 : 1.0;
	//return shadow;
	
}

float CalcPointShadow(vec3 fragPos)
{
	//calculate the vec from  fragpos to light pos
	vec3 lightToFrag = fragPos - lightPos;
	//calculate the magnitude from light to frag
	float lengthLightToFrag = length(lightToFrag);
	
	//with PCF
	lightToFrag = normalize(lightToFrag);
	float shadow = 0.0;
	float bias = 0.15;
	int samples = 25;

	float radious = 1.0 / 1000.0;

	radious *= clamp( length(viewPos - fragPos), 0.2, 6);

	for (int i = 0; i < samples; ++i)
	{
		float depth = texture(shadowCubeMap, lightToFrag + offsets[i] * radious).r;
		depth *= far_plane;
		shadow += (depth + bias < lengthLightToFrag) ? 0.0 : 1.0;
	}

	return shadow / float(samples);


	// without PCF
	//float depth = texture(shadowCubeMap, lightToFrag).r;
	//depth *= far_plane;

	//float bias = 0.05;
	//return (depth + bias) < length(lightToFrag) ? 0.0 : 1.0;
}

// calculation for directional light
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir)
{
	
    vec3 lightDir = normalize(light.position);

    float dotLightNormal = dot(normal, lightDir);

    // Diffuse
    float diff = max((dotLightNormal), 0.0);
    
    // Specular
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    
    // results
    vec3 ambient = light.ambient * vec3(texture(texture_diffuse, TexCoords));
    vec3 diffuse = light.diffuse * diff * vec3(texture(texture_diffuse, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(texture_specular, TexCoords));

	//float shadow = CalcDirShadow(dotLightNormal);
	//return (shadow * (diffuse + specular) + ambient);

	if (light.shadows == 1){
		float shadow = CalcDirShadow(dotLightNormal);
		return ((shadow) * (diffuse + specular) + ambient);
	}
	else if(light.shadows  == 0)
	{
		return (diffuse + specular + ambient);
	}
}

// calculation for PointLight light
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    
    // Diffuse
    float diff = max(dot(normal, lightDir ), 0.0);
    
    // Specular
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    
    // Attenuation
    float distance = (1.0f / light.scale) * (length(light.position - fragPos));
    float attenuation = 1.0f / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    
    // Combine
    vec3 ambient = light.ambient * vec3(texture(texture_diffuse, TexCoords));
    vec3 diffuse = light.diffuse * diff * vec3(texture(texture_diffuse, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(texture_specular, TexCoords));
    
    ambient *= attenuation;
	diffuse *= attenuation;
    specular *= attenuation;
    
	//float shadow = CalcPointShadow(fragPos);

	if (light.shadows == 1){
		float shadow = CalcPointShadow(fragPos);
		return (shadow * (diffuse + specular) + ambient);
	}
	else if(light.shadows  == 0)
	{
		return (diffuse + specular + ambient);
	}
}

vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
	vec3 lightDir = normalize(light.position - fragPos);
    
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    
    // Specular
	vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    
    // Attenuation
    float distance = length(light.position - fragPos);
	float attenuation = 1.0f / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    
    // Spotlight
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
    
    // Results
    vec3 ambient = light.ambient * vec3(texture(texture_diffuse, TexCoords));
    vec3 diffuse = light.diffuse * diff * vec3(texture(texture_diffuse, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(texture_specular, TexCoords));
    
    ambient *= attenuation * intensity;
    diffuse *= attenuation * intensity;
	specular *= attenuation * intensity;
    
    return (ambient + diffuse + specular);
}