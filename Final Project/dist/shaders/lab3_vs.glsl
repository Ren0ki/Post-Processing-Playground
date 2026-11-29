#version 400            
uniform mat4 PVM;
uniform mat4 model;
uniform float time;
uniform float anim;
uniform float clip;

uniform vec4 debug = vec4(0.0);

in vec3 pos_attrib; //this variable holds the position of mesh vertices
in vec2 tex_coord_attrib;
in vec3 normal_attrib;  
in vec3 localPos_attrib;

out vec2 tex_coord;
out vec3 localPos;
out vec3 nw;
out vec3 fragPos;
 
void main(void)
{
	vec3 disp = sin(-3.0 * time + 10.0 * pos_attrib.x) * vec3(0.0, 0.0, anim); 
	gl_Position = PVM*vec4(pos_attrib - disp, 1.0); //clip coordinates transform vertices and send result into pipeline
	fragPos = vec3(model * vec4(pos_attrib, 1.0));
	tex_coord = tex_coord_attrib; //send tex_coord to fragment shader
	fragPos = vec3(vec4(pos_attrib, 1.0));
	localPos = localPos_attrib;
	nw = normal_attrib;
}