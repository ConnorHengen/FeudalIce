#version 330
in vec3 vertexPosition;
in vec2 vertexTexCoord;
out vec2 printUV;
in vec3 vertexNormal;
in vec4 vertexColor;
uniform mat4 mvp;
uniform mat4 matModel;
out vec3 normal;
out vec4 pigment;
out vec3 local;
out vec3 world;
void main(){
 local=vertexPosition;printUV=vertexTexCoord;
 world=(matModel*vec4(local,1.)).xyz;
 normal=normalize(mat3(matModel)*vertexNormal);
 pigment=vertexColor;
 gl_Position=mvp*vec4(local,1.);
}
