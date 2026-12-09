#version 430            

layout(location = 0) uniform mat4 M;
layout(location = 1) uniform float time;
layout(location = 2) uniform int pass = 0;
layout(location = 5) uniform mat4 PV;

layout(std140, binding = 0) uniform SceneUniforms
{
   vec4 eye_w;
};

in vec3 pos_attrib; //this variable holds the position of mesh vertices
in vec2 tex_coord_attrib;
in vec3 normal_attrib;  

layout(location = 10) in vec4 amd_pos_attrib;

out VertexData
{
	vec2 tex_coord;
	vec3 pw;
	vec3 nw;

} outData;

const vec4 quad[4] = vec4[] (vec4(-1.0, 1.0, 0.0, 1.0), 
							 vec4(-1.0, -1.0, 0.0, 1.0), 
						     vec4( 1.0, 1.0, 0.0, 1.0), 
							 vec4( 1.0, -1.0, 0.0, 1.0) );
void main(void)
{

	if(pass == 0)
	{
		gl_Position = PV*vec4(pos_attrib, 1.0);
		outData.pw = pos_attrib.xyz; //world-space vert
	}
	if(pass == 1)
	{
	   gl_Position = PV * M*vec4(pos_attrib, 1.0); 
	   outData.tex_coord = tex_coord_attrib;           
       outData.pw = vec3(M * vec4(pos_attrib, 1.0));		//world-space vert
	   outData.nw = vec3(M * vec4(normal_attrib, 0.0));	//world-space norm
	}
	if(pass == 2)
	{
		gl_Position = quad[ gl_VertexID ];
		outData.tex_coord = 0.5*(quad[ gl_VertexID ].xy + vec2(1.0)); 
	}

}