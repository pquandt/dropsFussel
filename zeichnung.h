#pragma once
#include <QPainter>
#include <QPainterPath>
#include <algorithm>
#include <array>
#include "gang.h"
#include <cmath>

struct Pose {
    double x, phase=0, nap=0, paw=0, hop=0;
    int dir=1;
    bool walks=false;
    // Alle 0..1
    double stretch=0, yawn=0, lick=0, ears=0, soft=0, crouch=0;
    double sit=0, curl=0, arch=0, sniff=0, roll=0;
    double scratch=0, washFace=0; // nur zusammen mit sit
    // -1..1, gaze>0 blickt in Laufrichtung
    double tilt=0, gaze=0;
};

inline void cat(QPainter &p, Pose a, bool fussel, double t) {
    p.save();
    p.translate(a.x,96.);
    p.scale(a.dir,1);
    const QColor ink("#201d29"), fur(fussel?"#3a3744":"#a69889"), light(fussel?"#4b4757":"#bdae9b"),
                 shade(fussel?"#2c2934":"#8d7f73"), stripe(fussel?"#26232e":"#554a48"),
                 cream("#fff3dc"), pink("#c58381"), tongueC("#e8959a");
    auto mix=[](double u,double v,double k){return u+(v-u)*k;};
    auto line=[&](QColor c,double w){p.setPen(QPen(c,w,Qt::SolidLine,Qt::RoundCap,Qt::RoundJoin));};
    auto oval=[&](double x,double y,double w,double h,QColor c){p.setBrush(c);p.drawEllipse(QPointF(x,y),w,h);};
    auto stroke=[&](const QPainterPath &path,QColor c,double w){
        p.setBrush(Qt::NoBrush);line(ink,w+2.8);p.drawPath(path);line(c,w);p.drawPath(path);
    };

    const double n=a.nap, st=a.stretch, cr=a.crouch, s=sin(t*(fussel?3:1.75));
    const double air=std::clamp(a.hop/18,0.,1.);
    p.setPen(Qt::NoPen);oval(2*st,0,(35+5*st)*(1-.25*air),3*(1-.25*air),QColor(25,15,32,55));
    p.translate(0,-a.hop+24*a.roll*(1-a.roll)); // beim Rollen Bodenkontakt halten

    // Hüfte und Schulter bewegen sich getrennt
    const double base=-26+12*n+(a.walks?1.5*cos(2*a.phase):.65*s);
    double yh=base-2*st+5*cr, y=base+11*st+8*cr+5*a.sniff;
    double hx=-19+1.3*cr*sin(t*11), sx=16;

    // Jede Grundhaltung hat dieselben 16 Rumpf- und 4 Schwanzpunkte und lässt sich so überblenden
    const double w=1-n, br=.7*s;
    std::array<QPointF,16> b{{{hx-12,yh+1},{hx-12,yh-12-w},{hx+3,yh-15-w},{0,(y+yh)/2-12.5-2*n-2*cr},
        {13,y-11.5},{31,y-14},{31,y},{31,y+12},{20,y+14},{8,(y*2+yh)/3+12.5},
        {-4,(y+yh)/2+11.5},{-12,yh+14},{hx,yh+13.5},{hx-9,yh+13},{hx-12,yh+8},{hx-12,yh+1}}};
    std::array<QPointF,4> q{{{hx-3,yh},{hx-33,yh+10},{mix(-32,-46,cr),-69+63*n+40*cr-4*st},
        {-51+6*s*(1-.5*n),-58+54*n+34*cr+5*s*(1-n)-8*st*(1-n)}}};
    double kx=23+4*n+5*st+3*cr+8*a.sniff, ky=y-14+8*n+3*st+4*cr;
    ky=mix(ky,-14+.7*sin(t*13),a.sniff);
    auto blend=[&](double k,const std::array<QPointF,16> &bb,const std::array<QPointF,4> &qq,
                   double hip,double hipY,double sho,double shoY,double headX,double headY){
        if(k<=0)return;
        for(int i=0;i<16;i++)b[i]+=(bb[i]-b[i])*k;
        for(int i=0;i<4;i++)q[i]+=(qq[i]-q[i])*k;
        hx=mix(hx,hip,k);yh=mix(yh,hipY,k);sx=mix(sx,sho,k);y=mix(y,shoY,k);kx=mix(kx,headX,k);ky=mix(ky,headY,k);
    };
    blend(a.sit,{{{-25,-10},{-26,-22},{-18,-31},{-6,-38-br},{3,-43-br},{20,-42-br},{20.5,-28},{21,-18},{18,-8},{13,-6},
        {8,-2},{-6,-2},{-13,-2},{-21,-2},{-25,-4},{-25,-10}}},
        {{{-21,-7},{-41,0},{-53+2*s,-9},{-46+4*s,-25+2*s}}},-14,-13,11,-27-br,13,-48-br);
    blend(a.curl,{{{-30,-12},{-30,-25-br},{-14,-31-br},{0,-30.5-br},{16,-30-br},{31,-23},{31,-12},{31,-4},{22,-1},{10,-1},
        {4,-1},{-6,-1},{-12,-1},{-23,-1},{-30,-4},{-30,-12}}},
        {{{-25,-11},{-25,0},{-6,-2},{7,-5}}},-12,-10,12,-11,17,-15-.5*br);
    blend(a.arch,{{{-24,-26},{-25,-42},{-13,-54-br},{1,-53-br},{14,-52-br},{26,-40},{26,-28},{26,-19},{20,-17},{14,-19},
        {7,-28},{-4,-28},{-9,-19},{-15,-14},{-23,-17},{-24,-26}}},
        {{{-20,-34},{-35,-36},{-30,-58},{-37+2*s,-74}}},-15,-24,15,-26,27,-37);
    const double kick=sin(t*6);
    blend(a.roll,{{{-31,-11},{-31,-20},{-18,-25},{-4,-24},{8,-23},{27,-27},{28,-14},{28,-4},{20,-1},{9,-1},
        {3,-1},{-6,-1},{-13,-1},{-24,-1},{-31,-3},{-31,-11}}},
        {{{-26,-8},{-38,0},{-50,-1},{-55,-13+4*kick}}},-15,-13,10,-14,26,-20);
    kx+=1.5*a.lick;ky+=3*a.lick-2*a.yawn+1.5*a.washFace+2*a.scratch;kx+=2*a.scratch;

    QPainterPath body(b[0]);
    for(int i=1;i<16;i+=3)body.cubicTo(b[i],b[i+1],b[i+2]);
    QPainterPath outside;outside.addRect(-120,-160,240,200);outside=outside.subtracted(body);

    auto drawTail=[&]{
        QPainterPath tail(q[0]);tail.cubicTo(q[1],q[2],q[3]);
        const double tw=7.6+3.6*a.arch;
        stroke(tail,fur,tw);
        if(fussel)return;
        p.setPen(QPen(stripe,tw,Qt::SolidLine,Qt::FlatCap));
        for(double k:{.46,.62,.78}) p.drawLine(tail.pointAtPercent(k-.028),tail.pointAtPercent(k+.028));
        QPainterPath tip(tail.pointAtPercent(.91));
        for(double k:{.94,.97,1.}) tip.lineTo(tail.pointAtPercent(k));
        line(stripe,tw);p.setBrush(Qt::NoBrush);p.drawPath(tip);
    };
    drawTail();

    const double licking=.5+.5*sin(t*7);

    auto leg=[&](int i){
        const bool front=i>=2, farSide=i%2;
        const QColor c=farSide?shade:fur;
        const double h=a.phase+(farSide?M_PI:0)+(front?1.95:0);
        const double reach=i==2?a.paw:0, lk=i==2?a.lick:0, r=front?y:yh;
        const double wash=i==2?a.washFace:0, scr=i==0?a.scratch:0, up=std::max({lk,wash,scr,a.roll,reach});
        const double x=(front?sx:hx+2)+(farSide?5:-2);
        const Pfote punkt=a.walks?pfote(h,fussel):Pfote{};
        double foot=x+2+punkt.vor+17*reach+(front?17*st+7*n+4*cr:-3*st+3*cr);
        double fy=-5-punkt.hoch-18*reach;
        double ex=x+(front?-3:-6)+8*st*front, ey=(fy+r)/2+1;
        if(air>0&&!a.walks){foot+=(front?6:-5)*air;}
        foot=mix(foot,kx+3,lk);fy=mix(fy,ky+13-2.5*licking,lk);
        ex=mix(ex,kx+13,lk);ey=mix(ey,y+15,lk);
        auto pull=[&](double k,double tx,double ty,double cx,double cy){
            foot=mix(foot,tx,k);fy=mix(fy,ty,k);ex=mix(ex,cx,k);ey=mix(ey,cy,k);
        };
        pull(a.sit*(1-up),front?(farSide?20:13):(farSide?4:-1),-5,front?x:-20,front?-14:-3);
        pull(a.curl,front?14:-6,-6,x,-8);
        pull(a.arch,front?(farSide?19:11):(farSide?-7:-15),-5,x+(front?2:-4),-14);
        const double wig=2.5*sin(t*6+i*1.7);
        pull(a.roll,(front?(farSide?18:7):(farSide?-8:-20))+wig,(front?-37:-33)+(farSide?-2:1)+.6*wig,x+(front?5:-5),-25);
        pull(wash,kx+8+1.5*sin(t*5),ky+1+6*sin(t*5),kx+21,y+6);
        const double rub=sin(t*24);
        pull(scr,kx-17+1.5*rub,ky-5+4*rub,-31,-31);
        const double ry=std::min(r+4*(1-a.roll),-7.);
        QPainterPath path({x,ry});path.quadTo(ex,ey,foot,fy);
        const double lw=front?7.6:8.2;
        if(farSide)stroke(path,c,lw);
        else{
            // Im Rumpf blendet der Umriss einer gehobenen Pfote aus, außen bleibt er erhalten
            const double keep=p.opacity(), fade=(i==2&&lk+wash>0)||scr>0?0:std::max(reach,a.roll);
            p.setBrush(Qt::NoBrush);line(ink,lw+2.8);
            p.setOpacity(keep*(1-std::clamp(fade*1.5,0.,1.)));p.drawPath(path);p.setOpacity(keep);
            if(fade>0){p.save();p.setClipPath(outside,Qt::IntersectClip);p.drawPath(path);p.restore();}
            line(c,lw);p.drawPath(path);
        }
        if(!farSide){
            // Schulter und Schenkel gehen ohne harte Kante in den Körper über
            p.setPen(Qt::NoPen);
            p.setBrush(c);p.drawEllipse(QPointF(x,ry-1),front?6.6:8.2,6.6);
            if(!fussel&&up<.5){
                line(stripe,1.8);
                const QPointF m=path.pointAtPercent(.55);p.drawLine(m+QPointF(-2.6,-.6),m+QPointF(2,.4));
            }
        }
        line(ink,1.4);
        p.save();p.translate(foot+1.2,fy+.4);p.rotate(-35*reach-65*lk-70*wash-100*scr-90*a.roll);
        oval(0,0,5.4,3.7,c);
        line(ink,.8);p.drawLine(QPointF(1.4,1),QPointF(1.7,2.9));p.drawLine(QPointF(3.5,.4),QPointF(3.9,2));
        p.restore();
    };
    leg(1);leg(3);

    line(ink,1.7);p.setBrush(fur);p.drawPath(body);
    p.save();p.setClipPath(body,Qt::IntersectClip);p.setBrush(Qt::NoBrush);
    QPainterPath back(b[0]),belly(b[6]);
    back.cubicTo(b[1],b[2],b[3]);back.cubicTo(b[4],b[5],b[6]);
    for(int i=7;i<13;i+=3)belly.cubicTo(b[i],b[i+1],b[i+2]);
    line(light,11);p.drawPath(back);
    line(shade,6);p.drawPath(belly);
    if(a.roll>0){
        // Heller Bauch zeigt nach oben
        p.setOpacity(a.roll);p.setPen(Qt::NoPen);oval(-3,-19,21,6.5,fussel?light:QColor("#d6c8b4"));p.setOpacity(1);
    }
    if(!fussel){
        p.setPen(Qt::NoPen);p.setBrush(stripe);p.setOpacity(1-a.roll);
        for(int i=0;i<6;i++){
            // Streifen folgen der Rückenlinie in jeder Haltung
            const double k=.2+.115*i, g=back.angleAtPercent(k)*M_PI/180, len=i%2?10:13.5;
            const QPointF o=back.pointAtPercent(k), u(cos(g),-sin(g)), v(-u.y(),u.x());
            QPainterPath mark(o-u*2.3-v);mark.quadTo(o-u*2+v*len*.6,o+u*.6+v*len);
            mark.quadTo(o+u*2+v*len*.5,o+u*2.3-v);mark.closeSubpath();p.drawPath(mark);
        }
        p.setOpacity(1);
    }
    p.restore();
    p.setBrush(Qt::NoBrush);line(ink,1.7);p.drawPath(body);

    const double legs=1-std::clamp((a.curl-.7)/.17,0.,1.);
    const bool pawFront=a.lick>.02||a.washFace>.02, hindFront=a.scratch>.02;
    p.setOpacity(legs);
    if(!hindFront) leg(0);
    if(!pawFront&&legs>0) leg(2);
    p.setOpacity(1);
    if(a.sit>0){
        // Runder Schenkel im Sitzen
        p.setOpacity(a.sit);
        QPainterPath thigh;thigh.moveTo(-20,-3.5);thigh.cubicTo(-25,-17,-9,-24,-3,-14);thigh.quadTo(0,-9,-3,-6);
        p.setPen(Qt::NoPen);p.setBrush(fur);p.drawPath(thigh);
        line(ink,1.4);p.setBrush(Qt::NoBrush);
        QPainterPath arc;arc.moveTo(-14.5,-18.6);arc.cubicTo(-9,-20,-5,-17.5,-3,-14);arc.quadTo(-.6,-10,-2.4,-8);p.drawPath(arc);
        if(!fussel){line(stripe,1.8);p.drawLine(QPointF(-17,-13),QPointF(-11,-14.5));p.drawLine(QPointF(-17,-9),QPointF(-11,-10));}
        p.setOpacity(1);
    }
    if(fussel&&a.curl+a.roll<1){
        // Kleines Lätzchen, schaut nur knapp unter dem Kinn hervor
        const double keep=p.opacity();p.setOpacity(1-std::clamp(a.curl+a.roll,0.,1.));
        const double bx=21;QPainterPath bib({bx,y-5});bib.lineTo(29.5,y-5);bib.quadTo(30,y+1,27.5,y+3.2);
        bib.lineTo(26.4,y+2.2);bib.lineTo(24.8,y+5.4);bib.lineTo(23.3,y+2.4);bib.lineTo(21.8,y+3.4);
        bib.quadTo(20.6,y,bx,y-5);
        const QPointF off(-9.5*a.sit-3*a.arch,-3*a.sit);
        p.save();p.setClipPath(body,Qt::IntersectClip);p.fillPath(bib.translated(off),cream);p.restore();p.setOpacity(keep);
    }

    if(a.curl>.75){p.setOpacity(std::clamp((a.curl-.75)/.17,0.,1.));drawTail();p.setOpacity(1);}

    p.save();
    p.translate(kx,ky);
    p.rotate((fussel?3:1)*s*(1-.6*n)+9*a.paw+7*n+15*a.tilt-9*a.yawn+7*a.lick+4*st
        +10*a.curl+12*a.sniff+(74+5*kick)*a.roll-13*a.scratch+(8+3*sin(t*5))*a.washFace);
    const double e=std::max(a.ears,.55*a.arch), jaw=4*a.yawn;
    for(int d:{-1,1}){
        p.save();p.scale(d,1);
        const double twitch=d==1&&fmod(t+(fussel?2.1:0),6.3)<.22?1.6:0;
        const QPointF tip(mix(15.5,26,e)+twitch,mix(-24.5,-10,e)+twitch), in(mix(4.5,8,e),-11), out(18,mix(-4,-1,e));
        QPainterPath ear(in);ear.quadTo(QPointF(mix(9,17,e),mix(-19,-14,e)),tip);
        ear.quadTo(QPointF(mix(19.5,25,e),mix(-18,-5,e)),out);ear.closeSubpath();
        line(ink,1.7);p.setBrush(fur);p.drawPath(ear);
        const QPointF mid=(in+out+tip)/3;
        QPainterPath inner(mid+(in-mid)*.52);inner.lineTo(mid+(tip-mid)*.68);inner.lineTo(mid+(out-mid)*.52);inner.closeSubpath();
        p.fillPath(inner,pink);
        p.restore();
    }
    QPainterPath head({0,-14});
    head.cubicTo(11,-14,18.5,-9,19,-1);head.lineTo(21,3.2);head.lineTo(18.5,4.2);
    head.cubicTo(16.5,10.5,8,13+jaw,0,13+jaw);
    head.cubicTo(-8,13+jaw,-16.5,10.5,-18.5,4.2);head.lineTo(-21,3.2);head.lineTo(-19,-1);
    head.cubicTo(-18.5,-9,-11,-14,0,-14);
    line(ink,1.7);p.setBrush(fur);p.drawPath(head);
    p.setPen(Qt::NoPen);oval(0,-9.5,9,2.6,light);

    const bool blink=fmod(t+(fussel?1:0),4.7)<.18;
    const double closed=std::clamp(std::max({a.soft,blink?1.:0.,(n-.3)/.5,a.yawn*1.05,a.lick*.6,(a.curl-.2)/.6,a.washFace*1.05,a.scratch*.7}),0.,1.);
    const double open=1-closed, happy=std::max(a.soft,a.yawn);
    for(int d:{-1,1}){
        p.save();p.scale(d,1);
        if(!fussel){
            line(stripe,2.2);
            p.drawLine(QPointF(2.6,-12.3),QPointF(1.2,-7.6));p.drawLine(QPointF(7,-11.4),QPointF(5,-7.8));
            p.drawLine(QPointF(17.2,.4),QPointF(13.6,2.2));p.drawLine(QPointF(16.4,5.4),QPointF(13,5.4));
        }
        if(open<.22){
            // soft: zufriedener Bogen nach oben, Schlaf: Bogen nach unten
            const double bow=mix(2.2,-3.2,happy);
            QPainterPath lid({4,-.6});lid.quadTo(8,-.6+bow*1.4,12,-.6);
            p.setBrush(Qt::NoBrush);line(fussel?QColor("#8d879b"):ink,1.5);p.drawPath(lid);
        }else{
            const double rh=(fussel?5:3.7)*open;
            QPainterPath eye;eye.addEllipse(QPointF(8,-1),4.6,rh);
            p.setPen(Qt::NoPen);p.fillPath(eye,QColor(fussel?"#b5d877":"#d4c175"));
            p.save();p.setClipPath(eye,Qt::IntersectClip);
            const double px=8+1.9*a.gaze*d;
            oval(px,-1,fussel?2.8:2.4,fussel?4.5:3.4,ink);
            oval(px-1*d,-2.6,1.05,1.05,Qt::white);
            p.restore();
            line(ink,1.4);p.setBrush(Qt::NoBrush);p.drawPath(eye);
        }
        if(!fussel){
            // Drops bleibt mürrisch, solange er nicht entspannt
            const double relax=std::max({happy,n,a.curl,a.roll,a.washFace});
            line(stripe,1.9);p.drawLine(QPointF(3.2,mix(-2.6,-5.2,relax)),QPointF(12.8,mix(-5.4,-6,relax)));
        }
        p.restore();
    }

    if(a.yawn>.05){
        const double m=a.yawn;
        QPainterPath mouth;mouth.addEllipse(QPointF(0,8+1.5*m),2.5+2.4*m,4.6*m);
        line(ink,1.2);p.setBrush(QColor("#6b2f3c"));p.drawPath(mouth);
        p.save();p.setClipPath(mouth,Qt::IntersectClip);p.setPen(Qt::NoPen);
        oval(0,8+5*m,3.4,2.8*m,tongueC);p.restore();
    }
    p.setPen(Qt::NoPen);
    const double up=1.3*a.yawn;
    for(int d:{-1,1}) oval(3*d,6.2-up,4.8,3.4-.9*a.yawn,fussel?light:cream);
    if(a.yawn>.45){
        p.setBrush(Qt::white);
        for(int d:{-1,1})p.drawPolygon(QPolygonF{{1.7*d,7.4-up},{3.3*d,7.4-up},{2.5*d,10-up}});
    }
    if(a.lick>.3&&a.yawn<.1){line(ink,.7);oval(1,9.4+1.2*licking,1.9,1.4+1.5*licking,tongueC);}
    for(int d:{-1,1}){
        line(ink,1);p.setBrush(Qt::NoBrush);
        QPainterPath lip({0,6.4-up});lip.quadTo(.6*d,8.8-up,3.4*d,8.3-up);p.drawPath(lip);
        line(QColor(255,244,226,170),.7);
        p.drawLine(QPointF(9*d,5.6),QPointF((24-9*a.roll)*d,3.4+4*e));p.drawLine(QPointF(9*d,7),QPointF((23.5-9*a.roll)*d,8.6+3*e));
    }
    line(ink,.9);p.setBrush(QColor(fussel?"#17151d":"#cc8379"));
    QPainterPath nose({-2.4,3.8-up});nose.quadTo(0,3-up,2.4,3.8-up);nose.quadTo(1.6,6-up,0,6.5-up);nose.quadTo(-1.6,6-up,-2.4,3.8-up);
    p.drawPath(nose);
    p.restore();

    p.setOpacity(legs);
    if(hindFront) leg(0);
    if(pawFront) leg(2);
    p.setOpacity(1);
    p.restore();
}
