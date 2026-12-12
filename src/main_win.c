/* GUTTER HELL - Win32 platform layer.
   Libraries: Win32 USER/GDI (Windows 1.0, 1985) for the window and blits, MMSYSTEM waveOut for audio.
   The X11 misc-fixed fonts from the Linux build are embedded in fontdata.h. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include "core.h"
#include "gfx.c"
#include "audio.c"
#include "defs.c"
#include "level.c"
#include "sprites.c"
#include "fx.c"
#include "game.c"
#include "play.c"
#include "ui.c"
#include "fontdata.h"

static HWND hwnd; static int winw=SW*3, winh=SH*3, scale=3, offx=0, offy=0;
static u32 *fb=NULL; static int fbw=0, fbh=0; static int fullscreen=0; static WINDOWPLACEMENT prevpl={sizeof(WINDOWPLACEMENT)};
static int clear_borders=1;

static void fonts_init(void){
  fsm.w=fsm_w; fsm.h=fsm_h; fmd.w=fmd_w; fmd.h=fmd_h; fbg.w=fbg_w; fbg.h=fbg_h; fsm.ok=fmd.ok=fbg.ok=1;
  for(int c=0;c<95;c++){
    for(int y=0;y<fsm_h;y++) for(int x=0;x<fsm_w;x++) fsm.bm[c][y][x]=(fsm_rows[c][y]>>x)&1;
    for(int y=0;y<fmd_h;y++) for(int x=0;x<fmd_w;x++) fmd.bm[c][y][x]=(fmd_rows[c][y]>>x)&1;
    for(int y=0;y<fbg_h;y++) for(int x=0;x<fbg_w;x++) fbg.bm[c][y][x]=(fbg_rows[c][y]>>x)&1; }
}
static void resize_fb(int w,int h){
  if(w<1) w=1; if(h<1) h=1; winw=w; winh=h;
  free(fb); fb=calloc((size_t)w*h,4); fbw=w; fbh=h;
  scale=w/SW<h/SH?w/SW:h/SH; if(scale<1) scale=1; offx=(w-SW*scale)/2; offy=(h-SH*scale)/2; if(offx<0) offx=0; if(offy<0) offy=0;
  clear_borders=1;
}
static void present(HDC dc){
  int scan=g.crt && scale>=3;
  for(int y=0;y<SH;y++){ u32*src=&scr_px[y*SW];
    for(int sy=0;sy<scale;sy++){ int Y=offy+y*scale+sy; if(Y>=fbh) break; u32*row=&fb[Y*fbw+offx]; int dark=scan&&sy==scale-1;
      for(int x=0;x<SW;x++){ u32 c=dark?((src[x]>>1)&0x7F7F7F):src[x]; for(int sx=0;sx<scale;sx++) *row++=c; } } }
  BITMAPINFO bi; memset(&bi,0,sizeof bi); bi.bmiHeader.biSize=sizeof(BITMAPINFOHEADER); bi.bmiHeader.biWidth=fbw; bi.bmiHeader.biHeight=-fbh; bi.bmiHeader.biPlanes=1; bi.bmiHeader.biBitCount=32; bi.bmiHeader.biCompression=BI_RGB;
  SetDIBitsToDevice(dc,0,0,fbw,fbh,0,0,0,fbh,fb,&bi,DIB_RGB_COLORS); clear_borders=0;
}
static int map_vk(WPARAM k){
  switch(k){ case 'W': return K_W; case 'A': return K_A; case 'S': return K_S; case 'D': return K_D;
    case VK_UP: return K_UP; case VK_DOWN: return K_DOWN; case VK_LEFT: return K_LEFT; case VK_RIGHT: return K_RIGHT;
    case VK_SPACE: return K_SPACE; case VK_SHIFT: return K_SHIFT; case VK_ESCAPE: return K_ESC; case VK_RETURN: return K_ENTER;
    case 'R': return K_R; case 'Q': return K_Q; case 'E': return K_E; case 'F': return K_F; case 'G': return K_G; case VK_TAB: return K_TAB;
    case 'P': return K_P; case 'M': return K_M; case VK_F2: return K_F2; case VK_F11: return K_F11; case VK_OEM_4: case 'Z': return K_LBR; case VK_OEM_6: case 'X': return K_RBR; case 'V': return K_V; case 'C': return K_C;
    case '1': return K_1; case '2': return K_2; case '3': return K_3; case '4': return K_4; case '5': return K_5; case '6': return K_6; case '7': return K_7; case '8': return K_8; case '9': return K_9; case '0': return K_0; }
  return -1;
}
static void toggle_fullscreen(void){
  DWORD st=GetWindowLong(hwnd,GWL_STYLE);
  if(!fullscreen){ MONITORINFO mi={sizeof mi};
    if(GetWindowPlacement(hwnd,&prevpl) && GetMonitorInfo(MonitorFromWindow(hwnd,MONITOR_DEFAULTTOPRIMARY),&mi)){
      SetWindowLong(hwnd,GWL_STYLE,st&~WS_OVERLAPPEDWINDOW);
      SetWindowPos(hwnd,HWND_TOP,mi.rcMonitor.left,mi.rcMonitor.top,mi.rcMonitor.right-mi.rcMonitor.left,mi.rcMonitor.bottom-mi.rcMonitor.top,SWP_NOOWNERZORDER|SWP_FRAMECHANGED); fullscreen=1; } }
  else { SetWindowLong(hwnd,GWL_STYLE,st|WS_OVERLAPPEDWINDOW); SetWindowPlacement(hwnd,&prevpl);
    SetWindowPos(hwnd,NULL,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOOWNERZORDER|SWP_FRAMECHANGED); fullscreen=0; }
}
static LRESULT CALLBACK wndproc(HWND h,UINT m,WPARAM w,LPARAM l){
  switch(m){
    case WM_CLOSE: in.quit=1; return 0;
    case WM_DESTROY: PostQuitMessage(0); return 0;
    case WM_SIZE: if(LOWORD(l)>0&&HIWORD(l)>0) resize_fb(LOWORD(l),HIWORD(l)); return 0;
    case WM_SETCURSOR: if(LOWORD(l)==HTCLIENT){ SetCursor(NULL); return TRUE; } break;
    case WM_KEYDOWN: case WM_SYSKEYDOWN: { int k=map_vk(w); { int sc=(l>>16)&0xFF; if(sc==0x1A) k=K_LBR; if(sc==0x1B) k=K_RBR; } if(k>=0){ if(!(l&(1<<30))){ in.pressed[k]=1; if(k==K_F11) toggle_fullscreen(); } in.down[k]=1; } if(w==VK_F10) return 0; break; }
    case WM_KEYUP: case WM_SYSKEYUP: { int k=map_vk(w); { int sc=(l>>16)&0xFF; if(sc==0x1A) k=K_LBR; if(sc==0x1B) k=K_RBR; } if(k>=0) in.down[k]=0; break; }
    case WM_MOUSEMOVE: in.mx=clampi(((short)LOWORD(l)-offx)/scale,0,SW-1); in.my=clampi(((short)HIWORD(l)-offy)/scale,0,SH-1); return 0;
    case WM_LBUTTONDOWN: in.mb[1]=1; in.mpress[1]=1; SetCapture(h); return 0;
    case WM_LBUTTONUP: in.mb[1]=0; ReleaseCapture(); return 0;
    case WM_RBUTTONDOWN: in.mb[3]=1; in.mpress[3]=1; SetCapture(h); return 0;
    case WM_RBUTTONUP: in.mb[3]=0; ReleaseCapture(); return 0;
    case WM_MBUTTONDOWN: in.mb[2]=1; in.mpress[2]=1; return 0;
    case WM_MBUTTONUP: in.mb[2]=0; return 0;
    case WM_MOUSEWHEEL: in.wheel+=(short)HIWORD(w)>0?1:-1; return 0;
    case WM_KILLFOCUS: memset(in.down,0,sizeof in.down); memset(in.mb,0,sizeof in.mb); if(g.state==ST_PLAY) g.state=ST_PAUSE; return 0;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: { PAINTSTRUCT ps; HDC dc=BeginPaint(h,&ps); clear_borders=1; present(dc); EndPaint(h,&ps); return 0; }
  }
  return DefWindowProc(h,m,w,l);
}
int WINAPI WinMain(HINSTANCE hi,HINSTANCE hp,LPSTR cmd,int show){
  (void)hp; (void)cmd;
  rng_s=(u32)time(NULL)^(u32)GetTickCount()^0xA5F00Du; if(!rng_s) rng_s=1;
  timeBeginPeriod(1);
  WNDCLASS wc; memset(&wc,0,sizeof wc); wc.style=CS_HREDRAW|CS_VREDRAW|CS_OWNDC; wc.lpfnWndProc=wndproc; wc.hInstance=hi; wc.hIcon=LoadIcon(NULL,IDI_APPLICATION);
  wc.hbrBackground=(HBRUSH)GetStockObject(BLACK_BRUSH); wc.lpszClassName="GutterHell"; RegisterClass(&wc);
  int sw=GetSystemMetrics(SM_CXSCREEN), sh=GetSystemMetrics(SM_CYSCREEN); int s=3; while(s>1 && (SW*s>sw-40||SH*s>sh-100)) s--;
  RECT r={0,0,SW*s,SH*s}; AdjustWindowRect(&r,WS_OVERLAPPEDWINDOW,FALSE);
  hwnd=CreateWindow("GutterHell","GUTTER HELL",WS_OVERLAPPEDWINDOW,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,NULL,NULL,hi,NULL);
  if(!hwnd) return 1;
  resize_fb(SW*s,SH*s);
  fonts_init();
  floorS.px=calloc((size_t)MAXMW*TS*MAXMH*TS,4); wallS.px=calloc((size_t)MAXMW*TS*MAXMH*TS,4);
  post_init(); audio_init(); load_hiscore(); g.crt=1; g.lastch=0;
  title_enter();
  ShowWindow(hwnd,show); UpdateWindow(hwnd);
  HDC dc=GetDC(hwnd);
  LARGE_INTEGER freq, t0; QueryPerformanceFrequency(&freq); QueryPerformanceCounter(&t0); double last=(double)t0.QuadPart/freq.QuadPart;
  while(!in.quit){
    MSG msg; while(PeekMessage(&msg,NULL,0,0,PM_REMOVE)){ if(msg.message==WM_QUIT) in.quit=1; TranslateMessage(&msg); DispatchMessage(&msg); }
    LARGE_INTEGER tn; QueryPerformanceCounter(&tn); double t=(double)tn.QuadPart/freq.QuadPart; float dt=(float)(t-last); last=t; if(dt>0.05f) dt=0.05f;
    if(getenv("GH_TEST")){ static double t_start=0; static int stage=0; if(t_start==0) t_start=t; double e=t-t_start;
      if(stage==0&&e>3){ stage=1; FILE*f=fopen("win_title.ppm","wb"); if(f){ fprintf(f,"P6 %d %d 255\n",SW,SH); for(int q=0;q<SW*SH;q++){ unsigned char c3[3]={(unsigned char)CR(scr_px[q]),(unsigned char)CG(scr_px[q]),(unsigned char)CB(scr_px[q])}; fwrite(c3,1,3,f);} fclose(f);} in.pressed[K_ENTER]=1; }
      if(stage==1&&e>4){ stage=2; in.pressed[K_ENTER]=1; }
      if(stage>=2&&stage<3){ in.mb[1]=1; in.down[K_D]=((int)e)&1; in.mx=SW/2+60; in.my=SH/2; }
      if(stage==2&&e>9){ stage=3; FILE*f=fopen("win_play.ppm","wb"); if(f){ fprintf(f,"P6 %d %d 255\n",SW,SH); for(int q=0;q<SW*SH;q++){ unsigned char c3[3]={(unsigned char)CR(scr_px[q]),(unsigned char)CG(scr_px[q]),(unsigned char)CB(scr_px[q])}; fwrite(c3,1,3,f);} fclose(f);} }
      if(stage==3&&e>10){ char p[600]; data_path("wintest.txt",p,sizeof p); FILE*f=fopen(p,"w"); if(f){ fprintf(f,"audio_ok=%d\n",audio_ok); fclose(f);} in.quit=1; } }
    game_update(dt);
    memset(in.pressed,0,sizeof in.pressed); memset(in.mpress,0,sizeof in.mpress); in.wheel=0;
    game_render(); present(dc);
    QueryPerformanceCounter(&tn); double el=(double)tn.QuadPart/freq.QuadPart-t; double target=1.0/120; if(el<target) Sleep((DWORD)((target-el)*1000));
  }
  save_hiscore(); audio_shutdown(); ReleaseDC(hwnd,dc); timeEndPeriod(1);
  return 0;
}
