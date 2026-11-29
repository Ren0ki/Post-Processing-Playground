#version 400
struct Material 
{
	sampler2D diffuse;
	sampler2D specular;
	float shininess;
};

struct PointLight
{
	vec3 direction;
	vec3 position;

	vec3 ambient;
	vec3 diffuse;
	vec3 specular;

	float constant;
	float linear;
	float quadratic;
};

uniform sampler2D diffuse_tex;

//user vars
uniform float time;
uniform float bright;
uniform vec3 viewPos;

//instances
uniform Material mat;
uniform PointLight point;

in vec3 fragPos;
in vec3 normal;
in vec2 tex_coord;

out vec4 fragColor; //the output color for this fragment   
out vec4 tex;

void main(void)
{   

//FIH
tex = texture(diffuse_tex, tex_coord) * bright; //read color from texture and assign to outgoing fragment 
vec3 n = normalize(normal);

//POINT COLORS
vec3 pointAmbient = vec3(1.0, 0.0, 0.0);
vec3 pointDiffuse = vec3(0.0, 1.0, 0.0);
vec3 pointSpecular = vec3(0.0, 0.0, 1.0);

//AMBIENT
vec3 ka = pointAmbient * vec3(texture(mat.diffuse, tex_coord));

//DIFFUSE
vec3 lightDir = normalize(-point.direction);
float diff = max(dot(n, lightDir), 0.0);
vec3 kd = pointDiffuse * diff * vec3(texture(mat.diffuse, tex_coord));

//SPECULAR
vec3 viewDir = normalize(viewPos - fragPos);
vec3 reflectDir = reflect(-lightDir, n);
float spec = pow(max(dot(viewDir, reflectDir), 0.0), mat.shininess);
vec3 ks = pointSpecular * spec * vec3(texture(mat.specular, tex_coord));

//ATTENUATION
float distance = length(point.position - fragPos);
float attenuation = 1.0 / (point.constant + point.linear * distance + point.quadratic * (distance * distance));

//POINT
vec3 pointResult = ka + kd + ks;

fragColor = vec4(pointResult, 1.0);

}




















