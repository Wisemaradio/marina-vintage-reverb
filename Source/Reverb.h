// SPDX-License-Identifier: AGPL-3.0-only
#pragma once
#include <array>
#include <vector>
#include <cmath>
#include <algorithm>
#include <cstddef>
namespace marina {
constexpr float pi=3.14159265358979323846f;
struct Params { float mix=6, pre=20, decay=1.2f, size=100, diffusion=100, width=100, low=120, high=6000, mod=10, rate=1.5f; int mode=2, color=2; };
struct Delay {
 std::vector<float> data; size_t pos=0;
 void prepare(size_t n){data.assign(n,0);pos=0;}
 void clear(){std::fill(data.begin(),data.end(),0);pos=0;}
 float read(float d) const { d=std::clamp(d,1.f,float(data.size()-2)); float x=float(pos)-d; if(x<0)x+=float(data.size()); auto i=size_t(x); return data[i]+(data[(i+1)%data.size()]-data[i])*(x-float(i)); }
 void write(float v){data[pos]=v; if(++pos==data.size())pos=0;}
 float allpass(float x,float delay,float g){float z=read(delay);float y=z-g*x;write(x+g*y);return y;}
};
class Reverb {
 double sr=48000; std::array<Delay,2> pre; std::array<std::array<Delay,3>,2> ap; std::array<Delay,8> tank;
 std::array<float,8> lp{},phase{},length{},feedback{}; std::array<float,2> inLP{},outLP{};
 Params p; float alpha=0,loA=0,hiA=0,mix=0,preDelay=1,width=1,mod=0,diff=.65f, smooth=0;
 static float coeff(float hz,double fs){return 1-std::exp(-2*pi*std::min(hz,float(fs*.45))/float(fs));}
 static float zap(float x){return std::abs(x)<1e-20f?0.f:x;}
public:
 void prepare(double fs){sr=fs; for(auto& d:pre)d.prepare(size_t(sr*.26)+8);for(auto& c:ap)for(auto& d:c)d.prepare(size_t(sr*.06)+8);for(auto& d:tank)d.prepare(size_t(sr*.32)+8);smooth=coeff(12,sr);reset();set(p);mix=p.mix*.01f;preDelay=std::max(1.f,p.pre*.001f*float(sr));width=p.width*.01f;mod=p.mod*.01f;}
 void reset(){for(auto& d:pre)d.clear();for(auto& c:ap)for(auto& d:c)d.clear();for(auto& d:tank)d.clear();lp.fill(0);inLP.fill(0);outLP.fill(0);for(size_t i=0;i<8;++i)phase[i]=float(i)*.73f;}
 void set(Params v){p=v; const float ms[8]={29.7f,37.1f,41.1f,43.7f,53.1f,61.7f,71.3f,83.9f}; const float sizes[4]={.78f,.52f,1.04f,1.52f};float scale=sizes[std::clamp(p.mode,0,3)]*(.55f+1.05f*p.size*.01f);for(size_t i=0;i<8;++i){length[i]=ms[i]*scale*.001f*float(sr);feedback[i]=std::pow(0.001f,length[i]/(float(sr)*std::max(.2f,p.decay)));} float tone[3]={3800,6500,14000};alpha=coeff(std::min(p.high,tone[std::clamp(p.color,0,2)]),sr);loA=coeff(p.low,sr);hiA=coeff(p.high,sr);diff=.15f+.58f*p.diffusion*.01f;}
 void process(float& l,float& r){
  mix+=smooth*(p.mix*.01f-mix);preDelay+=smooth*(std::max(1.f,p.pre*.001f*float(sr))-preDelay);width+=smooth*(p.width*.01f-width);mod+=smooth*(p.mod*.01f-mod);
  float dry[2]={l,r}, x[2]{}; const float aps[3]={4.7f,8.3f,12.9f};
  for(size_t c=0;c<2;++c){inLP[c]=zap(inLP[c]+loA*(dry[c]-inLP[c]));float filtered=dry[c]-inLP[c];x[c]=p.pre<=.001f?filtered:pre[c].read(preDelay);pre[c].write(filtered);for(size_t k=0;k<3;++k)x[c]=ap[c][k].allpass(x[c],(aps[k]+float(c)*1.37f)*.001f*float(sr),diff);}
  std::array<float,8> v{}, h{};for(size_t i=0;i<8;++i){float target=length[i]+std::sin(phase[i])*mod*.0025f*float(sr);v[i]=tank[i].read(target);phase[i]+=2*pi*p.rate*(.83f+.047f*float(i))/float(sr);if(phase[i]>2*pi)phase[i]-=2*pi;lp[i]=zap(lp[i]+alpha*(v[i]-lp[i]));h[i]=lp[i];}
  for(size_t step=1;step<8;step*=2)for(size_t b=0;b<8;b+=2*step)for(size_t j=0;j<step;++j){float a=h[b+j],z=h[b+j+step];h[b+j]=a+z;h[b+j+step]=a-z;}
  const float sL[8]={1,1,-1,1,-1,-1,1,-1},sR[8]={1,-1,1,1,-1,1,-1,-1};float wet[2]={0,0};for(size_t i=0;i<8;++i){tank[i].write(zap(.20f*(sL[i]*x[0]+sR[i]*x[1])+.35355339f*h[i]*feedback[i]));wet[0]+=.28f*sL[i]*v[i];wet[1]+=.28f*sR[i]*v[i];}
  for(size_t c=0;c<2;++c){outLP[c]=zap(outLP[c]+hiA*(wet[c]-outLP[c]));wet[c]=outLP[c];}float mid=(wet[0]+wet[1])*.5f,side=(wet[0]-wet[1])*.5f*width;l=(1-mix)*l+mix*(mid+side);r=(1-mix)*r+mix*(mid-side);
 }
};
}
