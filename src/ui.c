/* GUTTER HELL - world rendering, HUD, menus */
static void render_world(int with_player){
  float shx=frange(-1,1)*g.shake, shy=frange(-1,1)*g.shake;
  int cx=(int)floorf(g.camx+shx), cy=(int)floorf(g.camy+shy); float ox=(float)cx, oy=(float)cy;
  memset(emask,0,sizeof emask);
  for(int y=0;y<SH;y++){ int wy=cy+y; u32*dst=&scr_px[y*SW];
    if(wy<0||wy>=floorS.h){ for(int x=0;x<SW;x++) dst[x]=0; continue; }
    u32*src=&floorS.px[wy*floorS.w];
    for(int x=0;x<SW;x++){ int wx=cx+x; dst[x]=(wx<0||wx>=floorS.w)?0:(src[wx]&0xFFFFFF); } }
  /* animated liquids */
  int tx0=cx/TS-1, ty0=cy/TS-1, tx1=(cx+SW)/TS+1, ty1=(cy+SH)/TS+1; float t=g.t+g.rt*0.2f;
  for(int ty=ty0;ty<=ty1;ty++) for(int tx=tx0;tx<=tx1;tx++){ if(tx<0||ty<0||tx>=MW||ty>=MH) continue; int tt=tile[ty][tx]; if(tt!=T_LAVA&&tt!=T_SLUDGE) continue;
    for(int py=0;py<TS;py++) for(int px=0;px<TS;px++){ int wx=tx*TS+px, wy=ty*TS+py, sx=wx-cx, sy=wy-cy; if(sx<0||sy<0||sx>=SW||sy>=SH) continue;
      float v=sinf(wx*0.31f+t*1.7f+2*sinf(wy*0.19f+t))*0.5f+sinf(wy*0.37f-t*1.3f+2*sinf(wx*0.17f-t*0.7f))*0.5f; v=v*0.5f+0.5f; v=v*v*(0.85f+0.3f*hashf(wx>>1,wy>>1,(u32)(t*3)));
      if(tt==T_LAVA){ float e=clampf(v,0,1); int edge=(!(tx>0&&tile[ty][tx-1]==T_LAVA)&&px<2)||(!(tx<MW-1&&tile[ty][tx+1]==T_LAVA)&&px>13)||(!(ty>0&&tile[ty-1][tx]==T_LAVA)&&py<2)||(!(ty<MH-1&&tile[ty+1][tx]==T_LAVA)&&py>13);
        u32 c=g.act==0?rgbc(120+(int)(e*135),20+(int)(e*e*190),5+(int)(e*e*e*110)):(g.act==1?rgbc(40+(int)(e*e*150),110+(int)(e*140),10+(int)(e*e*60)):rgbc(10+(int)(e*e*120),90+(int)(e*150),110+(int)(e*140)));
        if(edge) c=g.act==0?RGB(60,14,6):(g.act==1?RGB(20,40,8):RGB(8,30,40)); scr_px[sy*SW+sx]=c; if(!edge) emask[sy*SW+sx]=1; }
      else { u32 c= v>0.85f?RGB(90,120,50):RGB(36+(int)(v*20),52+(int)(v*30),24); scr_px[sy*SW+sx]=c; } } }
  for(int i=0;i<MAXHZ;i++){ Hazard*h=&hzs[i]; if(!h->alive) continue; float x=h->x-ox, y=h->y-oy;
    if(h->type==HZ_ACID){ float k=1-h->t/h->life; for(int j=0;j<4;j++) blend_circle(&scr,x+cosf(j*2.1f+i)*h->r*0.4f,y+sinf(j*1.7f+i)*h->r*0.3f,h->r*0.6f,0x60A010,(int)(140*k)); } }
  for(int i=0;i<MAXPK;i++) if(pks[i].alive) draw_pickup(&scr,&pks[i],ox,oy,0);
  part_draw(&scr,ox,oy,0);
  for(int i=0;i<MAXPROP;i++){ Prop*p=&props[i]; if(!p->alive) continue; float x=p->x-ox, y=p->y-oy; if(x<-40||y<-40||x>SW+40||y>SH+40) continue; draw_prop(&scr,p,ox,oy); }
  for(int i=0;i<MAXE;i++){ Ent*e=&ents[i]; if(!e->alive) continue; float x=e->x-ox, y=e->y-oy; if(x<-60||y<-60||x>SW+60||y>SH+60) continue;
    int fly=!e->boss&&(ed[e->type].look==LK_EYE||ed[e->type].look==LK_SKULL||ed[e->type].look==LK_WRAITH); shadow(&scr,x,y+(fly?6:0),e->r*0.9f,fly?50:90); }
  if(with_player && P.alive) shadow(&scr,P.x-ox,P.y-oy,5,100);
  for(int i=0;i<MAXE;i++){ Ent*e=&ents[i]; if(!e->alive) continue; float x=e->x-ox, y=e->y-oy; if(x<-60||y<-60||x>SW+60||y>SH+60) continue; draw_actor(&scr,e,x,y,0); }
  if(with_player && P.alive){ int a=256; if(P.inv>0 && P.dash_t<=0 && ((int)(g.rt*20)&1)) a=140;
    draw_player_sprite(&scr,P.ch,P.x-ox,P.y-oy,P.ang+(P.kick_t>0?0.4f:0),P.anim,P.cur,P.vcur[P.cur],P.vpaint[P.cur],P.hurt>0.2f?0.6f:0,a,1.0f);
    if(P.kick_t>0){ float ka=P.ang; sp_begin(P.x-ox,P.y-oy,ka,1); K(0,2,10,1.5f,1.8f,cd[P.ch].pants); E(11,1.5f,2.2f,1.8f,0,0x101010); sp_flush(&scr,0,256,1,1); } }
  proj_draw(&scr,ox,oy,0);
  for(int y=0;y<SH;y++){ int wy=cy+y; if(wy<0||wy>=wallS.h) continue; u32*src=&wallS.px[wy*wallS.w]; u32*dst=&scr_px[y*SW];
    for(int x=0;x<SW;x++){ int wx=cx+x; if(wx<0||wx>=wallS.w) continue; u32 p=src[wx]; if(p>>24) dst[x]=p&0xFFFFFF; } }
  if(with_player && P.alive){ Look L; char_look(P.ch,&L); sp_begin(P.x-ox,P.y-oy,P.ang,1); build_human_l(&L,hold_for(P.cur),P.cur,P.vcur[P.cur],P.vpaint[P.cur],-1,P.anim,0); sp_flush(&scr,0,90,1,0); }
  for(int i=0;i<MAXE;i++){ Ent*e=&ents[i]; if(!e->alive||e->spawn>0) continue; float x=e->x-ox, y=e->y-oy; if(x<-60||y<-60||x>SW+60||y>SH+60) continue;
    if(is_wall((int)(e->x/TS),(int)((e->y+WH)/TS))){ sp_begin(x,y-e->z,e->ang,1); const EnemyDef*d=e->boss?NULL:&ed[e->type]; int lk=e->boss?boss_look(e->type):d->look;
      if(d && is_humanlook(lk)){ Look L; make_look(d,e->vs,&L); if(lk==LK_BRUTE) L.bulk=1.5f; build_human_l(&L,ent_hold(e,d),d->wcls,e->wv,e->paint,e->mw,e->anim,0); } else build_monster(lk,d,e->anim,g.t,e->state,e->vs);
      sp_flush(&scr,0,70,1,0); } }
  part_draw(&scr,ox,oy,2);
  /* lights */
  nlts=0;
  if(with_player && P.alive){ int fl=pvar(P.cur)->light || cd[P.ch].hat==H_MINER; light_add(P.x,P.y,110,0.6f,0.56f,0.5f,1);
    if(fl) light_cone(P.x,P.y,300,1.25f,1.2f,1.05f,P.ang,0.42f); else light_cone(P.x,P.y,260,1.0f,0.95f,0.8f,P.ang,0.55f);
    if(P.muzzle>0) light_add(P.x+cosf(P.ang)*12,P.y+sinf(P.ang)*12,130,1.1f,0.85f,0.5f,1);
    if(PMECH==2&&P.abil_t>0) light_add(P.x,P.y,60,0.8f,0.1f,0.05f,0); }
  else light_add(g.camx+SW/2,g.camy+SH/2,200,0.25f,0.22f,0.22f,0);
  if(g.exit_open){ float pu=0.8f+0.2f*sinf(g.rt*5); if(g.hell<0.5f) light_add(g.exitx,g.exity,90,0.2f*pu,0.9f*pu,0.4f*pu,1); else light_add(g.exitx,g.exity,100,1.0f*pu,0.2f*pu,0.1f*pu,1); }
  for(int i=0;i<nsls;i++){ SLight*L=&sls[i]; if(L->x<ox-L->r||L->x>ox+SW+L->r||L->y<oy-L->r||L->y>oy+SH+L->r) continue; float f=1;
    if(L->flick==1) f=(hashf((int)(g.rt*12),i,7)>0.3f)?1:0.15f; else if(L->flick==2) f=(hashf((int)(g.rt*20),i,9)>0.12f)?1:0.0f;
    light_add(L->x,L->y,L->r,L->cr*f,L->cg*f,L->cb*f,0); }
  for(int i=0;i<MAXPROP;i++){ Prop*p=&props[i]; if(!p->alive) continue; if(p->x<ox-120||p->x>ox+SW+120||p->y<oy-120||p->y>oy+SH+120) continue;
    if(p->type==PP_LAMP){ if(p->var<12) { if(hashf((int)(g.rt*9),i,3)<0.5f) continue; } light_add(p->x,p->y,105,0.95f,0.78f,0.5f,1); }
    else if(p->type==PP_FIREBARREL){ float f=0.85f+0.15f*sinf(g.rt*17+i)+0.1f*frnd(); light_add(p->x,p->y,85,1.0f*f,0.5f*f,0.15f*f,1); }
    else if(p->type==PP_CANDLES) light_add(p->x,p->y,45,0.8f,0.45f,0.15f,0);
    else if(p->type==PP_WRECK && p->hp>99000 && p->t<6) light_add(p->x,p->y,70,0.9f,0.4f,0.1f,0); }
  int nl=0; for(int ty=ty0;ty<=ty1&&nl<24;ty++) for(int tx=tx0;tx<=tx1&&nl<24;tx++){ if(tx<0||ty<0||tx>=MW||ty>=MH) continue; if(tile[ty][tx]==T_LAVA && ((tx+ty*3)%4)==0){ if(g.act==0) light_add(tx*TS+8.f,ty*TS+8.f,44,0.7f,0.22f,0.05f,0); else if(g.act==1) light_add(tx*TS+8.f,ty*TS+8.f,44,0.25f,0.6f,0.1f,0); else light_add(tx*TS+8.f,ty*TS+8.f,44,0.08f,0.45f,0.55f,0); nl++; } }
  for(int i=0;i<MAXPT;i++){ Part*p=&pts[i]; if(!p->alive||p->type!=PT_FLASH) continue; float k=p->life/p->max; light_add(p->x,p->y,p->size*1.3f,CR(p->col)/255.f*1.4f*k,CG(p->col)/255.f*1.4f*k,CB(p->col)/255.f*1.4f*k,1); }
  for(int i=0;i<MAXHZ;i++){ Hazard*h=&hzs[i]; if(!h->alive) continue; if(h->type==HZ_FIRE) light_add(h->x,h->y,h->r*3+20,0.9f,0.45f,0.12f,0); if(h->type==HZ_METEOR) light_add(h->x,h->y,40,0.6f*h->t/h->life,0.1f,0.0f,0); }
  for(int i=0;i<MAXPR;i++){ Proj*p=&prj[i]; if(!p->alive) continue; if(p->x<ox-60||p->x>ox+SW+60||p->y<oy-60||p->y>oy+SH+60) continue;
    if(p->type==PR_FIREBALL||p->type==PR_ROCKET) light_add(p->x,p->y,60,0.9f,0.45f,0.1f,0); else if(p->type==PR_SKULL) light_add(p->x,p->y,50,0.2f,0.8f,0.3f,0);
    else if(p->type==PR_ORB && (i&1)) light_add(p->x,p->y,40,CR(p->col)/300.f,CG(p->col)/300.f,CB(p->col)/300.f,0); else if(p->type==PR_FLAME && (i%4)==0) light_add(p->x,p->y,50,0.8f,0.4f,0.1f,0); }
  for(int i=0;i<48;i++) if(beams[i].t>0) light_add((beams[i].x0+beams[i].x1)/2,(beams[i].y0+beams[i].y1)/2,fminf(260,dist(beams[i].x0,beams[i].y0,beams[i].x1,beams[i].y1)/2+40),0.3f,0.5f,1.0f,0);
  for(int i=0;i<MAXE;i++){ Ent*e=&ents[i]; if(!e->alive||e->boss) continue; if(e->x<ox-200||e->x>ox+SW+200||e->y<oy-200||e->y>oy+SH+200) continue; const EnemyDef*d=&ed[e->type];
    if(d->wcls>=0 && wvars[d->wcls][e->wv].light) light_cone(e->x,e->y,200,0.8f,0.78f,0.65f,e->ang,0.35f);
    else if(d->outfit==OF_MINER) light_cone(e->x,e->y,170,0.75f,0.65f,0.45f,e->ang,0.45f); }
  for(int i=0;i<MAXE;i++){ Ent*e=&ents[i]; if(!e->alive) continue; if(e->boss && e->type==4) light_add(e->x,e->y,90,0.7f,0.2f,0.05f,0);
    if(e->boss && (e->type==9||e->type==10)) light_add(e->x,e->y,110,e->type==9?0.8f:0.1f,e->type==9?0.7f:0.5f,0.5f,1);
    if(!e->boss && ed[e->type].look==LK_SKULL) light_add(e->x,e->y,45,0.8f,0.35f,0.08f,0);
    if(!e->boss && ed[e->type].atk==A_LASER && e->state==2) light_add(e->tx,e->ty,50,0.2f,1.0f,0.3f,0); }
  light_compute(ox,oy); light_apply();
  /* emissive */
  if(g.exit_open){ float x=g.exitx-ox, y=g.exity-oy; u32 c=g.hell<0.5f?0x40FF80:0xFF3010;
    for(int k=0;k<3;k++) ring(&scr,x,y,5+k*3+fmodf(g.rt*8,3),1.2f,c,(int)(200-k*50),1); glow(&scr,x,y,16,c,0.8f);
    if(dist(P.x,P.y,g.exitx,g.exity)<200) text_c(&scr,&fsm,(int)x,(int)y-18,"EXIT",c,0,1); }
  for(int i=0;i<MAXPK;i++) if(pks[i].alive) draw_pickup(&scr,&pks[i],ox,oy,1);
  for(int i=0;i<MAXHZ;i++){ Hazard*h=&hzs[i]; if(!h->alive) continue; float x=h->x-ox, y=h->y-oy;
    if(h->type==HZ_FIRE){ glow(&scr,x,y,h->r*1.4f,0xFF6010,0.35f*(1-h->t/h->life)+0.1f); }
    else if(h->type==HZ_METEOR||h->type==HZ_TENTACLE){ float k=h->t/h->life; u32 c=h->type==HZ_METEOR?0xFF3010:0xC03060; ring(&scr,x,y,h->r,1.2f,c,220,1); blend_circle(&scr,x,y,h->r*k,c,90);
      if(h->type==HZ_METEOR && k>0.7f){ float z=(1-k)/0.3f*90; glow(&scr,x+z*0.4f,y-z,9,0xFFA040,1.6f); } }
    else if(h->type==HZ_WAVE){ float r=h->r*h->t/h->life; ring(&scr,x,y,r,3,0xFFA060,200,1); } }
  for(int i=0;i<MAXE;i++){ Ent*e=&ents[i]; if(!e->alive) continue; float x=e->x-ox, y=e->y-oy; if(x<-60||y<-60||x>SW+60||y>SH+60) continue;
    draw_actor(&scr,e,x,y,1);
    if(!e->boss){ const EnemyDef*d=&ed[e->type];
      if(d->atk==A_SNIPER && e->state==1){ float a=atan2f(P.y-e->y,P.x-e->x); float L=0; while(L<400&&!wall_at(e->x+cosf(a)*L,e->y+sinf(a)*L)) L+=3; aline(&scr,x,y,x+cosf(a)*L,y+sinf(a)*L,0xFF2010,(int)(120+120*sinf(g.rt*30))); }
      if(d->atk==A_LASER && e->state==1){ float a=e->ang; aline(&scr,x,y,x+cosf(a)*300,y+sinf(a)*300,0x40FF60,90); glow(&scr,x+cosf(a)*6,y+sinf(a)*6,6+6*(1-e->st),0x40FF60,1.2f); }
      if(d->atk==A_LASER && e->state==2){ float bx=e->tx-ox, by=e->ty-oy; int n=(int)(dist(x,y,bx,by)/3)+1; for(int j=0;j<=n;j++) glow(&scr,lerpf(x,bx,(float)j/n),lerpf(y,by,(float)j/n),5,0x40FF60,0.5f); aline(&scr,x,y,bx,by,0xE0FFE0,255); }
      if(d->atk==A_MOLOTOV && e->alerted) glow(&scr,x+cosf(e->ang+1.2f)*8,y+sinf(e->ang+1.2f)*8,4,0xFF8020,1.0f);
      if(e->burn>0) glow(&scr,x,y,e->r*1.6f,0xFF6010,0.5f); } }
  for(int i=0;i<MAXPROP;i++){ Prop*p=&props[i]; if(!p->alive) continue; float x=p->x-ox, y=p->y-oy; if(x<-20||y<-20||x>SW+20||y>SH+20) continue;
    if(p->type==PP_LAMP && !(p->var<12 && hashf((int)(g.rt*9),i,3)<0.5f)) glow(&scr,x,y-1,5,0xFFE0A0,1.4f);
    if(p->type==PP_FIREBARREL) glow(&scr,x,y,5,0xFF9030,1.2f);
    if(p->type==PP_CANDLES) for(int k=0;k<5;k++){ float a=k*TAU/5+p->var; glow(&scr,x+cosf(a)*3.5f,y+sinf(a)*3.5f-1,2,0xFFC060,1.5f); } }
  part_draw(&scr,ox,oy,1);
  proj_draw(&scr,ox,oy,1);
  beams_draw(&scr,ox,oy,1.0f/60);
  if(with_player && P.alive && P.muzzle>0){ float mx=P.x-ox+cosf(P.ang)*13, my=P.y-oy+sinf(P.ang)*13; glow(&scr,mx,my,10,0xFFC060,1.6f); fill_circle(&scr,mx,my,2,0xFFFFE0); }
  for(int i=0;i<MAXFT;i++) if(fts[i].alive){ FText*f=&fts[i]; text_c(&scr,&fsm,(int)(f->x-ox),(int)(f->y-oy),f->s,f->t<0.3f?mulc(f->col,f->t/0.3f):f->col,0x000000,1); }
}

/* ---------- HUD ---------- */
static void bar(int x,int y,int w,int h,float f,u32 col,u32 back){ fill_rect(&scr,x-1,y-1,w+2,h+2,0x000000); fill_rect(&scr,x,y,w,h,back); fill_rect(&scr,x,y,(int)(w*clampf(f,0,1)),h,col); }
static void draw_screen_blood(void){
  for(int i=0;i<48;i++) if(sbl[i].a>0){ SBlood*b=&sbl[i]; int a=(int)(220*clampf(b->a,0,1)); blend_circle(&scr,b->x,b->y,b->r,0x700000,a); blend_circle(&scr,b->x-b->r*0.3f,b->y-b->r*0.3f,b->r*0.4f,0xA01010,a/2);
    for(int k=0;k<3;k++){ float dx=b->x+(k-1)*b->r*0.5f; fill_rect(&scr,(int)dx,(int)b->y,2,(int)(b->r*(1.2f+k*0.4f)*(1.1f-b->a)),0x600000); } }
}
static void hud(void){
  char buf[96];
  bar(8,8,96,7,P.hp/P.maxhp,P.hp<P.maxhp*0.3f?(((int)(g.rt*6)&1)?0xFF2020:0x901010):0xD01818,0x300808);
  snprintf(buf,sizeof buf,"%d",(int)ceilf(P.hp)); text_o(&scr,&fsm,108,8,buf,0xFF8080,0,1);
  if(P.armor>0){ bar(8,18,96,3,P.armor/100,0x3080FF,0x081830); }
  const CharDef*c=&cd[P.ch]; float af=P.abil_cd<=0?1:1-P.abil_cd/c->abil_cd;
  bar(8,25,96,3,af,P.abil_cd<=0?(((int)(g.rt*4)&1)?0xFFE040:0xFFA020):0x806020,0x201808);
  snprintf(buf,sizeof buf,"[F] %s%s",c->abil,P.abil_cd<=0?"":""); text_o(&scr,&fsm,8,31,buf,P.abil_cd<=0?0xFFE080:0x907040,0,1);
  { u32 kc=P.kick_cd<=0?0xE0E0E0:0x606060; text_o(&scr,&fsm,8,41,"[RMB/V] KICK",kc,0,1); if(P.kick_cd>0) bar(70,43,30,2,1-P.kick_cd/0.45f,0xC0C0C0,0x202020); }
  /* weapon */
  { int w=P.cur, n=nvars(w), cnt=0, idx=0; for(int i=0;i<n;i++) if(P.vhave[w]&(1<<i)){ cnt++; if(i<=P.vcur[w]) idx=cnt; }
    text_o(&scr,&fmd,8,SH-38,wvars[w][P.vcur[w]].name,0xFFE0A0,0,1);
    if(n>1){ snprintf(buf,sizeof buf,"[ ] %d/%d of %d",idx,cnt,n); text_o(&scr,&fsm,10+text_w(&fmd,wvars[w][P.vcur[w]].name,1),SH-35,buf,cnt>1?0xA0C0FF:0x606878,0,1); } }
  if(P.cur==W_PISTOL) snprintf(buf,sizeof buf,"%d / INF",P.mag[P.cur]); else if(P.cur==W_CHAINSAW) snprintf(buf,sizeof buf,"FUEL %d",P.mag[P.cur]); else snprintf(buf,sizeof buf,"%d / %d",P.mag[P.cur],P.ammo[P.cur]);
  text_o(&scr,&fmd,8,SH-24,buf,P.mag[P.cur]==0?0xFF4040:0xFFFFFF,0,1);
  if(P.reload_t>0){ float rt=preload(P.cur); bar(8,SH-10,70,3,1-P.reload_t/rt,0xFFFFFF,0x303030); text_o(&scr,&fsm,82,SH-12,"RELOAD",0xFFFFFF,0,1); }
  for(int i=0;i<P.grenades;i++){ fill_circle(&scr,100+i*7,SH-18,2.6f,0x000000); fill_circle(&scr,100+i*7,SH-18,2,0x5A8A3A); }
  int x=8; for(int w=0;w<NW;w++){ if(!P.have[w]) continue; u32 col=w==P.cur?0xFFE080:((P.mag[w]+P.ammo[w]>0||w==0)?0x807060:0x402020); char k[4]; snprintf(k,sizeof k,"%c",w<9?'1'+w:'0'); fill_rect(&scr,x,SH-50,9,9,0x000000); rect_line(&scr,x,SH-50,9,9,col); text(&scr,&fsm,x+2,SH-49,k,col,1); x+=11; }
  /* objective */
  { int a=g.act*9+g.level, nxt=((a-1)/4+1)*4+1; if(nxt>(g.act+1)*9) nxt=(g.act+1)*9+1; snprintf(buf,sizeof buf,"ACT %d-%d  %s   NEXT CHECKPOINT %d-%d",g.act+1,g.level,g.lname?g.lname:"",(nxt-1)/9+1,(nxt-1)%9+1); } text_c(&scr,&fsm,SW/2,6,buf,0xC0A0A0,0,1);
  if(g.boss_level && !g.bossdead) snprintf(buf,sizeof buf,g.boss_spawned?"KILL %s":"FIND THE ARENA",g.bossname);
  else if(!g.exit_open) snprintf(buf,sizeof buf,"KILLS %d / %d",g.kills,g.kneed); else snprintf(buf,sizeof buf,"EXIT OPEN");
  text_c(&scr,&fsm,SW/2,15,buf,g.exit_open?0x60FF80:0xFFFFFF,0,1);
  /* score/combo */
  snprintf(buf,sizeof buf,"%ld",g.score); text_o(&scr,&fmd,SW-8-text_w(&fmd,buf,1),6,buf,0xFFFFFF,0,1);
  if(g.combo>1){ int mult=1+g.combo/4; if(mult>10) mult=10; snprintf(buf,sizeof buf,"x%d  %d KILLS",mult,g.combo); u32 cc=mult>5?0xFF3030:(mult>2?0xFFA030:0xFFE080);
    int sc=mult>5?2:1; text_o(&scr,&fsm,SW-8-text_w(&fsm,buf,sc),22,buf,cc,0,sc); bar(SW-70,22+8*sc+2,62,2,g.combo_t/(3*P.m_combo),cc,0x202020); }
  /* minimap */
  int mw=72, mh=56, mx0=SW-mw-6, my0=SH-mh-6; blend_rect(&scr,mx0-1,my0-1,mw+2,mh+2,0x000000,170); int ptx=(int)(P.x/TS), pty=(int)(P.y/TS);
  for(int y=0;y<mh;y++) for(int xx=0;xx<mw;xx++){ int tx=ptx-mw/2+xx, ty=pty-mh/2+y; if(tx<0||ty<0||tx>=MW||ty>=MH||!seen[ty][tx]) continue; int tt=tile[ty][tx];
    u32 c=tt==T_WALL?0x6A6060:(tt==T_LAVA?0xC04010:(tt==T_SLUDGE?0x305020:0x202024)); pblend(&scr,mx0+xx,my0+y,c,200); }
  for(int i=0;i<MAXE;i++){ Ent*e=&ents[i]; if(!e->alive||!e->alerted) continue; int ex=(int)(e->x/TS)-ptx+mw/2, ey=(int)(e->y/TS)-pty+mh/2; if(ex<0||ey<0||ex>=mw||ey>=mh) continue; pset(&scr,mx0+ex,my0+ey,e->boss?0xFF00FF:0xFF3030); }
  if(g.exit_open){ int ex=(int)(g.exitx/TS)-ptx+mw/2, ey=(int)(g.exity/TS)-pty+mh/2; if(ex>=0&&ey>=0&&ex<mw&&ey<mh&&((int)(g.rt*4)&1)) fill_rect(&scr,mx0+ex-1,my0+ey-1,3,3,0x40FF80); }
  fill_rect(&scr,mx0+mw/2-1,my0+mh/2-1,2,2,0xFFFFFF);
  /* exit arrow */
  if(g.exit_open || (g.boss_level&&!g.boss_spawned)){ float tx=g.exit_open?g.exitx:(g.ax0+g.ax1)/2, ty=g.exit_open?g.exity:(g.ay0+g.ay1)/2; float sx=tx-g.camx, sy=ty-g.camy;
    if(sx<0||sy<0||sx>SW||sy>SH){ float a=atan2f(sy-SH/2,sx-SW/2); float ax=SW/2+cosf(a)*(SW/2-24), ay=SH/2+sinf(a)*(SH/2-24); u32 col=g.exit_open?0x40FF80:0xFF4040;
      for(int k=0;k<6;k++){ float r=6-k; fill_circle(&scr,ax-cosf(a)*k*1.5f,ay-sinf(a)*k*1.5f,r*0.6f,col); } } }
  /* boss bar */
  if(g.boss_spawned && !g.bossdead && g.boss_idx>=0 && ents[g.boss_idx].alive){ Ent*b=&ents[g.boss_idx]; bar(SW/2-110,SH-16,220,6,b->hp/b->maxhp,0xC01010,0x200404); text_c(&scr,&fsm,SW/2,SH-26,g.bossname,0xFF6060,0,1); }
  if(g.msg_t>0){ u32 c=g.msg_t<0.5f?mulc(0xFFE0C0,g.msg_t*2):0xFFE0C0; text_c(&scr,&fmd,SW/2,SH/2+60,g.msg,c,0,1); }
  if(g.card_t>0 && g.bosscard<=0){ float k=clampf(g.card_t>2.4f?(2.8f-g.card_t)*2.5f:g.card_t/0.6f,0,1); u32 c=mulc(0xD02020,k); snprintf(buf,sizeof buf,"ACT %d: %s  -  LEVEL %d",g.act+1,act_names[g.act],g.level);
    text_c(&scr,&fbg,SW/2,SH/2-50,buf,mulc(0xFFFFFF,k),0,1); text_c(&scr,&fbg,SW/2,SH/2-30,g.lname?g.lname:"",c,0,2); }
  if(g.bosscard>0){ float k=clampf(g.bosscard/0.6f,0,1); text_c(&scr,&fbg,SW/2,SH/2-60,g.bossname,mulc(0xFF2010,k),0,3); text_c(&scr,&fmd,SW/2,SH/2-8,g.bosssub,mulc(0xE0C0C0,k),0,1); }
  if(g.slowmo>0 && PMECH==0 && P.abil_t>0) text_c(&scr,&fsm,SW/2,26,"- BULLET TIME -",0x80C0FF,0,1);
}
static void crosshair(int reload){
  int x=in.mx, y=in.my; u32 c=reload?0xFF4040:0xFFFFFF; float sp=3+P.recoil*4;
  for(int k=0;k<4;k++){ float a=k*PI/2; int x0=(int)(x+cosf(a)*sp), y0=(int)(y+sinf(a)*sp), x1=(int)(x+cosf(a)*(sp+4)), y1=(int)(y+sinf(a)*(sp+4));
    line(&scr,x0+1,y0+1,x1+1,y1+1,0); line(&scr,x0,y0,x1,y1,c); }
  pset(&scr,x,y,0xFF2020);
}

/* ---------- menus ---------- */
static void slot_open(int save,int ret);
static int charsel_next;
static int title_sel=0; static float title_cam_t=0; static int title_ready=0;
static void title_enter(void){
  g.state=ST_TITLE; g.level=1; g.loop=0; g.hell=0; P.alive=0; P.x=-9999; clear_world();
  g.act=irnd(NACT); g.level=1+irnd(9); level_generate(); g.lname=NULL; g.boss_level=0; g.exit_open=0;
  float h=g.hell; g.ambr=lerpf(0.36f,0.46f,h); g.ambg=lerpf(0.36f,0.16f,h); g.ambb=lerpf(0.46f,0.12f,h);
  music_set(MUS_TITLE,g.level); title_ready=1; title_cam_t=0;
}
static void wrap_text(int x,int y,int w,const char*s,u32 c){
  char line_[64]; int n=0; int cw=fsm.w; const char*p=s; int cy=y;
  while(*p){ const char*q=p; while(*q && *q!=' ') q++; int len=(int)(q-p);
    if((n+len+(n?1:0))*cw>w && n>0){ line_[n]=0; text(&scr,&fsm,x,cy,line_,c,1); cy+=fsm.h+2; n=0; }
    if(n) line_[n++]=' '; for(int i=0;i<len&&n<62;i++) line_[n++]=p[i]; p=q; while(*p==' ') p++; }
  if(n){ line_[n]=0; text(&scr,&fsm,x,cy,line_,c,1); }
}
static void title_update(float dt){
  title_cam_t+=dt*0.08f; g.t+=dt; g.rt+=0;
  g.camx=(MW*TS-SW)*(0.5f+0.4f*sinf(title_cam_t)); g.camy=(MH*TS-SH)*(0.5f+0.4f*sinf(title_cam_t*1.3f+1));
  for(int k=0;k<4;k++){ Part*p=pnew(PT_RAIN); p->x=g.camx+frange(-40,SW+40); p->y=g.camy-10+frange(0,SH); p->vx=-60; p->vy=380; p->life=p->max=0.5f; }
  if(frnd()<dt*0.5f){ Prop*pp=NULL; for(int t=0;t<20&&!pp;t++){ Prop*q=&props[irnd(MAXPROP)]; if(q->alive&&q->type==PP_FIREBARREL) pp=q; } }
  part_update(dt); props_update(dt);
  int items=5;
  if(in.pressed[K_W]||in.pressed[K_UP]){ title_sel=(title_sel+items-1)%items; snd(S_MENU,0.6f,0,1); }
  if(in.pressed[K_S]||in.pressed[K_DOWN]){ title_sel=(title_sel+1)%items; snd(S_MENU,0.6f,0,1); }
  for(int i=0;i<items;i++){ int y=160+i*15; if(in.my>=y-2&&in.my<y+13&&in.mx>SW/2-70&&in.mx<SW/2+70){ if(title_sel!=i){ title_sel=i; snd(S_MENU,0.5f,0,1);} if(in.mpress[1]) in.pressed[K_ENTER]=1; } }
  if(in.pressed[K_ENTER]||in.pressed[K_SPACE]){ snd(S_SELECT,0.8f,0,1);
    if(title_sel==0){ g.state=ST_CHARSEL; g.act=0; g.sel=0; charsel_next=0; }
    else if(title_sel==1){ slot_open(0,ST_TITLE); }
    else if(title_sel==2){ g.state=ST_HELP; }
    else if(title_sel==3){ g.crt=!g.crt; }
    else in.quit=1; }
  if(in.pressed[K_ESC]) in.quit=1;
}
static void title_render(void){
  render_world(0); post_fx(g.rt,0,0,g.hell*0.6f,0,0,0);
  blend_rect(&scr,0,0,SW,SH,0x000000,90);
  const char*t1="GUTTER"; const char*t2="HELL";
  int y=40; float wob=sinf(g.rt*2)*1.5f;
  text_c(&scr,&fbg,SW/2+(int)wob,y,t1,0xE8E0D0,0x200000,4);
  text_c(&scr,&fbg,SW/2-(int)wob,y+52,t2,0xC01010,0x000000,4);
  for(int i=0;i<14;i++){ int x=SW/2-70+(int)(hashf(i,1,5)*140); float len=fmodf(g.rt*(6+hashf(i,2,5)*10)+hashf(i,3,5)*30,26); fill_rect(&scr,x,y+52+50,2,(int)len,0x900808); fill_circle(&scr,x+1,y+102+len,1.6f,0xB01010); }
  const char*items[5]={"DESCEND","LOAD GAME","HOW TO PLAY",g.crt?"SCANLINES: ON":"SCANLINES: OFF","QUIT"};
  for(int i=0;i<5;i++){ u32 c=i==title_sel?0xFFE080:0x907060; text_c(&scr,&fmd,SW/2,160+i*15,items[i],c,0,1); if(i==title_sel){ text(&scr,&fmd,SW/2-80,160+i*15,">",0xFF3030,1); text(&scr,&fmd,SW/2+72,160+i*15,"<",0xFF3030,1); } }
  char buf[64]; snprintf(buf,sizeof buf,"HIGH SCORE  %ld",g.hiscore); text_c(&scr,&fsm,SW/2,SH-24,buf,0xA08080,0,1);
  #ifdef _WIN32
  text_c(&scr,&fsm,SW/2,SH-12,"Win32 GDI 1985  //  MMSYSTEM  //  X11 misc-fixed fonts  //  pure software",0x605050,0,1);
#else
  text_c(&scr,&fsm,SW/2,SH-12,"Xlib 1987  //  X11 core fonts  //  MIT-SHM  //  pure software",0x605050,0,1);
#endif
}
static void help_render(void){
  render_world(0); blend_rect(&scr,0,0,SW,SH,0x000000,200);
  text_c(&scr,&fbg,SW/2,14,"HOW TO SURVIVE",0xC01010,0,1);
  static const char*L[]={"WASD / ARROWS ........ MOVE","MOUSE ................ AIM","LEFT CLICK ........... FIRE","RIGHT CLICK / V / C .. KICK  (launches enemies, parries bullets!)","SPACE / SHIFT ........ DASH  (invulnerable)",
    "F .................... CHARACTER ABILITY","G .................... THROW GRENADE","R .................... RELOAD","Q/E/WHEEL/1-0 WEAPON  [ ] or Z X  VARIANT  TAB LAST","ESC .................. PAUSE    M  mute music   F11  fullscreen",
    "","Kill 70% of the vermin to open the exit. Every second level ends in an arena -","something big lives there. Chain kills fast for score multipliers.","Barrels and cars explode. Kick enemy shots back at them.","Between levels: pick one of three perks, then choose which weapon variants to equip."};
  for(int i=0;i<15;i++) text(&scr,&fsm,30,44+i*12,L[i],i<10?0xE0D0C0:0xA09080,1);
  text_c(&scr,&fsm,SW/2,SH-16,"PRESS ENTER / ESC",0xFFE080,0,1);
}
static int charsel_next=0; /* 0 = new run, 1 = next act / next loop */
static void charsel_update(float dt){
  g.t+=dt; part_update(dt);
  if(in.pressed[K_A]||in.pressed[K_LEFT]){ g.sel=(g.sel+3)%4; snd(S_MENU,0.6f,0,1); }
  if(in.pressed[K_D]||in.pressed[K_RIGHT]){ g.sel=(g.sel+1)%4; snd(S_MENU,0.6f,0,1); }
  for(int i=0;i<4;i++){ int x=12+i*117; if(in.mx>=x&&in.mx<x+108&&in.my>40&&in.my<240){ if(g.sel!=i){ g.sel=i; snd(S_MENU,0.5f,0,1);} if(in.mpress[1]) in.pressed[K_ENTER]=1; } }
  if(in.pressed[K_ENTER]||in.pressed[K_SPACE]){ snd(S_SELECT,1,0,1); int ch=g.act*4+g.sel; if(charsel_next) start_act(ch); else new_game(ch); }
  if(in.pressed[K_ESC] && !charsel_next) title_enter();
}
static void charsel_render(void){
  render_world(0); blend_rect(&scr,0,0,SW,SH,0x000000,170);
  char hb[64]; snprintf(hb,sizeof hb,"ACT %d: %s - CHOOSE YOUR SINNER",g.act+1,act_names[g.act]); text_c(&scr,&fbg,SW/2,10,hb,0xD02020,0,1);
  for(int i=0;i<4;i++){ int ci=g.act*4+i; const CharDef*c=&cd[ci]; int x=12+i*117, y=34, w=108, h=214; int s=i==g.sel;
    blend_rect(&scr,x,y,w,h,s?0x301010:0x101010,220); rect_line(&scr,x,y,w,h,s?0xFF3030:0x404040);
    float a=s?atan2f(in.my-(y+50),in.mx-(x+w/2)):PI/2+sinf(g.rt+i)*0.3f;
    draw_player_sprite(&scr,ci,x+w/2,y+50,a,s?g.rt*8:0,c->w2,std_var(c->w2,g.act),0,0,256,3.2f);
    text_c(&scr,&fsm,x+w/2,y+90,c->name,s?0xFFFFFF:0xA0A0A0,0,1); text_c(&scr,&fsm,x+w/2,y+100,c->title,0xC04040,0,1);
    text(&scr,&fsm,x+6,y+114,"HP",0x909090,1); bar(x+28,y+115,74,4,c->hp/160,0xC02020,0x200808);
    text(&scr,&fsm,x+6,y+124,"SPD",0x909090,1); bar(x+28,y+125,74,4,(c->speed-70)/50,0x20C0C0,0x082020);
    char buf[48]; snprintf(buf,sizeof buf,"%s",wvars[c->w2][std_var(c->w2,g.act)].name); text(&scr,&fsm,x+6,y+134,buf,0xFFE0A0,1);
    text(&scr,&fsm,x+6,y+146,c->abil,0xFFC040,1); wrap_text(x+6,y+156,w-10,c->abildesc,0xB0A090); wrap_text(x+6,y+188,w-10,c->desc,0x808080); }
  text_c(&scr,&fsm,SW/2,SH-14,charsel_next?"New act, new sinner: weapons and perks start fresh, score carries over":"A/D + ENTER  or CLICK      ESC back",0xFFE080,0,1);
}
static void actclear_update(float dt){ g.card_t+=dt; part_update(dt);
  if(g.card_t>1.0f && (in.pressed[K_ENTER]||in.pressed[K_SPACE]||in.mpress[1])){ snd(S_SELECT,1,0,1); g.act++; g.sel=0; charsel_next=1; g.state=ST_CHARSEL; } }
static void actclear_render(void){
  render_world(1); post_fx(g.rt,0,0,0,0,0,0); blend_rect(&scr,0,0,SW,SH,0x000000,170);
  char b[64]; snprintf(b,sizeof b,"ACT %d COMPLETE",g.act+1); text_c(&scr,&fbg,SW/2,40,b,0x60FF80,0,3);
  text_c(&scr,&fmd,SW/2,96,act_names[g.act],0xE0D0C0,0,1);
  snprintf(b,sizeof b,"NEXT: ACT %d - %s",g.act+2,act_names[g.act+1]); text_c(&scr,&fbg,SW/2,130,b,0xD02020,0,2);
  snprintf(b,sizeof b,"SCORE %ld",g.score); text_c(&scr,&fmd,SW/2,176,b,0xFFE080,0,1);
  text_c(&scr,&fsm,SW/2,SH-24,"ENTER - choose a new character",0xFFFFFF,0,1);
}
/* ---------- loadout: browse owned weapons and variants, pick what to equip before the next level ---------- */
static int lo_sel=0, lo_list[NW], lo_n=0; static float lo_t=0;
static void loadout_build(void){ lo_n=0; for(int w=0;w<NW;w++) if(P.have[w]) lo_list[lo_n++]=w; if(lo_sel>=lo_n) lo_sel=lo_n-1; if(lo_sel<0) lo_sel=0; }
static void loadout_open(void){
  loadout_build(); lo_sel=0; for(int i=0;i<lo_n;i++) if(lo_list[i]==P.cur) lo_sel=i;
  lo_t=0; g.state=ST_LOADOUT;
}
static int lo_vcount(int w){ int c=0, n=nvars(w); for(int i=0;i<n;i++) if(P.vhave[w]&(1<<i)) c++; return c; }
static void loadout_equip(int w,int v){
  if(v<0||v>=nvars(w)||!(P.vhave[w]&(1<<v))){ snd(S_EMPTY,0.5f,0,0.6f); return; }
  if(P.vcur[w]==v) return;
  P.vcur[w]=v; int m=pmag(w); if(P.mag[w]>m){ if(w!=W_PISTOL&&w!=W_CHAINSAW) P.ammo[w]+=P.mag[w]-m; P.mag[w]=m; }
  snd(S_RELOAD,0.5f,0,1.2f);
}
static void loadout_cycle(int d){
  int w=lo_list[lo_sel], n=nvars(w); if(lo_vcount(w)<2){ snd(S_EMPTY,0.4f,0,0.6f); return; }
  int v=P.vcur[w]; for(int k=1;k<=n;k++){ int nv=((v+d*k)%n+n)%n; if(P.vhave[w]&(1<<nv)){ loadout_equip(w,nv); return; } }
}
static void loadout_start(void){
  if(lo_n>0){ int w=lo_list[lo_sel]; if(w!=P.cur){ P.lastw=P.cur; P.cur=w; } }
  snd(S_SELECT,1,0,1); g.state=ST_PLAY; start_level();
}
#define LO_LX 12
#define LO_LY 46
#define LO_RH 14
#define LO_PX 176
#define LO_PY 40
#define LO_VY (LO_PY+24)
#define LO_BTN_Y (SH-29)
static void loadout_update(float dt){
  lo_t+=dt; loadout_build(); if(lo_n==0){ loadout_start(); return; }
  int prev=lo_sel;
  if(in.pressed[K_W]||in.pressed[K_UP]||in.pressed[K_Q]) lo_sel=(lo_sel+lo_n-1)%lo_n;
  if(in.pressed[K_S]||in.pressed[K_DOWN]||in.pressed[K_E]||in.pressed[K_TAB]) lo_sel=(lo_sel+1)%lo_n;
  if(in.wheel) lo_sel=((lo_sel+(in.wheel>0?-1:1))%lo_n+lo_n)%lo_n;
  for(int k=0;k<10;k++) if(in.pressed[K_1+k]){ int st=k<9?k:-1;
    if(k==9){ int c=lo_list[lo_sel]>=9?lo_list[lo_sel]:8; for(int j=1;j<=4;j++){ int w=9+((c-9+j)%4+4)%4; if(P.have[w]){ st=w; break; } } }
    for(int i=0;i<lo_n;i++) if(lo_list[i]==st) lo_sel=i; }
  for(int i=0;i<lo_n;i++){ int y=LO_LY+i*LO_RH; if(in.mx>=LO_LX&&in.mx<LO_LX+152&&in.my>=y&&in.my<y+LO_RH-1){ lo_sel=i; } }
  if(lo_sel!=prev) snd(S_MENU,0.5f,0,1);
  int w=lo_list[lo_sel], n=nvars(w);
  if(in.pressed[K_A]||in.pressed[K_LEFT]||in.pressed[K_LBR]) loadout_cycle(-1);
  if(in.pressed[K_D]||in.pressed[K_RIGHT]||in.pressed[K_RBR]) loadout_cycle(1);
  if(in.mpress[1]){
    for(int v=0;v<n;v++){ int y=LO_VY+v*12; if(in.mx>=LO_PX+4&&in.mx<LO_PX+292&&in.my>=y-2&&in.my<y+10) loadout_equip(w,v); }
    if(lo_t>0.3f && in.mx>=SW/2-50&&in.mx<SW/2+50&&in.my>=LO_BTN_Y&&in.my<LO_BTN_Y+14){ loadout_start(); return; } }
  if(lo_t>0.3f && (in.pressed[K_ENTER]||in.pressed[K_SPACE])) loadout_start();
}
/* one stat row: label, bar (stock variant = 60%), value text, variant modifier vs stock */
static void lo_stat(int x,int y,const char*label,const char*val,float mod,int lower_better){
  text(&scr,&fsm,x,y,label,0x909090,1);
  float f=lower_better?0.6f/fmaxf(mod,0.05f):0.6f*mod;
  u32 col=fabsf(mod-1)<0.005f?0xC0A070:(((mod>1)!=(lower_better!=0))?0x50D060:0xD05040);
  bar(x+52,y+1,96,4,f,col,0x201810); fill_rect(&scr,x+52+57,y,1,6,0x707070);
  text(&scr,&fsm,x+154,y,val,0xE0D0C0,1);
  if(fabsf(mod-1)>=0.005f){ char b[16]; int pc=(int)lrintf((mod-1)*100); snprintf(b,sizeof b,"%+d%%",pc); text(&scr,&fsm,x+210,y,b,col,1); }
}
static void loadout_render(void){
  render_world(1); post_fx(g.rt,0,0,0,0,0,0); blend_rect(&scr,0,0,SW,SH,0x000000,190);
  char buf[96];
  text_c(&scr,&fbg,SW/2,6,"LOADOUT",0xFFE080,0,1);
  { int L=clampi(g.level,1,9); snprintf(buf,sizeof buf,"NEXT: ACT %d-%d  %s",g.act+1,g.level,level_names[g.act][L-1]); text_c(&scr,&fsm,SW/2,26,buf,0xC0A0A0,0,1); }
  if(lo_n==0) return;
  /* weapon list */
  for(int i=0;i<lo_n;i++){ int w=lo_list[i], y=LO_LY+i*LO_RH, s=i==lo_sel; int cnt=lo_vcount(w), n=nvars(w);
    blend_rect(&scr,LO_LX,y,152,LO_RH-2,s?0x401010:0x141010,220); rect_line(&scr,LO_LX,y,152,LO_RH-2,s?0xFF4040:0x403030);
    char k[4]; snprintf(k,sizeof k,"%c",w<9?'1'+w:'0'); text(&scr,&fsm,LO_LX+4,y+3,k,0x806060,1);
    text(&scr,&fsm,LO_LX+14,y+3,wd[w].name,s?0xFFE080:0xC0B090,1);
    if(w==P.cur) text(&scr,&fsm,LO_LX+14+text_w(&fsm,wd[w].name,1)+4,y+3,"*",0xFF6040,1);
    if(n>1){ snprintf(buf,sizeof buf,"%d/%d",cnt,n); text(&scr,&fsm,LO_LX+148-text_w(&fsm,buf,1),y+3,buf,cnt>1?0xA0C0FF:0x606878,1); } }
  /* detail panel */
  int w=lo_list[lo_sel], n=nvars(w), vc=P.vcur[w]; const WeapDef*W=&wd[w]; const WVar*V=&wvars[w][vc];
  int px=LO_PX, py=LO_PY, pw=292, ph=SH-33-LO_PY;
  blend_rect(&scr,px,py,pw,ph,0x141010,230); rect_line(&scr,px,py,pw,ph,0x804040);
  text_o(&scr,&fmd,px+6,py+5,W->name,0xFFE0A0,0,1);
  draw_player_sprite(&scr,P.ch,px+pw-62,py+52,sinf(g.rt*0.8f)*0.2f,0,w,vc,P.vpaint[w],0,256,3.0f);
  for(int v=0;v<n;v++){ int y=LO_VY+v*12, own=(P.vhave[w]>>v)&1, eq=v==vc; const WVar*Q=&wvars[w][v];
    if(eq) blend_rect(&scr,px+4,y-2,200,12,0x502010,200);
    if(own){ text(&scr,&fsm,px+8,y,eq?">":"-",eq?0xFF3030:0x605050,1); text(&scr,&fsm,px+16,y,Q->name,eq?0xFFE080:0xC0B090,1);
      char tg[48]=""; if(Q->light) strcat(tg," LIGHT"); if(Q->scope) strcat(tg," SCOPE"); if(Q->supp) strcat(tg," SILENCED"); if(Q->drum) strcat(tg," DRUM"); if(Q->shortb) strcat(tg," SHORT");
      if(tg[0]) text(&scr,&fsm,px+16+text_w(&fsm,Q->name,1)+2,y,tg,0x7090B0,1); }
    else text(&scr,&fsm,px+16,y,"???  not found yet",0x504848,1); }
  /* stats of the equipped variant, with perks applied; % = variant modifier vs the stock model */
  int sy=LO_VY+6*12+6; fill_rect(&scr,px+6,sy-4,pw-12,1,0x403030);
  float dmg=W->dmg*V->dmg*P.m_dmg, rate=W->rate*V->rate*P.m_rate, spr=W->spread*V->spread*P.m_spread;
  if(W->pellets>1) snprintf(buf,sizeof buf,"%.0f x%d",dmg,W->pellets); else snprintf(buf,sizeof buf,"%.0f",dmg); lo_stat(px+8,sy,"DAMAGE",buf,V->dmg,0);
  snprintf(buf,sizeof buf,"%.1f/s",rate); lo_stat(px+8,sy+12,"FIRE RATE",buf,V->rate,0);
  if(W->speed<=0&&W->proj!=PR_RAIL) snprintf(buf,sizeof buf,"-"); else snprintf(buf,sizeof buf,"%.1f deg",spr*57.3f); lo_stat(px+8,sy+24,"SPREAD",buf,V->spread,1);
  snprintf(buf,sizeof buf,"%d",pmag(w)); lo_stat(px+8,sy+36,w==W_CHAINSAW?"FUEL":"MAGAZINE",buf,V->mag,0);
  if(w==W_CHAINSAW) snprintf(buf,sizeof buf,"-"); else snprintf(buf,sizeof buf,"%.2fs",preload(w)); lo_stat(px+8,sy+48,"RELOAD",buf,V->reload,1);
  snprintf(buf,sizeof buf,"%.0f",dmg*W->pellets*rate); lo_stat(px+8,sy+60,"DPS",buf,V->dmg*V->rate,0);
  if(w==W_PISTOL) snprintf(buf,sizeof buf,"AMMO  %d / INF",P.mag[w]); else if(w==W_CHAINSAW) snprintf(buf,sizeof buf,"FUEL  %d",P.mag[w]); else snprintf(buf,sizeof buf,"AMMO  %d / %d",P.mag[w],P.ammo[w]);
  text(&scr,&fsm,px+8,sy+76,buf,0xA09080,1);
  text(&scr,&fsm,px+pw-6-text_w(&fsm,"% vs stock model",1),sy+76,"% vs stock model",0x605050,1);
  /* start button + hints */
  { int bx=SW/2-50, by=LO_BTN_Y, hv=in.mx>=bx&&in.mx<bx+100&&in.my>=by&&in.my<by+14; blend_rect(&scr,bx,by,100,14,hv?0x502010:0x301010,230); rect_line(&scr,bx,by,100,14,hv?0xFF6040:0xA04040);
    text_c(&scr,&fsm,SW/2,by+4,"START LEVEL",0xFFE080,0,1); }
  text(&scr,&fsm,8,SH-11,"W/S 1-0 WEAPON   A/D [ ] Z/X VARIANT",0x907060,1);
  text(&scr,&fsm,SW-8-text_w(&fsm,"ENTER START  * = IN HAND",1),SH-11,"ENTER START  * = IN HAND",0x907060,1);
}
static void perk_update(float dt){
  (void)dt; for(int k=0;k<3;k++){ int x=40+k*140; if(in.mx>=x&&in.mx<x+120&&in.my>100&&in.my<200){ if(g.sel!=k){ g.sel=k; snd(S_MENU,0.5f,0,1);} if(in.mpress[1]) in.pressed[K_ENTER]=1; }
    if(in.pressed[K_1+k]){ g.sel=k; in.pressed[K_ENTER]=1; } }
  if(in.pressed[K_A]||in.pressed[K_LEFT]){ g.sel=(g.sel+2)%3; snd(S_MENU,0.6f,0,1); }
  if(in.pressed[K_D]||in.pressed[K_RIGHT]){ g.sel=(g.sel+1)%3; snd(S_MENU,0.6f,0,1); }
  if(in.pressed[K_ENTER]){ apply_perk(g.perk_choices[g.sel]); snd(S_SELECT,1,0,1); g.level++; loadout_open(); }
}
static void perk_render(void){
  render_world(1); post_fx(g.rt,0,0,0,0,0,0); blend_rect(&scr,0,0,SW,SH,0x000000,180);
  text_c(&scr,&fbg,SW/2,20,"LEVEL CLEARED",0x60FF80,0,2);
  char buf[96]; snprintf(buf,sizeof buf,"KILLS %d   TIME %d:%02d   SCORE %ld",g.lvkills,(int)g.lvtime/60,(int)g.lvtime%60,g.score); text_c(&scr,&fsm,SW/2,62,buf,0xE0E0E0,0,1);
  text_c(&scr,&fmd,SW/2,80,"CHOOSE A GIFT FROM THE DARK",0xC0A0A0,0,1);
  for(int k=0;k<3;k++){ int x=40+k*140, y=100; int s=k==g.sel; const PerkDef*p=&pd[g.perk_choices[k]];
    blend_rect(&scr,x,y,120,100,s?0x401010:0x141010,230); rect_line(&scr,x,y,120,100,s?0xFF4040:0x504040);
    snprintf(buf,sizeof buf,"%d",k+1); text_o(&scr,&fmd,x+6,y+4,buf,0x806060,0,1);
    text_c(&scr,&fmd,x+60,y+24,p->name,s?0xFFE080:0xC0B090,0,1); wrap_text(x+8,y+50,104,p->desc,0xD0C0B0); }
  text_c(&scr,&fsm,SW/2,SH-20,"1/2/3, A/D + ENTER, or CLICK",0xFFE080,0,1);
}
static void dead_update(float dt){ g.t+=dt*0.3f; part_update(dt*0.3f);
  if(in.pressed[K_C]||in.pressed[K_SPACE]){ snd(S_SELECT,1,0,1); continue_level(); }
  else if(in.pressed[K_R]){ snd(S_SELECT,1,0,1); new_game(g.lastch); } else if(in.pressed[K_ENTER]||in.pressed[K_ESC]){ title_enter(); } }
static void stats_block(int y){
  char buf[96]; int acc=g.shots?g.hits*100/g.shots:0; if(acc>100) acc=100;
  snprintf(buf,sizeof buf,"REACHED  ACT %d-%d  %s",g.act+1,g.level,g.lname?g.lname:""); text_c(&scr,&fmd,SW/2,y,buf,0xE0D0C0,0,1);
  snprintf(buf,sizeof buf,"KILLS %d    BEST COMBO %d    ACCURACY %d%%",g.total_kills,g.best_combo,acc); text_c(&scr,&fsm,SW/2,y+18,buf,0xC0B0A0,0,1);
  snprintf(buf,sizeof buf,"TIME %d:%02d    SCORE %ld    BEST %ld",(int)g.gtime/60,(int)g.gtime%60,g.score,g.hiscore); text_c(&scr,&fsm,SW/2,y+30,buf,0xFFE080,0,1);
}
static void dead_render(void){
  render_world(0); post_fx(g.rt,0.4f,1,g.hell,0,1,0); draw_screen_blood(); blend_rect(&scr,0,0,SW,SH,0x200000,120);
  text_c(&scr,&fbg,SW/2,60,"YOU DIED",0xD01010,0x000000,4);
  stats_block(140);
  { char b[64]; snprintf(b,sizeof b,"C / SPACE  RETRY FROM CHECKPOINT %d-%d",ck_g.act+1,ck_g.level); text_c(&scr,&fmd,SW/2,SH-50,b,0xFFE080,0,1); }
  text_c(&scr,&fsm,SW/2,SH-32,"checkpoints every 4 levels - score and gear as when you reached it",0x907070,0,1);
  text_c(&scr,&fmd,SW/2,SH-18,"R  NEW RUN        ENTER  MENU",0xFFFFFF,0,1);
}
static void win_update(float dt){ g.t+=dt; part_update(dt);
  if(in.pressed[K_ENTER]){ g.loop++; g.act=0; g.sel=0; charsel_next=1; g.state=ST_CHARSEL; snd(S_ROAR,1,0,0.6f); }
  else if(in.pressed[K_ESC]) title_enter(); }
static void win_render(void){
  render_world(1); post_fx(g.rt,0,0,0.5f,0,0,0); blend_rect(&scr,0,0,SW,SH,0x000000,170);
  text_c(&scr,&fbg,SW/2,40,"YOU CLAWED YOUR WAY",0xE0D0C0,0,2); text_c(&scr,&fbg,SW/2,76,"OUT OF THE DEEP",0xD02020,0,3);
  stats_block(140);
  text_c(&scr,&fmd,SW/2,SH-40,"ENTER  DESCEND AGAIN (HARDER)",0xFFE080,0,1); text_c(&scr,&fsm,SW/2,SH-22,"ESC  MENU",0xA0A0A0,0,1);
}

/* ---------- save / load slots ---------- */
static int slot_mode=0, slot_ret=ST_TITLE, slot_sel=0, slot_confirm=-1; static float slot_note_t=0; static char slot_note[64];
static void slot_open(int save,int ret){ slot_mode=save; slot_ret=ret; slot_sel=0; slot_confirm=-1; slot_note_t=0; g.state=ST_SLOTS; }
static void slots_update(float dt){
  slot_note_t-=dt;
  if(in.pressed[K_W]||in.pressed[K_UP]){ slot_sel=(slot_sel+2)%3; slot_confirm=-1; snd(S_MENU,0.6f,0,1); }
  if(in.pressed[K_S]||in.pressed[K_DOWN]){ slot_sel=(slot_sel+1)%3; slot_confirm=-1; snd(S_MENU,0.6f,0,1); }
  int go=in.pressed[K_ENTER]||in.pressed[K_SPACE];
  for(int k=0;k<3;k++){ if(in.pressed[K_1+k]){ if(slot_sel!=k) slot_confirm=-1; slot_sel=k; go=1; }
    int y=70+k*52; if(in.mx>SW/2-150&&in.mx<SW/2+150&&in.my>=y&&in.my<y+44){ if(slot_sel!=k){ slot_sel=k; slot_confirm=-1; snd(S_MENU,0.5f,0,1);} if(in.mpress[1]) go=1; } }
  if(in.pressed[K_ESC]){ g.state=slot_ret; return; }
  if(!go) return;
  SaveHdr hd; int used=slot_info(slot_sel,&hd);
  if(slot_mode){
    if(used && slot_confirm!=slot_sel){ slot_confirm=slot_sel; snd(S_MENU,0.8f,0,0.7f); return; }
    if(save_slot(slot_sel)){ snd(S_SELECT,1,0,1); snprintf(slot_note,sizeof slot_note,"SAVED TO SLOT %d",slot_sel+1); }
    else { snd(S_EMPTY,1,0,0.6f); snprintf(slot_note,sizeof slot_note,"SAVE FAILED"); }
    slot_note_t=2; slot_confirm=-1;
  } else {
    if(!used){ snd(S_EMPTY,1,0,0.6f); snprintf(slot_note,sizeof slot_note,"SLOT %d IS EMPTY",slot_sel+1); slot_note_t=1.5f; return; }
    snd(S_SELECT,1,0,1); if(!load_slot(slot_sel)){ g.state=ST_SLOTS; snprintf(slot_note,sizeof slot_note,"COULD NOT LOAD SLOT %d",slot_sel+1); slot_note_t=2; }
  }
}
static void slots_render(void){
  if(slot_ret==ST_PAUSE) render_world(1); else render_world(0);
  blend_rect(&scr,0,0,SW,SH,0x000000,190);
  text_c(&scr,&fbg,SW/2,22,slot_mode?"SAVE GAME":"LOAD GAME",slot_mode?0x60FF80:0xFFE080,0,2);
  for(int k=0;k<3;k++){ int y=70+k*52, x=SW/2-150; int s=k==slot_sel; SaveHdr hd; int used=slot_info(k,&hd);
    blend_rect(&scr,x,y,300,44,s?0x301010:0x141010,230); rect_line(&scr,x,y,300,44,s?0xFF4040:0x504040);
    char b[96]; snprintf(b,sizeof b,"SLOT %d",k+1); text_o(&scr,&fmd,x+8,y+5,b,s?0xFFE080:0xA09080,0,1);
    if(used){ snprintf(b,sizeof b,"%s   ACT %d-%d  %s",cd[hd.ch].name,hd.act+1,hd.level,level_names[hd.act][hd.level-1]); text(&scr,&fsm,x+8,y+22,b,0xE0D0C0,1);
      time_t tt=(time_t)hd.when; struct tm*tm=localtime(&tt); char ds[32]="?"; if(tm) strftime(ds,sizeof ds,"%Y-%m-%d %H:%M",tm);
      snprintf(b,sizeof b,"SCORE %ld   %s",hd.score,ds); text(&scr,&fsm,x+8,y+32,b,0x908070,1);
      draw_player_sprite(&scr,hd.ch,x+280,y+22,PI/2,0,cd[hd.ch].w2,0,0,0,256,1.6f); }
    else text(&scr,&fsm,x+8,y+24,"- EMPTY -",0x605050,1);
    if(slot_mode && slot_confirm==k) text_c(&scr,&fsm,SW/2,y+46,"PRESS AGAIN TO OVERWRITE",0xFF6040,0,1); }
  if(slot_note_t>0) text_c(&scr,&fmd,SW/2,SH-44,slot_note,0xFFFFFF,0,1);
  text_c(&scr,&fsm,SW/2,SH-26,slot_mode?"saves your progress at the start of the current level":"you resume at the start of the saved level",0x907070,0,1);
  text_c(&scr,&fsm,SW/2,SH-14,"1/2/3 or W/S + ENTER, CLICK      ESC back",0xFFE080,0,1);
}

/* ---------- dispatch ---------- */
static void game_update(float dt){
  g.rt+=dt;
  if(in.pressed[K_M]){ g.musicoff=!g.musicoff; music_vol=g.musicoff?0:0.62f; }
  switch(g.state){
    case ST_TITLE: title_update(dt); break;
    case ST_HELP: if(in.pressed[K_ENTER]||in.pressed[K_ESC]||in.mpress[1]) g.state=ST_TITLE; part_update(dt); break;
    case ST_CHARSEL: charsel_update(dt); break;
    case ST_PLAY: play_update(dt); break;
    case ST_PAUSE: if(in.pressed[K_ESC]||in.pressed[K_P]) g.state=ST_PLAY; if(in.pressed[K_S]||in.pressed[K_F]) slot_open(1,ST_PAUSE); if(in.pressed[K_Q]) { save_hiscore(); title_enter(); } break;
    case ST_SLOTS: slots_update(dt); break;
    case ST_PERK: perk_update(dt); break;
    case ST_LOADOUT: loadout_update(dt); break;
    case ST_DEAD: dead_update(dt); break;
    case ST_WIN: win_update(dt); break;
    case ST_ACTCLEAR: actclear_update(dt); break;
  }
}
static void game_render(void){
  switch(g.state){
    case ST_TITLE: title_render(); break;
    case ST_HELP: help_render(); break;
    case ST_CHARSEL: charsel_render(); break;
    case ST_PLAY: case ST_PAUSE: {
      render_world(1);
      float lowhp=P.alive?clampf(1-P.hp/(P.maxhp*0.35f),0,1):0;
      post_fx(g.rt,clampf(g.redflash,0,1),lowhp,g.hell>0.6f?(g.hell-0.6f)*2:0,(g.slowmo>0&&P.alive)?0.6f:0,g.redflash>0.25f?2:(g.shake>8?1:0),(PMECH==2&&P.abil_t>0)?0.5f:0);
      draw_screen_blood(); hud();
      if(g.state==ST_PAUSE){ blend_rect(&scr,0,0,SW,SH,0x000000,160); text_c(&scr,&fbg,SW/2,SH/2-30,"PAUSED",0xFFFFFF,0,3); text_c(&scr,&fsm,SW/2,SH/2+20,"ESC resume     S save game     Q quit to menu",0xC0C0C0,0,1); }
      else crosshair(P.reload_t>0);
      break; }
    case ST_PERK: perk_render(); break;
    case ST_LOADOUT: loadout_render(); break;
    case ST_SLOTS: slots_render(); break;
    case ST_DEAD: dead_render(); break;
    case ST_WIN: win_render(); break;
    case ST_ACTCLEAR: actclear_render(); break;
  }
  if(g.state!=ST_PLAY){ int x=in.mx, y=in.my; fill_rect(&scr,x-1,y-1,3,3,0x000000); pset(&scr,x,y,0xFFFFFF); line(&scr,x,y,x+5,y+3,0xFFFFFF); line(&scr,x,y,x+2,y+5,0xFFFFFF); }
}
