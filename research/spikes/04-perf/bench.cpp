// Spike 04: cost of the modal string core (2 polarisations, Kirchhoff-Carrier, three readouts, one force input)
// for the default instruments at an internal rate of 96 kHz. Prints the fraction of real time used.
#include <chrono>
#include <cmath>
#include <cstdio>
#include <vector>
struct Str { int n; std::vector<float> a1,a2,b1,lam,wa,ws,wp,qz,qzm,qy,qym; float kc,fsc; };
static Str make(int n){ Str s; s.n=n; auto f=[&](std::vector<float>&v,float base){v.resize(n); for(int i=0;i<n;++i) v[i]=base+1e-3f*i;};
 f(s.a1,1.99f); f(s.a2,-0.9999f); f(s.b1,1e-9f); f(s.lam,10.f); f(s.wa,0.5f); f(s.ws,0.4f); f(s.wp,0.3f);
 s.qz.assign(n,1e-6f); s.qzm.assign(n,1e-6f); s.qy.assign(n,0.f); s.qym.assign(n,0.f); s.kc=1e3f; s.fsc=300.f; return s; }
static float step(Str& s, float force){
  const int n=s.n; float S=0, us=0, ua=0, up=0, uy=0;
  for(int i=0;i<n;++i){ S+=s.lam[i]*(s.qz[i]*s.qz[i]+s.qy[i]*s.qy[i]); }
  const float kcS=s.kc*S, fz=s.fsc*force;
  for(int i=0;i<n;++i){
    const float kci=kcS*s.lam[i];
    const float nz=s.a1[i]*s.qz[i]+s.a2[i]*s.qzm[i]+s.b1[i]*(fz*s.wa[i]-kci*s.qz[i]);
    const float ny=s.a1[i]*s.qy[i]+s.a2[i]*s.qym[i]+s.b1[i]*(-kci*s.qy[i]);
    s.qzm[i]=s.qz[i]; s.qz[i]=nz; s.qym[i]=s.qy[i]; s.qy[i]=ny;
    us+=nz*s.ws[i]; ua+=nz*s.wa[i]; up+=nz*s.wp[i]; uy+=ny*s.wp[i];
  }
  return us+ua+up+uy;
}
int main(int argc,char**argv){
  const double fs=96000.0, secs=4.0;
  struct Case{const char*name; std::vector<int> modes;};
  Case cases[]={{"guitar6",{83,74,61,45,39,30}},{"bass5",{125,120,117,108,92}},{"bass4",{120,117,108,92}}};
  for(auto& c:cases){
    std::vector<Str> ss; for(int n:c.modes) ss.push_back(make(n));
    volatile float sink=0; const long N=(long)(fs*secs);
    auto t0=std::chrono::steady_clock::now();
    for(long k=0;k<N;++k){ float acc=0; for(auto& s:ss) acc+=step(s, 1e-4f*std::sin(0.01f*k)); sink+=acc; }
    double el=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();
    std::printf("%-8s strings=%zu modes=%d  realtime_fraction=%.4f\n", c.name, ss.size(), [&]{int t=0;for(int n:c.modes)t+=n;return t;}(), el/secs);
  }
}
