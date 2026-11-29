#version 400

uniform sampler2D diffuse_tex;
uniform sampler2D blend_tex;
uniform sampler2D noise_tex;

//ADS
vec4 phong;
vec3 diffuse;
vec3 specular;
const vec3 l = vec3(0.0, 1.0, 0.0);

//USER VARS
uniform float time;
uniform float bright;
uniform vec3 viewPos;
uniform int isTex;
uniform float a;
uniform vec3 pointLightPos;
uniform vec3 fragPos;

//INS
//in vec3 fragPos;
in vec3 nw;
in vec2 tex_coord;
in vec3 localPos;

//OUTS
out vec4 fragColor;

//NOISE
const float threshold = 0.5;
const float range = 0.5;

//PASSES
uniform int pass;

vec4 chromatic()
{
   
   vec4 c = vec4(1.0);

   c.r = texture(diffuse_tex, tex_coord + vec2(0.0, 0.0)).r;
   c.g = texture(diffuse_tex, tex_coord + vec2(0.011*fract(time*1000.0 + 1500.0*tex_coord.y), 0.0)).g;
   c.b = texture(diffuse_tex, tex_coord + vec2(-0.001, 0.005)).b;

   return c;

}

vec4 noise()
{

	float a = (time - int(time));
	vec4 diff_color = texture2D(diffuse_tex, tex_coord);
	vec4 blend_color = texture2D(blend_tex, tex_coord);
	float noise_color = texture2D(noise_tex, fract(tex_coord * 2)).r;
	float t = smoothstep(threshold - range, threshold + range, noise_color);
	vec4 n = mix(diff_color, blend_color, t);

	return n;
}

void main(void)
{   
	//DEFAULT
	vec4 tex = texture(diffuse_tex, tex_coord); //read color from texture and assign to outgoing fragment 
	vec3 n = normalize(nw);

//============================================================================================================//

	//SPECULAR
	float specularStrength = 1;
	vec3 lightPos = vec3(1.2f, 1.0f, 2.0f);
	vec3 lw = normalize(lightPos - fragPos);
	vec3 vw = normalize(viewPos - fragPos); //viewDir
	vec3 rw = reflect(-lw, nw); //reflectDir

//============================================================================================================//

	//Attenuation
	float constant = 0.0f; //a
	float linear = 0.0f; //b
	float quadratic = 1.0f; //c

//============================================================================================================//

	//POINT
	float distance = length(pointLightPos - fragPos);
	float attenuation = 1.0 / (constant + linear * distance + quadratic * (distance * distance));

		vec3 diffuse = vec3(max(0.0, dot(n, l)));
		specular = specularStrength * pow(clamp(max(dot(rw, vw), 0.0), 0.5f, 100.0f), a) * vec3(1.0, 1.0, 1.0) * attenuation;
		phong = vec4(diffuse + specular, 1.0);

//============================================================================================================//

	//MOTION BLUR
	//float zOverW = tex2D(diffuse_tex, tex_coord);
	//float H = vec4(texCoord.x * 2 - 1, (1 - tex_coord.y) * 2 - 1, zOverW, 1);
//============================================================================================================//

	//FRAG COLOR
	vec4 tempFragColor = tex;
	//fragColor = tempFragColor;
	//fragColor = noise + phong;

	if(pass == 1)
	{
		fragColor = chromatic();
	}
	if(pass == 4)
	{
		fragColor = noise();
	}
	else
	{
		fragColor = tex + phong;
	}

}

















