#include <metal_stdlib>
using namespace metal;
struct Vert {packed_float3 p,c;};
struct Camera {float4 eye,right,up,forward,sunCenter;};
struct Out {float4 pos [[position]];float3 color,p;};
struct Sky {float4 pos [[position]];float3 ray;};
constant float3 sun=float3(-.52,.38,.76);
float3 sunview(float3 p,constant Camera& cam){
    float3 t=p-cam.sunCenter.xyz;
    float3 x=normalize(cross(sun,float3(0,0,1))), y=normalize(cross(x,sun));
    return float3(dot(t,x)/83,dot(t,y)/83,.5-dot(t,sun)/260);
}
float3 breeze(float3 p,float3 c,float t){
    if(p.z>2.3f && p.z<18.f && c.g>1.13f*c.r && c.g>1.32f*c.b){
        float s=smoothstep(2.3f,10.f,p.z);
        p.xy+=s*float2(.055f*sin(t*1.72f+p.x*.45f)+.018f*sin(t*3.f+p.z*1.7f),.045f*cos(t*1.53f+p.y*.63f));
    }
    return p;
}
vertex float4 shadowVert(uint i [[vertex_id]],device const Vert *v [[buffer(0)]],constant Camera& cam [[buffer(1)]]){
    return float4(sunview(breeze(v[i].p,v[i].c,cam.eye.w),cam),1);
}
vertex Out campusVert(uint i [[vertex_id]],device const Vert* v [[buffer(0)]],constant Camera& cam [[buffer(1)]]){
    float3 p=breeze(v[i].p,v[i].c,cam.eye.w);float3 d=p-cam.eye.xyz;
    float z=dot(d,cam.forward.xyz);
    float4 h=float4(dot(d,cam.right.xyz)*cam.right.w,dot(d,cam.up.xyz)*cam.up.w,.09,z);
    return {h,v[i].c,p};
}
float hash(float2 p){
    float3 q=fract(float3(p.xyx)*float3(.1031,.1030,.0973));
    q+=dot(q,q.yzx+33.33f);
    return fract((q.x+q.y)*q.z);
}
float noise(float2 p){
    float2 i=floor(p),f=fract(p);f=f*f*(3-2*f);
    return mix(mix(hash(i),hash(i+float2(1,0)),f.x),mix(hash(i+float2(0,1)),hash(i+1),f.x),f.y);
}
float tile(float2 uv,float width,float fade){
    uv.x+=.5f*fmod(abs(floor(uv.y)),2.f);
    float2 d=abs(fract(uv)-.5f);
    float seam=smoothstep(.5f-width,.5f,max(d.x,d.y));
    return mix(1.f,.92f+.15f*hash(floor(uv))-.18f*seam,fade);
}
float3 film(float3 c){
    float gray=dot(c,float3(.21,.72,.07));
    c=mix(float3(gray),c,1.27f);
    c=(c-.43f)*1.103f+.431f;
    return saturate(c);
}
fragment half4 campusFrag(Out in [[stage_in]],constant Camera& cam [[buffer(1)]],depth2d<float> depth [[texture(0)]]){
    float3 c=in.color;
    float3 n=abs(normalize(cross(dfdx(in.p),dfdy(in.p))));
    float3 delta=in.p-cam.eye.xyz;
    float len=length(delta);
    float3 q=sunview(in.p,cam);
    float2 uv=q.xy*float2(.5,-.5)+.5;
    constexpr sampler samp(coord::normalized,filter::linear,address::clamp_to_edge,compare_func::less_equal);
    float light=depth.sample_compare(samp,uv,q.z-.0005);
    float mask=1-smoothstep(.86,1.,max(abs(q.x),abs(q.y)));
    float2 p=in.p.xy;
    float2 plane=float2(n.x>n.y?p.y:p.x,in.p.z);
    float t=cam.eye.w;
    float detail=1-smoothstep(18.f,68.f,len);
    float grain=hash(floor((n.z>.96f?p:plane)*24.f))-.5;
    float height=in.p.z;
    if(height<-.51f&&p.y>49.f){
        float wave=noise(p*float2(.45,2.1)+float2(.2*t,.41*t));
        float fine=noise(p*float2(1.7,6.8)+float2(.3*t,-.55*t));
        float ripple=wave*.64+fine*.36;
        float foam=pow(saturate((ripple-.58f)*3.2f),4.f);
        c=mix(float3(.056,.564,.539),float3(.075,.3,.49),smoothstep(52.f,135.f,p.y));
        float glare=pow(saturate(1-abs(delta.z)/len),6.f);
        c=mix(c,float3(.36,.63,.89),glare*.42f);
        c+=float3(.65,.77,.71)*pow(saturate((fine-.665f)*4.7f),8.f)*wave;
        c+=float3(.11,.19,.24)*(ripple-.34)+foam*.64f;
        c+=pow(1-saturate(-delta.z/len),5.f)*float3(.11,.18,.21);
    }else if(n.z>.98f&&height<.1f&&height>=0.f&&c.y>c.x*1.14f){
        float turf=noise(p*.51f)*.1f+noise(p*.108f)*.16f+.84f;
        c*=turf+detail*grain*.33f; c=mix(c,float3(.334,.411,.208),.14f);
        c+=float3(.02,.04,.008)*smoothstep(.41,.9,noise(p*6.f));
    }else if(n.z>.98f&&((height>.02f&&height<.051f&&c.x>.45f)||(height>5.395&&height<5.43))){
        c*=tile(p*float2(2.5,4.7),.085f,detail)+grain*.045f*detail;
    }else if(p.y<26.f&&height>1.55f&&n.z<.09f&&c.x>.5f&&c.x>c.z*1.21f&&c.y>c.z*1.09f){
        float2 scale=height<5.4&&p.x>41.8&&p.x<42.1?float2(1.36,2.45):float2(3.02,6.8);
        c*=tile(plane*scale,.087f,detail)+grain*.036f*detail;
    }else if(n.z<.09f&&c.z>c.x*1.82f&&c.z>.23f){
        float refl=clamp(.19f+.15f*sin(plane.x*.73f)+.033f*height,0.f,.85f);
        c=mix(c,float3(.39,.73,.89),refl);
        c*=.81f+.25f*noise(plane*float2(.23f,.59f));
    }else if(n.z>.45f&&n.z<.95f&&c.x>c.y*1.52f&&height>4.f){
        c*=tile(float2(p.x*3.9f,height*4.6f),.13f,detail);
    }else if(height<.10f&&height>=0.f)c+=grain*.07f*detail;
    else if(c.y>c.x*1.14f&&c.y>c.z*1.4f){
        float leaves=noise(p*3.3f+height)*.35f+noise(p*15.f-height)*.14f;
        float flecks=noise(plane*float2(12,21)+p*6.2f);
        c*=.81f+.38f*flecks+detail*grain*.16f;
        c*=.77f+leaves;
        c+=float3(.025f,.042f,.001f)*smoothstep(.31f,.45f,leaves);
    }
    else c+=grain*.025f*detail;
    c*=mix(float3(.57,.68,.81),float3(1,.995,.98),1-(1-light)*mask);
    c=film(c);
    c=mix(c,float3(.617,.779,.924),1-exp(-max(0.f,len-90)*.00083));
    return half4(half3(c),1);
}
vertex Sky horizon(uint i [[vertex_id]],constant Camera& cam [[buffer(1)]]){
    float2 p=float2(i==1?3:-1,i==2?3:-1);
    float3 ray=cam.forward.xyz+cam.right.xyz*p.x/cam.right.w+cam.up.xyz*p.y/cam.up.w;
    return {float4(p,1,1),ray};
}
fragment half4 skyFrag(Sky sky [[stage_in]],constant Camera& cam [[buffer(1)]]){
    float3 r=normalize(sky.ray);
    float3 c=mix(float3(.83,.945,1.),float3(.018,.36,.91),pow(saturate(r.z*1.4),.48f));
    float2 uv=r.xy/max(.055f,r.z)*2.1f+cam.eye.w*.006;
    float cloud=noise(uv)*.55f+noise(uv*2.36)*.28f+noise(uv*6.3)*.17f;
    c=mix(c,float3(1,.985,.93),smoothstep(.56,.79,cloud)*smoothstep(.04,.21,r.z)*.84);
    c+=pow(saturate(dot(r,normalize(sun))),40.f)*float3(.55,.38,.18);
    return half4(half3(c),1);
}
