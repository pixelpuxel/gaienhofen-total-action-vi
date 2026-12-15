#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define UNICODE
#define _UNICODE
#define SEE_METAL 1
#include "../Source/Seefahrt/SeeHud.h"
#include "../Source/Seefahrt/SeeFlightTest.h"
#include <windows.h>
#include <windowsx.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <d2d1.h>
#include <dwrite.h>
#include <wrl/client.h>
#include <chrono>
#include <fstream>
#include <stdexcept>
#include <map>
#undef near
#undef far
using Microsoft::WRL::ComPtr;
using namespace see;
static void check(HRESULT hr,int line) {
    if(FAILED(hr)){
        char msg[100];
        snprintf(msg,sizeof msg,"DirectX 11: Fehler 0x%08lx (Zeile %d)",(unsigned long)hr,line);
        throw std::runtime_error(msg);
    }
}
#define DX(call) check((call),__LINE__)
static std::wstring wide(const std::string& str){
    int n=MultiByteToWideChar(CP_UTF8,0,str.data(),(int)str.size(),nullptr,0);
    std::wstring out(n,0);
    MultiByteToWideChar(CP_UTF8,0,str.data(),(int)str.size(),out.data(),n);
    return out;
}
struct Display: Overlay {
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGISwapChain> swap;
    ComPtr<ID3D11Texture2D> back,aa;
    ComPtr<ID3D11RenderTargetView> target;
    ComPtr<ID3D11DepthStencilView> depth,shadow;
    ComPtr<ID3D11ShaderResourceView> shadows;
    ComPtr<ID3D11SamplerState> sample;
    ComPtr<ID3D11Buffer> map,actors,camera;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11RasterizerState> raster;
    ComPtr<ID3D11DepthStencilState> reverse;
    ComPtr<ID3D11VertexShader> vs,skyVS,sunVS;
    ComPtr<ID3D11PixelShader> ps,skyPS;
    ComPtr<ID2D1Factory> factory;
    ComPtr<IDWriteFactory> write;
    ComPtr<ID2D1RenderTarget> canvas;
    ComPtr<ID2D1SolidColorBrush> brush;
    std::map<int,ComPtr<IDWriteTextFormat>> fonts;
    UINT width=0,height=0,samples=1,capacity=0,shadowSize=3072;
    static constexpr DXGI_FORMAT fmt=DXGI_FORMAT_B8G8R8A8_UNORM;
    ID2D1Brush* color(Color c,float alpha=1){
        brush->SetColor(D2D1::ColorF(c,alpha));
        return brush.Get();
    }
    void rect(float x,float y,float w,float h,Color c,float a) override {
        canvas->FillRectangle(D2D1::RectF(x,y,x+w,y+h),color(c,a));
    }
    void line(float x,float y,float a,float b,float w,Color c) override {
        auto paint=color(c);
        canvas->DrawLine({x,y},{a,b},paint,w);
        canvas->FillEllipse(D2D1::Ellipse({x,y},w*.5f,w*.5f),paint);
        canvas->FillEllipse(D2D1::Ellipse({a,b},w*.5f,w*.5f),paint);
    }
    void label(float x,float y,float size,Color c,const std::string& txt) override {
        auto& f=fonts[int(size)];
        if(!f)DX(write->CreateTextFormat(L"Segoe UI",nullptr,size>20?DWRITE_FONT_WEIGHT_BLACK:DWRITE_FONT_WEIGHT_SEMI_BOLD,
            DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,size,L"de-DE",&f));
        auto t=wide(txt);
        canvas->DrawText(t.data(),(UINT)t.size(),f.Get(),D2D1::RectF(x,y,x+2200,y+100),color(c));
    }
    void resize(UINT w,UINT h){
        if(!w||!h||(width==w&&height==h))return;
        width=w;height=h;
        ctx->OMSetRenderTargets(0,nullptr,nullptr);
        brush.Reset();canvas.Reset();back.Reset();aa.Reset();target.Reset();depth.Reset();
        DX(swap->ResizeBuffers(0,w,h,fmt,0));
        DX(swap->GetBuffer(0,IID_PPV_ARGS(&back)));
        D3D11_TEXTURE2D_DESC d={};
        d.Width=w;d.Height=h;d.MipLevels=d.ArraySize=1;d.Format=fmt;
        d.SampleDesc.Count=samples;d.BindFlags=D3D11_BIND_RENDER_TARGET;
        if(samples>1)DX(dev->CreateTexture2D(&d,nullptr,&aa));
        DX(dev->CreateRenderTargetView(aa?aa.Get():back.Get(),nullptr,&target));
        d.Format=DXGI_FORMAT_D32_FLOAT;d.BindFlags=D3D11_BIND_DEPTH_STENCIL;
        ComPtr<ID3D11Texture2D> z;
        DX(dev->CreateTexture2D(&d,nullptr,&z));
        DX(dev->CreateDepthStencilView(z.Get(),nullptr,&depth));
        ComPtr<IDXGISurface> surface;
        DX(back.As(&surface));
        auto props=D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_DEFAULT,D2D1::PixelFormat(fmt,D2D1_ALPHA_MODE_IGNORE),96,96);
        DX(factory->CreateDxgiSurfaceRenderTarget(surface.Get(),&props,&canvas));
        DX(canvas->CreateSolidColorBrush(D2D1::ColorF(0u),&brush));
    }
    void init(HWND wnd,const Scene& g,bool test){
        DXGI_SWAP_CHAIN_DESC sc={};
        sc.BufferDesc.Format=fmt;sc.SampleDesc.Count=1;sc.BufferUsage=DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sc.BufferCount=2;sc.Windowed=TRUE;sc.OutputWindow=wnd;sc.SwapEffect=DXGI_SWAP_EFFECT_FLIP_DISCARD;
        auto create=[&](D3D_DRIVER_TYPE type){
            D3D_FEATURE_LEVEL level=D3D_FEATURE_LEVEL_11_0;
            return D3D11CreateDeviceAndSwapChain(nullptr,type,nullptr,D3D11_CREATE_DEVICE_BGRA_SUPPORT,
                &level,1,D3D11_SDK_VERSION,&sc,&swap,&dev,nullptr,&ctx);
        };
        if(test||FAILED(create(D3D_DRIVER_TYPE_HARDWARE))){
            shadowSize=1536;DX(create(D3D_DRIVER_TYPE_WARP));
        }else{
            UINT a=0,b=0;
            dev->CheckMultisampleQualityLevels(fmt,4,&a);
            dev->CheckMultisampleQualityLevels(DXGI_FORMAT_D32_FLOAT,4,&b);
            if(a&&b)samples=4;
        }
        DX(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,factory.GetAddressOf()));
        DX(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory),(IUnknown**)write.GetAddressOf()));
        auto res=FindResourceW(nullptr,MAKEINTRESOURCE(1),RT_RCDATA);
        auto data=LockResource(LoadResource(nullptr,res));
        auto compile=[&](const char* entry,const char* profile){
            ComPtr<ID3DBlob> code,errors;
            HRESULT hr=D3DCompile(data,SizeofResource(nullptr,res),"See.hlsl",nullptr,nullptr,entry,profile,
                D3DCOMPILE_OPTIMIZATION_LEVEL3,0,&code,&errors);
            if(FAILED(hr)&&errors)throw std::runtime_error((char*)errors->GetBufferPointer());
            DX(hr);return code;
        };
        auto vertex=[&](const char* name,ID3D11VertexShader** out){
            auto code=compile(name,"vs_5_0");
            DX(dev->CreateVertexShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,out));return code;
        };
        auto pixel=[&](const char* name,ID3D11PixelShader** out){
            auto code=compile(name,"ps_5_0");
            DX(dev->CreatePixelShader(code->GetBufferPointer(),code->GetBufferSize(),nullptr,out));
        };
        auto code=vertex("campusVert",&vs);
        vertex("shadowVert",&sunVS);vertex("horizon",&skyVS);
        pixel("campusFrag",&ps);pixel("skyFrag",&skyPS);
        D3D11_INPUT_ELEMENT_DESC attributes[]={
            {"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"COLOR",0,DXGI_FORMAT_R32G32B32_FLOAT,0,12,D3D11_INPUT_PER_VERTEX_DATA,0}};
        DX(dev->CreateInputLayout(attributes,2,code->GetBufferPointer(),code->GetBufferSize(),&layout));
        D3D11_BUFFER_DESC b={};b.ByteWidth=80;b.BindFlags=D3D11_BIND_CONSTANT_BUFFER;
        DX(dev->CreateBuffer(&b,nullptr,&camera));
        b.ByteWidth=(UINT)(g.map.v.size()*sizeof(Vertex));b.BindFlags=D3D11_BIND_VERTEX_BUFFER;b.Usage=D3D11_USAGE_IMMUTABLE;
        D3D11_SUBRESOURCE_DATA initMap={g.map.v.data(),0,0};
        DX(dev->CreateBuffer(&b,&initMap,&map));
        D3D11_RASTERIZER_DESC rs={};rs.FillMode=D3D11_FILL_SOLID;rs.CullMode=D3D11_CULL_NONE;
        rs.DepthClipEnable=TRUE;rs.MultisampleEnable=TRUE;DX(dev->CreateRasterizerState(&rs,&raster));
        D3D11_DEPTH_STENCIL_DESC ds={};ds.DepthEnable=TRUE;ds.DepthFunc=D3D11_COMPARISON_GREATER_EQUAL;ds.DepthWriteMask=D3D11_DEPTH_WRITE_MASK_ALL;
        DX(dev->CreateDepthStencilState(&ds,&reverse));
        D3D11_TEXTURE2D_DESC d={};d.Width=d.Height=shadowSize;d.MipLevels=d.ArraySize=d.SampleDesc.Count=1;
        d.Format=DXGI_FORMAT_R32_TYPELESS;d.BindFlags=D3D11_BIND_DEPTH_STENCIL|D3D11_BIND_SHADER_RESOURCE;
        ComPtr<ID3D11Texture2D> light;
        DX(dev->CreateTexture2D(&d,nullptr,&light));
        D3D11_DEPTH_STENCIL_VIEW_DESC z={};z.Format=DXGI_FORMAT_D32_FLOAT;z.ViewDimension=D3D11_DSV_DIMENSION_TEXTURE2D;
        DX(dev->CreateDepthStencilView(light.Get(),&z,&shadow));
        D3D11_SHADER_RESOURCE_VIEW_DESC v={};v.Format=DXGI_FORMAT_R32_FLOAT;v.ViewDimension=D3D11_SRV_DIMENSION_TEXTURE2D;v.Texture2D.MipLevels=1;
        DX(dev->CreateShaderResourceView(light.Get(),&v,&shadows));
        D3D11_SAMPLER_DESC samp={};samp.AddressU=samp.AddressV=samp.AddressW=D3D11_TEXTURE_ADDRESS_CLAMP;
        samp.Filter=D3D11_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT;samp.ComparisonFunc=D3D11_COMPARISON_LESS_EQUAL;
        DX(dev->CreateSamplerState(&samp,&sample));
    }
    void render(const Scene& g,bool paused){
        const V front=(g.aim-g.eye).unit(),side=up.cross(front).unit(),vertical=front.cross(side);
        struct Vec4{V v;float w;};
        Vec4 view[]={{g.eye,g.time},{side,1.19f},{vertical,1.19f*width/height},{front,0},{g.pos(),0}};
        ctx->UpdateSubresource(camera.Get(),0,nullptr,view,0,0);
        const UINT bytes=UINT(g.actors.v.size()*sizeof(Vertex));
        if(bytes>capacity){
            D3D11_BUFFER_DESC b={};b.ByteWidth=capacity=bytes+512*1024;
            b.BindFlags=D3D11_BIND_VERTEX_BUFFER;b.Usage=D3D11_USAGE_DYNAMIC;b.CPUAccessFlags=D3D11_CPU_ACCESS_WRITE;
            DX(dev->CreateBuffer(&b,nullptr,actors.ReleaseAndGetAddressOf()));
        }
        D3D11_MAPPED_SUBRESOURCE ptr;DX(ctx->Map(actors.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&ptr));
        memcpy(ptr.pData,g.actors.v.data(),bytes);ctx->Unmap(actors.Get(),0);
        ctx->RSSetState(raster.Get());ctx->VSSetConstantBuffers(0,1,camera.GetAddressOf());
        ctx->PSSetConstantBuffers(0,1,camera.GetAddressOf());ctx->PSSetSamplers(0,1,sample.GetAddressOf());
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        auto viewport=[&](UINT w,UINT h){D3D11_VIEWPORT v={0,0,float(w),float(h),0,1};ctx->RSSetViewports(1,&v);};
        auto draw=[&](){
            UINT stride=sizeof(Vertex),zero=0;
            ctx->IASetInputLayout(layout.Get());
            ctx->IASetVertexBuffers(0,1,map.GetAddressOf(),&stride,&zero);ctx->Draw(UINT(g.map.v.size()),0);
            ctx->IASetVertexBuffers(0,1,actors.GetAddressOf(),&stride,&zero);ctx->Draw(UINT(g.actors.v.size()),0);
        };
        viewport(shadowSize,shadowSize);
        ID3D11ShaderResourceView* empty=nullptr;ctx->PSSetShaderResources(0,1,&empty);
        ctx->OMSetRenderTargets(0,nullptr,shadow.Get());ctx->OMSetDepthStencilState(nullptr,0);
        ctx->ClearDepthStencilView(shadow.Get(),D3D11_CLEAR_DEPTH,1,0);
        ctx->VSSetShader(sunVS.Get(),nullptr,0);ctx->PSSetShader(nullptr,nullptr,0);draw();
        viewport(width,height);
        ctx->OMSetRenderTargets(1,target.GetAddressOf(),depth.Get());ctx->OMSetDepthStencilState(reverse.Get(),0);
        ctx->ClearDepthStencilView(depth.Get(),D3D11_CLEAR_DEPTH,0,0);
        ctx->IASetInputLayout(nullptr);ctx->VSSetShader(skyVS.Get(),nullptr,0);ctx->PSSetShader(skyPS.Get(),nullptr,0);ctx->Draw(3,0);
        ctx->PSSetShaderResources(0,1,shadows.GetAddressOf());
        ctx->VSSetShader(vs.Get(),nullptr,0);ctx->PSSetShader(ps.Get(),nullptr,0);draw();
        ctx->OMSetRenderTargets(0,nullptr,nullptr);
        if(aa)ctx->ResolveSubresource(back.Get(),0,aa.Get(),0,fmt);
        canvas->BeginDraw();float scale=std::min(width/1280.f,height/720.f);
        canvas->SetTransform(D2D1::Matrix3x2F::Scale(scale,scale));
        hud(g,width/scale,height/scale,paused);DX(canvas->EndDraw());
    }
    void snapshot(const char* name){
        D3D11_TEXTURE2D_DESC d;back->GetDesc(&d);d.Usage=D3D11_USAGE_STAGING;d.BindFlags=d.MiscFlags=0;d.CPUAccessFlags=D3D11_CPU_ACCESS_READ;
        ComPtr<ID3D11Texture2D> image;DX(dev->CreateTexture2D(&d,nullptr,&image));ctx->CopyResource(image.Get(),back.Get());
        D3D11_MAPPED_SUBRESOURCE raw;DX(ctx->Map(image.Get(),0,D3D11_MAP_READ,0,&raw));
        BITMAPINFOHEADER h={};h.biSize=sizeof h;h.biWidth=width;h.biHeight=-LONG(height);h.biPlanes=1;h.biBitCount=32;
        BITMAPFILEHEADER f={};f.bfType=0x4d42;f.bfOffBits=sizeof f+sizeof h;f.bfSize=f.bfOffBits+width*height*4;
        std::ofstream out(name,std::ios::binary);out.write((char*)&f,sizeof f);out.write((char*)&h,sizeof h);
        for(UINT y=0;y<height;y++)out.write((char*)raw.pData+y*raw.RowPitch,width*4);
        ctx->Unmap(image.Get(),0);if(!out)throw std::runtime_error("Screenshot fehlgeschlagen");
    }
};
static bool down[256]={},paused=false,full=false;
static POINT mouse{};
static float dx=0,dy=0;
static Keys press;
static LRESULT CALLBACK events(HWND wnd,UINT msg,WPARAM key,LPARAM value){
    static WINDOWPLACEMENT saved={sizeof(WINDOWPLACEMENT)};
    switch(msg){
    case WM_DESTROY: PostQuitMessage(0);return 0;
    case WM_KILLFOCUS: memset(down,0,sizeof down);press={};paused=true;dx=dy=0;return 0;
    case WM_LBUTTONDOWN: mouse={GET_X_LPARAM(value),GET_Y_LPARAM(value)};SetCapture(wnd);return 0;
    case WM_LBUTTONUP:ReleaseCapture();return 0;
    case WM_MOUSEMOVE:{
        POINT p={GET_X_LPARAM(value),GET_Y_LPARAM(value)};
        if(GetCapture()==wnd){dx+=p.x-mouse.x;dy+=p.y-mouse.y;}mouse=p;return 0;
    }
    case WM_KEYUP:down[key&255]=false;return 0;
    case WM_KEYDOWN:
        if(down[key&255])return 0;
        down[key&255]=true;
        switch(key){
        case VK_ESCAPE: DestroyWindow(wnd);return 0;
        case VK_F11:{
            if(!full){
                MONITORINFO mi={sizeof mi};GetMonitorInfoW(MonitorFromWindow(wnd,MONITOR_DEFAULTTONEAREST),&mi);
                auto r=mi.rcMonitor;GetWindowPlacement(wnd,&saved);
                SetWindowLongPtrW(wnd,GWL_STYLE,WS_VISIBLE|WS_POPUP);
                SetWindowPos(wnd,HWND_TOP,r.left,r.top,r.right-r.left,r.bottom-r.top,SWP_FRAMECHANGED);
            }else{
                SetWindowLongPtrW(wnd,GWL_STYLE,WS_VISIBLE|WS_OVERLAPPEDWINDOW);SetWindowPlacement(wnd,&saved);
                SetWindowPos(wnd,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_FRAMECHANGED);
            }
            full=!full;break;
        }
        case 'P':paused=!paused;break;
        case 'H':press.help=true;break;
        case 'L':press.plan=true;break;
        case 'F':press.photo=true;break;
        case 'M':press.mapView=true;break;
        case 'E':press.use=true;break;
        case 'C':press.view=true;break;
        case 'I':press.intro=true;break;
        case 'N':press.restart=true;break;
        case 'R':press.reset=true;break;
        }
        return 0;
    }
    return DefWindowProcW(wnd,msg,key,value);
}
static void profile(Scene& game,bool save){
    const wchar_t* path=L"Software\\Gaienhofen Total Action VI";
    struct Stats{float best;int coins;} stats={game.best,game.stamps};
    DWORD size=sizeof stats;
    if(save)RegSetKeyValueW(HKEY_CURRENT_USER,path,L"LichtAn7",REG_BINARY,&stats,size);
    else if(RegGetValueW(HKEY_CURRENT_USER,path,L"LichtAn7",RRF_RT_REG_BINARY,nullptr,&stats,&size)==ERROR_SUCCESS&&size==sizeof stats){
        game.best=stats.best>=0&&stats.best<86400?stats.best:0;game.stamps=stats.coins&255;
    }
}
static void testRun(Scene& game,Display& view){
    std::ofstream log("game.log");
    view.resize(1280,720);
    auto shot=[&](const char* name){
        game.camera();game.draw();view.render(game,false);view.snapshot(name);
        DX(view.swap->Present(0,0));log<<name<<" "<<game.stage<<" "<<game.clock<<std::endl;
    };
    game.introTime=4;shot("Titel.bmp");game.tick(.016f,{.space=true});shot("Start.bmp");
    TestRoute route;
    for(int i=0;i<29000&&game.stage<Scene::total;i++){
        int stage=game.stage;game.tick(1.f/60,route.next(game));
        if(stage!=game.stage){
            if(game.stage==4)shot("Turnhalle.bmp");
            if(game.stage==10)shot("Forum.bmp");
            if(game.stage==12)shot("Atelier.bmp");
            if(game.stage==20)shot("Schloss.bmp");
            if(game.stage==29)shot("Hof.bmp");
            if(game.stage==38){game.flash=0;shot("Turm.bmp");}
            if(game.stage==45)shot("Staffel.bmp");
            if(game.stage==54)shot("Jolle.bmp");
            if(game.stage==61)shot("Saal.bmp");
        }
    }
    if(game.stage!=Scene::total||game.best<=0)throw std::runtime_error("Ziel verfehlt");
    game.showTime=6.17f;shot("Ziel.bmp");log<<"PASS "<<game.best<<std::endl;
}
int WINAPI WinMain(HINSTANCE instance,HINSTANCE,LPSTR cmd,int){
    bool test=strstr(cmd,"--test")!=nullptr;
    try{
        SetProcessDPIAware();
        WNDCLASSW cls={};cls.lpfnWndProc=events;cls.hInstance=instance;
        cls.lpszClassName=L"GaienhofenVI";cls.hCursor=LoadCursorW(nullptr,IDC_ARROW);
        cls.hIcon=LoadIconW(instance,MAKEINTRESOURCE(1));RegisterClassW(&cls);
        RECT r={0,0,std::min(1280,GetSystemMetrics(SM_CXSCREEN)-80),std::min(720,GetSystemMetrics(SM_CYSCREEN)-100)};
        AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
        auto wnd=CreateWindowW(cls.lpszClassName,L"Gaienhofen Total Action VI",WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,nullptr,nullptr,instance,nullptr);
        if(!wnd)throw std::runtime_error("Fenster konnte nicht erstellt werden.");
        Scene game;game.init();game.startIntro();Display view;view.init(wnd,game,test);
        if(test){testRun(game,view);return 0;}
        profile(game,false);ShowWindow(wnd,SW_SHOW);
        using Clock=std::chrono::steady_clock;
        auto then=Clock::now();
        for(;;){
            MSG msg;
            while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){
                if(msg.message==WM_QUIT)return 0;
                TranslateMessage(&msg);DispatchMessageW(&msg);
            }
            RECT box;GetClientRect(wnd,&box);
            if(!box.right||!box.bottom||IsIconic(wnd)){WaitMessage();then=Clock::now();continue;}
            view.resize(box.right,box.bottom);
            auto now=Clock::now();float dt=std::min(.06f,std::chrono::duration<float>(now-then).count());then=now;
            Keys k=press;press={};k.w=down['W'];k.a=down['A'];k.s=down['S'];k.d=down['D'];
            k.space=down[VK_SPACE];k.shift=down[VK_SHIFT];
            k.look=dx*.007f+(down[VK_RIGHT]-down[VK_LEFT])*dt*2.15f;
            k.tilt=dy*.007f+(down[VK_DOWN]-down[VK_UP])*dt;dx=dy=0;
            int chime=game.chime;
            if(!paused)game.tick(dt,k);
            if(game.chime!=chime)profile(game,true);
            game.draw();view.render(game,paused);
            DX(view.swap->Present(1,0));if(paused)Sleep(35);
        }
    }catch(const std::exception& e){
        if(test)std::ofstream("game.log",std::ios::app)<<"ERROR "<<e.what()<<std::endl;
        else MessageBoxW(nullptr,wide(e.what()).c_str(),L"Gaienhofen Total Action VI",MB_ICONERROR);
        return 1;
    }
}
