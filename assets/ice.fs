#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
out vec4 finalColor;
void main(){
 vec2 p=(fragTexCoord-.5)*vec2(60,28);
 vec2 uv=p/vec2(6,6.8)+.5;
 vec4 badge=texture(texture0,clamp(uv,0.,1.));
 float haze=.5+.5*sin(p.x*1.4+sin(p.y*4.))*cos(p.y+.5*sin(p.x));
 float light=exp(-.13*pow(abs(mod(p.x+6.,12.)-6.),2.))*smoothstep(2.,14.,abs(p.y));
 vec3 c=mix(vec3(.62,.775,.86),vec3(.87,.96,1.),.36+.10*haze+.46*light);
 finalColor=vec4(mix(c,badge.rgb,badge.a*.58),1.);
}
