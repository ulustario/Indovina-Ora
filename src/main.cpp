#include "game.hpp"
#include <windows.h>
#include <objidl.h>
#include <propidl.h>
#include <gdiplus.h>
#include <shellapi.h>
#include <algorithm>
#include <memory>
#include <cmath>
#include <cstdlib>

namespace {
using namespace Gdiplus;
constexpr int ID_HOUR=101, ID_MIN=102, ID_CHECK=103, ID_NEXT=104;
constexpr wchar_t class_name[]=L"IndovinaOraWindow";
const Color bg(15,27,42), card(24,43,61), paper(244,248,249), ink(31,49,65),
    pale(229,240,244), muted(157,186,202), orange(226,105,47), teal(0,128,150);
struct App {
    ora::Game game;
    HWND hr{}, mn{}, check{}, next{}, window{};
    HFONT controls{};
    std::wstring feedback=L"Leggi le lancette e scrivi l'ora.";
    Color feedback_color=muted;
    bool smoke;
    explicit App(bool test): game(test ? 42u : std::random_device{}()),smoke(test) {}
    ~App(){ if(controls) DeleteObject(controls); }
};

struct Layout { float sx, sy, cx, cy, r; int y, left; };
Layout layout(HWND h) {
    RECT q{}; GetClientRect(h,&q);
    float w=static_cast<float>(q.right), hh=static_cast<float>(q.bottom);
    const float r=std::max(80.0f,std::min(w*0.25f, (hh-245.0f)*0.43f));
    return {w,hh,w/2.0f,90.0f+r,r,static_cast<int>(hh)-136,static_cast<int>(w/2)-250};
}
void text(Graphics& g,const std::wstring& s, float x,float y,float w,float h,float size,Color c,
          INT weight=FontStyleRegular,StringAlignment align=StringAlignmentCenter) {
    Font f(L"Segoe UI",size,weight,UnitPixel);
    SolidBrush b(c); StringFormat fmt;
    fmt.SetAlignment(align); fmt.SetLineAlignment(StringAlignmentCenter);
    g.DrawString(s.c_str(),-1,&f,RectF(x,y,w,h),&fmt,&b);
}
PointF endpoint(const Layout& l,double angle,float len) {
    const double a=angle*3.14159265358979323846/180.0;
    return {l.cx+static_cast<float>(std::sin(a))*len, l.cy-static_cast<float>(std::cos(a))*len};
}
void draw(App& a,HDC dc) {
    const Layout l=layout(a.window);
    if(l.sx<=0 || l.sy<=0) return;
    Bitmap frame(static_cast<int>(l.sx),static_cast<int>(l.sy),PixelFormat32bppPARGB);
    Graphics g(&frame);
    g.SetSmoothingMode(SmoothingModeAntiAlias);
    g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);
    g.Clear(bg);
    text(g,L"INDOVINA L'ORA",0,10,l.sx,44,28,pale,FontStyleBold);
    text(g,L"Leggi il quadrante  ·  Punteggio: "+std::to_wstring(a.game.correct())+L" / "+std::to_wstring(a.game.total()),0,54,l.sx,28,17,muted);
    SolidBrush shadow(card), face(paper), center(ink);
    g.FillEllipse(&shadow,l.cx-l.r-8,l.cy-l.r-8,2*l.r+16,2*l.r+16);
    g.FillEllipse(&face,l.cx-l.r,l.cy-l.r,2*l.r,2*l.r);
    for(int i=0;i<60;++i) {
        const bool major=i%5==0;
        Pen tick(major?ink:Color(132,155,166),major?2.8f:1.2f);
        g.DrawLine(&tick,endpoint(l,i*6.0,l.r-8),endpoint(l,i*6.0,l.r-(major?24.0f:15.0f)));
    }
    for(int i=1;i<=12;++i) {
        auto p=endpoint(l,i*30.0,l.r-41);
        text(g,std::to_wstring(i),p.X-21,p.Y-17,42,34,std::min(23.0f,l.r/7),ink,FontStyleBold);
    }
    const auto t=a.game.question();
    Pen hour(orange,7.0f), minute(teal,4.0f);
    hour.SetStartCap(LineCapRound); hour.SetEndCap(LineCapRound);
    minute.SetStartCap(LineCapRound); minute.SetEndCap(LineCapRound);
    // Lancetta delle ore avanza di mezzo grado ogni minuto.
    g.DrawLine(&hour,PointF(l.cx,l.cy),endpoint(l,ora::hour_angle(t),l.r*0.50f));
    g.DrawLine(&minute,PointF(l.cx,l.cy),endpoint(l,ora::minute_angle(t),l.r*0.74f));
    g.FillEllipse(&center,l.cx-5.0f,l.cy-5.0f,10.0f,10.0f);
    text(g,L"Corta: ore",l.cx-145,l.cy+l.r+9,145,28,15,orange,FontStyleBold);
    text(g,L"Lunga: minuti",l.cx,l.cy+l.r+9,145,28,15,Color(111,217,221),FontStyleBold);
    text(g,a.feedback,0,static_cast<float>(l.y-52),l.sx,37,18,a.feedback_color,FontStyleBold);
    text(g,L"Ora (1–12)",static_cast<float>(l.left),static_cast<float>(l.y),113,26,15,pale);
    text(g,L"Minuti (0–59)",static_cast<float>(l.left+122),static_cast<float>(l.y),113,26,15,pale);
    text(g,L"Leggi, rispondi e migliora il tuo record!",0,l.sy-34,l.sx,24,14,muted);
    Graphics output(dc);
    output.DrawImage(&frame,0,0);
}
HWND child(HWND parent,const wchar_t* klass,const wchar_t* caption,DWORD style,int id) {
    return CreateWindowExW(klass[0]==L'E'?WS_EX_CLIENTEDGE:0,klass,caption,
        WS_CHILD|WS_VISIBLE|style,0,0,0,0,parent,reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        GetModuleHandleW(nullptr),nullptr);
}
void arrange(App& a) {
    const Layout l=layout(a.window);
    MoveWindow(a.hr,l.left,l.y+28,113,36,TRUE);
    MoveWindow(a.mn,l.left+122,l.y+28,113,36,TRUE);
    MoveWindow(a.check,l.left+250,l.y+28,115,36,TRUE);
    MoveWindow(a.next,l.left+375,l.y+28,125,36,TRUE);
}
std::wstring value(HWND h) {
    wchar_t buf[8]{}; GetWindowTextW(h,buf,8); return buf;
}
void check(App& a) {
    const auto result=a.game.check(value(a.hr),value(a.mn));
    switch(result) {
    case ora::Answer::Invalid:
        a.feedback=L"Usa un'ora da 1 a 12 e minuti da 0 a 59.";
        a.feedback_color=Color(255,176,112); break;
    case ora::Answer::Correct:
        a.feedback=L"Esatto! Sono le "+ora::format(a.game.question())+L".";
        a.feedback_color=Color(116,224,170); break;
    case ora::Answer::Incorrect:
        a.feedback=L"Quasi! Erano le "+ora::format(a.game.question())+L".";
        a.feedback_color=Color(255,176,112); break;
    case ora::Answer::AlreadyAnswered: return;
    }
    if(a.game.answered()) {
        EnableWindow(a.hr,FALSE); EnableWindow(a.mn,FALSE);
        EnableWindow(a.check,FALSE); SetFocus(a.next);
    }
    InvalidateRect(a.window,nullptr,FALSE);
}
void next(App& a) {
    a.game.next(); a.feedback=L"Leggi le lancette e scrivi l'ora."; a.feedback_color=muted;
    SetWindowTextW(a.hr,L""); SetWindowTextW(a.mn,L"");
    EnableWindow(a.hr,TRUE); EnableWindow(a.mn,TRUE); EnableWindow(a.check,TRUE);
    SetFocus(a.hr); InvalidateRect(a.window,nullptr,FALSE);
}
LRESULT CALLBACK WndProc(HWND h,UINT msg,WPARAM wp,LPARAM lp) {
    App* a=reinterpret_cast<App*>(GetWindowLongPtrW(h,GWLP_USERDATA));
    switch(msg) {
    case WM_NCCREATE:
        a=static_cast<App*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        a->window=h; SetWindowLongPtrW(h,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(a)); return TRUE;
    case WM_CREATE:
        a->hr=child(h,L"EDIT",L"",WS_TABSTOP|ES_NUMBER|ES_CENTER,ID_HOUR);
        a->mn=child(h,L"EDIT",L"",WS_TABSTOP|ES_NUMBER|ES_CENTER,ID_MIN);
        a->check=child(h,L"BUTTON",L"Verifica",WS_TABSTOP|BS_DEFPUSHBUTTON,ID_CHECK);
        a->next=child(h,L"BUTTON",L"Nuova domanda",WS_TABSTOP|BS_PUSHBUTTON,ID_NEXT);
        if(!a->hr||!a->mn||!a->check||!a->next) return -1;
        a->controls=CreateFontW(-17,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,CLEARTYPE_QUALITY,DEFAULT_PITCH,L"Segoe UI");
        for(HWND c:{a->hr,a->mn,a->check,a->next})
            SendMessageW(c,WM_SETFONT,reinterpret_cast<WPARAM>(a->controls),TRUE);
        SendMessageW(a->hr,EM_SETLIMITTEXT,2,0); SendMessageW(a->mn,EM_SETLIMITTEXT,2,0);
        arrange(*a); return 0;
    case WM_SIZE: if(a && a->hr) arrange(*a); InvalidateRect(h,nullptr,FALSE); return 0;
    case WM_GETMINMAXINFO: {
        auto m=reinterpret_cast<MINMAXINFO*>(lp);
        m->ptMinTrackSize={570,610}; return 0;
    }
    case WM_COMMAND:
        if(a && HIWORD(wp)==BN_CLICKED) {
            if(LOWORD(wp)==ID_CHECK) { check(*a); return 0; }
            if(LOWORD(wp)==ID_NEXT) { next(*a); return 0; }
        }
        break;
    case WM_ERASEBKGND: return 1;
    case WM_PRINTCLIENT: if(a) draw(*a,reinterpret_cast<HDC>(wp)); return 0;
    case WM_PAINT: {
        PAINTSTRUCT p; HDC dc=BeginPaint(h,&p);
        if(a) draw(*a,dc);
        EndPaint(h,&p); return 0;
    }
    case WM_SETFOCUS: if(a&&a->hr) SetFocus(a->game.answered()?a->next:a->hr); return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    }
    return DefWindowProcW(h,msg,wp,lp);
}
int smoke(App& a) {
    // Avvia la finestra reale e usa gli stessi controlli e gestori del gioco.
    ShowWindow(a.window,SW_SHOW); SetActiveWindow(a.window);
    UpdateWindow(a.window);
    auto click=[](HWND c){ SendMessageW(c,BM_CLICK,0,0); };
    SetWindowTextW(a.hr,L"99"); SetWindowTextW(a.mn,L"00"); click(a.check);
    if(a.game.total()!=0 || a.game.answered() || a.feedback.find(L"Usa")==std::wstring::npos) return 11;
    auto t=a.game.question();
    SetWindowTextW(a.hr,std::to_wstring(t.hour).c_str()); SetWindowTextW(a.mn,std::to_wstring(t.minute).c_str());
    click(a.check);
    if(a.game.total()!=1 || a.game.correct()!=1 || !a.game.answered() || IsWindowEnabled(a.check)) return 12;
    click(a.next);
    if(a.game.answered() || a.game.question()==t || !IsWindowEnabled(a.check) || !value(a.hr).empty()) return 13;
    t=a.game.question();
    SetWindowTextW(a.hr,std::to_wstring(t.hour).c_str()); SetWindowTextW(a.mn,std::to_wstring((t.minute+1)%60).c_str());
    click(a.check);
    if(a.game.total()!=2 || a.game.correct()!=1 || a.feedback.find(L"Erano")==std::wstring::npos) return 14;
    // Richiede anche un'immagine dal vero percorso WM_PRINTCLIENT.
    RECT q{}; GetClientRect(a.window,&q);
    HDC screen=GetDC(a.window), mem=CreateCompatibleDC(screen);
    HBITMAP image=CreateCompatibleBitmap(screen,q.right,q.bottom);
    if(!mem||!image) return 15;
    auto old=SelectObject(mem,image);
    SendMessageW(a.window,WM_PRINTCLIENT,reinterpret_cast<WPARAM>(mem),PRF_CLIENT);
    COLORREF corner=GetPixel(mem,1,1);
    const auto l=layout(a.window);
    const auto hp=endpoint(l,ora::hour_angle(t),l.r*0.33f);
    const auto mp=endpoint(l,ora::minute_angle(t),l.r*0.67f);
    const COLORREF longColor=GetPixel(mem,static_cast<int>(mp.X+0.5f),static_cast<int>(mp.Y+0.5f));
    SelectObject(mem,old); DeleteObject(image); DeleteDC(mem); ReleaseDC(a.window,screen);
    (void)hp; // Le lancette possono sovrapporsi: la punta lunga rimane distinta.
    if(corner!=RGB(15,27,42) || GetGValue(longColor)<80 || GetRValue(longColor)>40) return 16;
    return 0;
}
}
int WINAPI wWinMain(HINSTANCE instance,HINSTANCE,PWSTR,int show) {
    SetProcessDPIAware();
    int argc=0; auto argv=CommandLineToArgvW(GetCommandLineW(),&argc);
    const bool test=argv && argc==2 && std::wstring_view(argv[1])==L"--smoke";
    if(argv) LocalFree(argv);
    GdiplusStartupInput cfg; ULONG_PTR token{};
    if(GdiplusStartup(&token,&cfg,nullptr)!=Ok) return 2;
    WNDCLASSEXW wc{}; wc.cbSize=sizeof(wc); wc.lpfnWndProc=WndProc; wc.hInstance=instance;
    wc.hCursor=LoadCursorW(nullptr,IDC_ARROW); wc.hIcon=LoadIconW(nullptr,IDI_APPLICATION);
    wc.lpszClassName=class_name;
    if(!RegisterClassExW(&wc)) { GdiplusShutdown(token); return 3; }
    int result=0;
    {
        App a(test);
        HWND h=CreateWindowExW(0,class_name,L"Indovina l'ora",WS_OVERLAPPEDWINDOW|WS_CLIPCHILDREN,
           CW_USEDEFAULT,CW_USEDEFAULT,680,720,nullptr,nullptr,instance,&a);
        if(!h) result=4;
        else if(test) { result=smoke(a); DestroyWindow(h); }
        else {
            ShowWindow(h,show); UpdateWindow(h); SetFocus(a.hr);
            MSG m{}; BOOL status;
            while((status=GetMessageW(&m,nullptr,0,0))>0) {
                if(m.message==WM_KEYDOWN && m.wParam==VK_RETURN) {
                    if(GetFocus()==a.next || a.game.answered()) next(a); else check(a);
                    continue;
                }
                if(!IsDialogMessageW(h,&m)){ TranslateMessage(&m); DispatchMessageW(&m); }
            }
            result=status<0?5:static_cast<int>(m.wParam);
        }
    }
    GdiplusShutdown(token);
    return result;
}
