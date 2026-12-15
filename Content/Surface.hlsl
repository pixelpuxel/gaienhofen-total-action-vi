// Inputs are the authored mesh color, absolute position (cm), eye (cm) and seconds.
// All scenery is generated in game coordinates. No external texture files required.
struct LocalDetail
{
    float RandomCell(float2 pos)
    {
        float3 v=frac(pos.xyx*float3(.1031,.1030,.0973));
        v+=dot(v,v.yzx+33.33);
        return frac((v.x+v.y)*v.z);
    }
    float Value(float2 pos)
    {
        float2 i=floor(pos),f=frac(pos);
        f=f*f*(3-2*f);
        return lerp(lerp(RandomCell(i),RandomCell(i+float2(1,0)),f.x),
                    lerp(RandomCell(i+float2(0,1)),RandomCell(i+1),f.x),f.y);
    }
    float Tiles(float2 uv)
    {
        uv.x+=.5*fmod(abs(floor(uv.y)),2.);
        float2 d=abs(frac(uv)-.5);
        return .92+.15*RandomCell(floor(uv))-.18*smoothstep(.415,.5,max(d.x,d.y));
    }
};
LocalDetail tex;
float3 p=Place*.01;
float3 viewDir=p-EyePoint*.01;
float range=max(length(viewDir),.01);
float3 ray=viewDir/range;
float3 n=abs(normalize(cross(ddx(p),ddy(p))));
float2 plane=float2(n.x>n.y?p.y:p.x,p.z);
float2 uv=n.z>.96?p.xy:plane;
float grain=tex.RandomCell(floor(24*uv))-.5;
float falloff=1-smoothstep(18,68,range);
float3 col=sqrt(saturate(Paint.rgb));
float height=p.z;
float t=Seconds;
float3 c=col;
    if(height< -24.f&&EyePoint.z*.01< -20.f){
        float zone=floor(p.x/60.f+.5f);
        float3 local=float3(p.x-zone*60.f,p.y,height+36.f);
        float hall=zone<2.5f||zone>5.5f?1.f:0.f;
        float width=7.45f+1.05f*hall;
        float extent=12.41f+1.99f*hall;
        float border=min(width-abs(p.y),extent-abs(local.x));
        float corner=1-.19f*exp(-2.31f*abs(border))*exp(-1.3f*abs(local.z));
        float distanceFromWindow=width+p.y;
        float sideLight=exp(-.184f*max(0.f,distanceFromWindow));
        float spacing=abs(frac((local.x+extent-2.f)/3.7f+.5f)-.5f)*3.7f;
        float dy=abs(p.y)-width*.51f;
        float pool=exp(-.33f*(spacing*spacing+dy*dy));
        float3 lamp=float3(1,.919f,.755f);
        float3 lightColor=float3(.91,.935,.97)+.237f*sideLight*float3(.87f,.95f,1.f)+.116f*pool*lamp;
        if(zone>5.5f){
            float leftSpot=local.y-4.34f*sin(t*1.3f-.2f*local.z);
            float rightSpot=local.y+4.34f*cos(t*1.156f+.22f*local.z);
            float nearStage=smoothstep(-4.f,10.f,local.x);
            lightColor=float3(.75f,.761f,1.06f)+pool*lamp*.104f;
            lightColor+=nearStage*(float3(.28f,.23f,.405f)+
                float3(.04f,.78f,1.4f)*exp(-leftSpot*leftSpot*.8f)+
                float3(1.31f,.15f,.45f)*exp(-rightSpot*rightSpot*.8f));
            if(local.x>11.57f&&abs(local.y)<4.15f&&local.z>1.31f)lightColor=float3(1.15f,1.13f,1.19f);
            c+=nearStage*.031f*float3(.38f,.48f,1.f);
        }
        if(local.z<.07f&&n.z>.96f){
            float woodgrain=tex.Value(p.xy*float2(2.5f,66.f))-.5f;
            c*=1+woodgrain*.095f+grain*.035f;
            float2 d=p.xy-EyePoint.xy*.01;
            c*=1-.56f*exp(-dot(d,d)*4.3f);
            float stripe=sin(local.x*2.0944f-local.y*.93f);
            if(zone<5.5f)c+=max(0.f,stripe)*sideLight*float3(.12f,.09f,.048f);
        }
        c=saturate(c*lightColor*corner+grain*.014f);
        return c*c;
    }
if(length(p.xy)>1250||p.z>1100){
    col=lerp(float3(.82,.93,1),float3(.02,.35,.92),pow(saturate(ray.z*1.35),.48));
    float2 sky=ray.xy/max(.055,ray.z)*2.1+Seconds*.006;
    float cloud=tex.Value(sky)*.55+tex.Value(sky*2.36)*.28+tex.Value(sky*6.3)*.17;
    col=lerp(col,float3(1,.985,.93),smoothstep(.56,.79,cloud)*smoothstep(.04,.21,ray.z)*.84);
    return col*col;
}
if(p.z<-.51&&p.y>49&&n.z>.97){
    float wave=tex.Value(p.xy*float2(.45,2.1)+float2(.2,.41)*Seconds);
    float fine=tex.Value(p.xy*float2(1.7,6.8)+float2(.3,-.55)*Seconds);
    float ripple=wave*.64+fine*.36;
    col=lerp(float3(.056,.564,.539),float3(.075,.3,.49),smoothstep(52,135,p.y));
    col+=float3(.11,.19,.24)*(ripple-.34)+.65*pow(saturate((ripple-.58)*3.2),4);
    col+=pow(1-saturate(-ray.z),5)*float3(.11,.18,.21);
}else if(n.z>.98&&p.z>=0&&p.z<.1&&col.g>col.r*1.14){
    col*=.81+tex.Value(p.xy*.51)*.1+tex.Value(p.xy*.108)*.16+grain*.25*falloff;
}else if(n.z>.98&&((p.z>.02&&p.z<.051&&col.r>.45)||(p.z>5.395&&p.z<5.43))){
    col*=lerp(1,tex.Tiles(p.xy*float2(2.5,4.7))+grain*.045,falloff);
}else if(p.y<26&&p.z>1.55&&n.z<.09&&col.r>.5&&col.r>col.b*1.21&&col.g>col.b*1.09){
    col*=lerp(1,tex.Tiles(plane*float2(3.02,6.8))+grain*.035,falloff);
}else if(n.z<.09&&col.b>col.r*1.82&&col.b>.23){
    float reflection=clamp(.19+.15*sin(plane.x*.73)+.033*p.z,0,.85);
    col=lerp(col,float3(.39,.73,.89),reflection)*(.81+.25*tex.Value(plane*float2(.23,.59)));
}else if(col.g>col.r*1.14&&col.g>col.b*1.4){
    col*=.72+tex.Value(p.xy*3.3+p.z)*.35+tex.Value(p.xy*15-p.z)*.17;
}else col+=grain*.026*falloff;
col=lerp(col,float3(.617,.779,.924),1-exp(-max(0.,range-90)*.00083));
return saturate(col*col);
