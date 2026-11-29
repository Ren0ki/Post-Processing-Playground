#version 400

uniform sampler2D diffuse_tex;

//fragment specific
vec4 phong;
vec3 ambient;
vec3 diffuse;
vec3 specular;
const vec3 l = vec3(0.0, 1.0, 0.0);

//user vars
uniform float time;
uniform float bright;
uniform vec3 viewPos;
uniform int isTex;
uniform float a;
uniform vec3 pointLightPos;
uniform vec3 fragPos;

//phong vars
uniform vec3 ka;
uniform vec3 La;
uniform vec3 kd;
uniform vec3 Ld;
uniform vec3 ks;
uniform vec3 Ls;

//ins
//in vec3 fragPos;
in vec3 nw;
in vec2 tex_coord;
in vec3 localPos;

//outs
out vec4 fragColor;

void main(void)
{   
	//FIH
	vec4 tex = texture(diffuse_tex, tex_coord) * bright; //read color from texture and assign to outgoing fragment 
	vec3 n = normalize(nw);

	//SPECULAR
	float specularStrength = 1;
	vec3 lightPos = vec3(1.2f, 1.0f, 2.0f);
	vec3 lw = normalize(lightPos - fragPos);
	vec3 vw = normalize(viewPos - fragPos); //viewDir
	vec3 rw = reflect(-lw, nw); //reflectDir

	//Attenuation
	float constant = 0.0f; //a
	float linear = 0.0f; //b
	float quadratic = 1.0f; //c

	//POINT
	float distance = length(pointLightPos - fragPos);
	float attenuation = 1.0 / (constant + linear * distance + quadratic * (distance * distance));

	if(isTex == 1)
	{
		ambient = La;
		diffuse = vec3(clamp(max(0.0, dot(n, l)), 0.1f, 1.0f)) * Ld * attenuation;
		specular = specularStrength * pow(clamp(max(dot(rw, vw), 0.0), 0.5f, 100.0f), a) * Ls * attenuation;
		phong = vec4(ambient + diffuse + specular, 1.0);

		fragColor = tex + phong;
	}
	else
	{
		ambient = ka * La;
		diffuse = vec3(clamp(max(0.0, dot(n, l)), 0.1f, 1.0f)) * kd * Ld * attenuation;
		specular = specularStrength * pow(clamp(max(dot(rw, vw), 0.0), 0.5f, 100.0f), a) * ks * Ls * attenuation;
		phong = vec4(ambient + diffuse + specular, 1.0);

		fragColor = phong;
	}

}




















