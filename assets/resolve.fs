#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
out vec4 finalColor;
void main(){
 vec2 uv=fragTexCoord;
 vec2 halfPixel=.5/vec2(textureSize(texture0,0));
 vec3 c=texture(texture0,uv).rgb;
 vec3 a=texture(texture0,uv+halfPixel).rgb;
 vec3 b=texture(texture0,uv-halfPixel).rgb;
 vec3 d=texture(texture0,uv+vec2(halfPixel.x,-halfPixel.y)).rgb;
 vec3 e=texture(texture0,uv+vec2(-halfPixel.x,halfPixel.y)).rgb;
 vec3 edge=abs(a-b)+abs(d-e);
 float amount=smoothstep(.15,.65,dot(edge,vec3(.30,.58,.12)));
 finalColor=vec4(mix(c,(a+b+d+e)*.25,amount*.53),1.);
}
