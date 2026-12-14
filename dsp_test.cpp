#include "../Source/Reverb.h"
#include <iostream>
#include <cmath>
#include <cstdlib>
int main(){for(double sr:{44100.,48000.,96000.}){marina::Reverb r;marina::Params p;p.mix=100;r.set(p);r.prepare(sr);double early=0,late=0,max=0;for(int i=0;i<int(sr*3);++i){float l=i==0?1.f:0.f,z=0;r.process(l,z);if(!std::isfinite(l)||!std::isfinite(z))return 1;double e=l*l+z*z;if(i>sr*.05&&i<sr*.8)early+=e;if(i>sr*2)late+=e;max=std::max(max,double(std::max(std::abs(l),std::abs(z))));}if(early<=1e-8||late>=early*.001||max>2)return 2; std::cout<<sr<<" Hz impulse OK early="<<early<<" late="<<late<<" peak="<<max<<"\n";}
 marina::Reverb r;marina::Params p;p.mix=100;r.set(p);r.prepare(48000);double min=1e9,max=0;for(int s=0;s<120;++s){double e=0;for(int i=0;i<48000;++i){int t=s*48000+i;float l=.1f*std::sin(t*2*marina::pi*317/48000),z=.09f*std::sin(t*2*marina::pi*479/48000);r.process(l,z);if(!std::isfinite(l)||!std::isfinite(z))return 3;e+=l*l+z*z;}if(s>5){min=std::min(min,e);max=std::max(max,e);}}std::cout<<"120-second continuous wet signal min/max="<<min/max<<"\n";if(min/max<.2)return 4;return 0;}
