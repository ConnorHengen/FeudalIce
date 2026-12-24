#version 330
in vec2 fragTexCoord;
uniform sampler2D texture0;
uniform vec3 eye;
out vec4 finalColor;
float hash(vec2 a){return fract(sin(dot(a,vec2(53.13,87.61)))*7521.68);}
float scoring(vec2 p,float a){
 p=mat2(cos(a),sin(a),-sin(a),cos(a))*p;
 p*=vec2(.22,4.);
 vec2 f=fract(p);float h=hash(floor(p));
 float d=abs(f.y-h+.12*(f.x-.5)*(f.x-.5));
 return (1.-smoothstep(0.,.042,d))*sin(f.x*3.14159)*step(.28,h);
}
void main(){
 vec2 p=(fragTexCoord-.5)*vec2(60,28);
 vec2 uv=p/vec2(6,6.8)+.5;
 vec4 badge=texture(texture0,clamp(uv,0.,1.));
 float cuts=scoring(p,.31)+scoring(p,-1.)+scoring(p,2.3)+scoring(p,.05);
 float grain=hash(floor(p*86.));
 float veins=sin(p.y*1.77+sin(p.x*3.))*cos(p.x*2.2+.5*sin(p.y*2.));
 vec3 N=normalize(vec3(.024*veins,1.,.035*(grain-.5)+.011*cuts));
 vec3 ray=reflect(normalize(vec3(p.x,0.,p.y)-eye),N);
 vec2 ceiling=p+ray.xz*12./max(ray.y,.1);
 vec2 lamp=mod(ceiling+vec2(6,5),vec2(12,10))-vec2(6,5);
 float d=dot(lamp,lamp);
 float rim=smoothstep(10.,14.,abs(p.y))+smoothstep(25.,30.,abs(p.x));
 vec3 c=vec3(.72,.805,.94)+.022*veins+.052*(grain-.5)+.093*cuts;
 c+=vec3(.25,.22,.17)*exp(-d*.13)+.29*exp(-d*1.3);
 c+=rim*(vec3(.3,.16,.035)*pow(abs(sin(p.x+p.y*.72)),8.)-.095);
 finalColor=vec4(mix(c,badge.rgb,badge.a*.53),.78);
}
