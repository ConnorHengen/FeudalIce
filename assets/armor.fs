#version 330
in vec4 pigment;
in vec2 printUV;
in vec3 normal;
in vec3 world;
in vec3 local;
uniform vec3 eye;
uniform sampler2D texture0;
out vec4 finalColor;
void main(){
 vec3 n=normalize(normal);
 vec3 v=normalize(eye-world);
 vec3 l=normalize(vec3(-.35,1.,.46));
 vec3 c=pigment.rgb;
 if(max(abs(printUV.x-.5),abs(printUV.y-.5))<.5 && textureSize(texture0,0).x==256){

   vec2 uv=printUV;
   if(local.z<.075)uv.x=(1.-uv.x)*.5;
   else uv.x=1.-uv.x*.5;
   vec4 number=texture(texture0,uv);
   c=mix(c,number.rgb,number.a);
 }
 float lum=max(0.,dot(n,l));
 float metal=1.-smoothstep(.025,.155,abs(c.r-c.b));
 float rim=pow(1.-clamp(dot(n,v),0.,1.),3.);
 float spec=pow(max(0.,dot(n,normalize(v+l))),24.);
 float grain=fract(sin(dot(floor(local.xy*137.+local.z*16.),vec2(8.21,21.43)))*6531.);
 vec3 cloth=c*(.49+.53*lum+.11*n.y+.055*(grain-.5));
 if(metal>.65 && local.y>1.78)cloth+=vec3(.1,.14,.17)*pow(.5+.5*n.y,5.);
 cloth+=vec3(.27,.39,.59)*rim*.52;
 cloth+=vec3(1.,.88,.65)*spec*(.14+metal*.78);
 cloth+=vec3(.29,.12,.045)*max(0.,dot(n,normalize(vec3(.8,.3,-1.))));
 finalColor=vec4(cloth,1.);
}
