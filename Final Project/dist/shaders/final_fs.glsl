#version 430

//uniform samplerCube skybox_tex;

uniform float crystal;
uniform float bloomFac;
uniform float rShift;
uniform float gShift;
uniform float bShift;
uniform float motion_intense;

layout(binding = 0) uniform sampler2D null_tex;
layout(binding = 1) uniform sampler2D fbo_tex;
layout(binding = 1) uniform samplerCube skybox_tex;

layout(location = 1) uniform float time;
layout(location = 2) uniform int pass;
layout(location = 3) uniform int mode;
layout(location = 4) uniform int sign;

layout(std140, binding = 0) uniform SceneUniforms
{
   vec4 eye_w;
};

layout(std140, binding = 1) uniform LightUniforms
{
	vec4 La;
	vec4 Ld;
	vec4 Ls;
	vec4 light_w;
};

in VertexData
{
   vec2 tex_coord;
   vec3 pw;      
   vec3 nw;  
} inData;  

//OUTS
out vec4 fragColor;

vec4 chromatic()
{
   
   vec4 c = vec4(1.0);
   c.r = texture(fbo_tex, inData.tex_coord + vec2(rShift*fract(inData.tex_coord.y), 0.0)).r;
   c.g = texture(fbo_tex, inData.tex_coord + vec2(gShift, 0.0)).g;
   c.b = texture(fbo_tex, inData.tex_coord + vec2(bShift, 0.01)).b;

   return c;

}

vec4 noise()
{
   vec4 n = vec4(0.0);
   float randX = 10;
   float randY = 20;
   float x = (randX / 3.142 + 4) * (randY / 5.494 + 4) * ((fract(time) + 1));
   float noise = mod((mod(x, 13) + 1) * (mod(x, 123) + 1), 0.01) - 0.005;
   n = vec4(noise, 0.0, 0.0, 1.0);

   return n;

}

vec4 bloom()
{
	vec4 b = vec4(0.0);
	vec3 blur = vec3(0.0);
	float glowFac = 1.25f;

	float weight[5] = float[] (0.2, 0.2, 0.12, 0.054, 0.016);
	vec2 tex_offset = 1.0 / textureSize(fbo_tex, 0);
	blur = texture(fbo_tex, inData.tex_coord).rgb * weight[0];

	for(int i = 1; i < 5; ++i)
	{
		blur += texture(fbo_tex, inData.tex_coord + vec2(tex_offset.x * i * bloomFac, 0.0)).rgb * weight[i] * glowFac;
		blur += texture(fbo_tex, inData.tex_coord - vec2(tex_offset.x * i * bloomFac, 0.0)).rgb * weight[i];
	}

	b = vec4(blur, 1.0);
	return b;
}

vec4 motion()
{
	vec4 m = vec4(0.0);
	vec3 frames = vec3(0.0);
	vec3 mesh = texture(fbo_tex, inData.tex_coord).rgb;
	int numFrames = 10;

	float weight[10] = float[] (0.2, 0.2, 0.12, 0.054, 0.016, 0.014, 0.01,  0.008, 0.005, 0.002);
	vec2 tex_offset = 1.0 / textureSize(fbo_tex, 0);
	frames = texture(fbo_tex, inData.tex_coord).rgb * weight[0];
	float glowFac = 3.75f;
	int glowDamp = 2;

	int last;

	if(sign == 0)
	{

		for(int i = 1; i < numFrames; ++i)
		{
			frames += texture(fbo_tex, inData.tex_coord - vec2(tex_offset.x * i * motion_intense, 0.0)).rgb * weight[i] * glowFac / glowDamp;
		}

		last = 0;

		float fade = 0.5;
		frames = mix(frames, mesh, fade);

	}

	else if (sign == 1)
	{
		for(int i = 1; i < numFrames; ++i)
		{
			frames += texture(fbo_tex, inData.tex_coord + vec2(tex_offset.x * i * motion_intense, 0.0)).rgb * weight[i] * glowFac / glowDamp;
		}

		last = 1;

				float fade = 0.005;
		frames = mix(frames, mesh, fade);

	}

	else if(sign != 0 && sign != 1)
	{
	
		for(int i = 1; i < numFrames; ++i)
		{
			frames += texture(fbo_tex, inData.tex_coord + vec2(tex_offset.x, 0.0)).rgb * weight[i] * glowFac / 2;
		}
	}

	else
	{
		if(last == 0)
		{
			for(int i = numFrames; i < 0; --i)
			{
				frames -= texture(fbo_tex, inData.tex_coord - vec2(tex_offset.x * i * motion_intense, 0.0)).rgb * weight[i] * glowFac / glowDamp;
				frames += texture(fbo_tex, inData.tex_coord - vec2(tex_offset.x, 0.0)).rgb * weight[i] * glowFac / glowDamp;
			}
		}

		else
		{  	
			for(int i = numFrames; i < 0; --i)
			{
				frames -= texture(fbo_tex, inData.tex_coord + vec2(tex_offset.x * i * motion_intense, 0.0)).rgb * weight[i] * glowFac / glowDamp;
				frames += texture(fbo_tex, inData.tex_coord + vec2(tex_offset.x, 0.0)).rgb * weight[i] * glowFac / glowDamp;
			}
		}


	}

	m = vec4(frames, 1.0);
	return m;
}

void main(void)
{

	if(pass == 0)
	{
		fragColor = texture(skybox_tex, normalize(inData.pw));
	}
	if(pass == 1)
	{
		vec4 ktex = texture(null_tex, inData.tex_coord);

		vec4 amb = ktex * La;

		float dist = distance(light_w.xyz, inData.pw.xyz);
		float atten = 1.0/(dist*dist);

		vec3 nw = normalize(inData.nw);
		vec3 lw = normalize(light_w.xyz - inData.pw.xyz);
		vec4 diff = atten * ktex * Ld * max(0.0, dot(nw, lw));

		vec3 vw = normalize(eye_w.xyz - inData.pw.xyz);
		vec3 rw = reflect(-lw, nw);

		vec4 spec = atten * Ls * pow(max(0.0, dot(rw, vw)), 0.5);

		fragColor = texture(skybox_tex, normalize(inData.pw)) * crystal +  amb + diff + (spec * 0.65);

	}

	if(pass == 2)
	{
			if(mode == 0)
			{
				fragColor = texelFetch(fbo_tex, ivec2(gl_FragCoord), 0);
			}
			if(mode == 1)
			{
				fragColor = chromatic();
			}
			if(mode == 2)
			{
				fragColor = bloom();
			}
			if(mode == 3)
			{
			    fragColor = noise();
			}
			if(mode == 5)
			{
				fragColor = motion(); 
			}
			if(mode ==  6)
			{
				fragColor = texelFetch(fbo_tex, ivec2(gl_FragCoord), 0);
			}
		}
}















