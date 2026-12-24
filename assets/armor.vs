#version 330
in vec3 vertexPosition;
in vec3 vertexNormal;
in vec4 vertexColor;
uniform mat4 mvp;
uniform mat4 matModel;
out vec4 pigment;
void main(){
 vec3 n=normalize(mat3(matModel)*vertexNormal);
 float diffuse=max(dot(n,normalize(vec3(-.6,1.,.45))),0.);
 float gleam=pow(max(dot(n,normalize(vec3(-.3,.85,.7))),0.),14.);
 pigment=vec4(vertexColor.rgb*(.56+.64*diffuse)+vec3(.32,.30,.24)*gleam,1.);
 gl_Position=mvp*vec4(vertexPosition,1.);
}
