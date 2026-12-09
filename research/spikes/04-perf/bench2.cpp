// Spike 04b: corrected benchmark (R5 review found bench.cpp's synthetic coefficients unstable from mode 5, so it
// timed NaN arithmetic). Real modal coefficients for every default string (D-011, D-012, D-015), complex-rotation
// float state (D-012), two polarisations, Kirchhoff-Carrier, three readouts, one drive force; flush-to-zero on.
// Prints the real-time fraction of the string core for guitar6 / bass4 / bass5 at internal 96 kHz and 192 kHz.
#include <chrono>
#include <cmath>
#include <cstdio>
#include <vector>
#if defined(__x86_64__)
#include <xmmintrin.h>
#include <pmmintrin.h>
#endif
struct Spec { double f, mu, ei; };
static const Spec G[] = {{82.41,6.825e-3,5.33e-4},{110.0,4.279e-3,3.33e-4},{146.83,2.263e-3,1.95e-4},{196.0,1.143e-3,3.53e-4},{246.94,0.669e-3,1.21e-4},{329.63,0.396e-3,4.23e-5}};
static const Spec B[] = {{30.87,57.89e-3,4.43e-3},{41.2,32.06e-3,2.60e-3},{55.0,20.70e-3,1.40e-3},{73.42,14.19e-3,8.53e-4},{98.0,6.64e-3,3.82e-4}};
struct Str { int n; std::vector<float> pr,pi,zr0,zi0,zr1,zi1,invwd,lam,wa,ws,wp; float kc,fs_,k; };
static Str make(const Spec& s,double L,double fs){
  Str S; const double T=s.mu*std::pow(2*L*s.f,2), k=1/fs; const double f0=std::sqrt(T/s.mu)/(2*L); const int h=std::max(2,(int)std::lround(2000/f0));
  const double b1=M_PI/L, bh=h*M_PI/L, g1=3*std::log(10.)/8, gh=3*std::log(10.)/1; const double s1=(gh-g1)/(bh*bh-b1*b1), s0=g1-s1*b1*b1;
  for(int p=1;;++p){ double lam=std::pow(p*M_PI/L,2), w=std::sqrt(T/s.mu*lam+s.ei/s.mu*lam*lam); if(w/(2*M_PI)>=std::min(10000.,0.45*fs)) break; double g=s0+s1*lam; if(g>=w) break;
    double wd=std::sqrt(w*w-g*g), e=std::exp(-g*k); S.pr.push_back(e*std::cos(wd*k)); S.pi.push_back(e*std::sin(wd*k)); S.invwd.push_back(1/wd); S.lam.push_back(lam);
    S.wa.push_back(std::sin(p*M_PI*0.19/L)); S.ws.push_back(std::sin(p*M_PI*0.21/L)); S.wp.push_back(std::sin(p*M_PI*0.16/L)); }
  S.n=S.pr.size(); S.zr0.assign(S.n,0); S.zi0.assign(S.n,1e-7f); S.zr1.assign(S.n,0); S.zi1.assign(S.n,0); S.kc=1e3f; S.fs_=2/(s.mu*L); S.k=k; return S; }
static float step(Str& s,float f){ const int n=s.n; float S=0; for(int i=0;i<n;++i){ float qz=s.zi0[i]*s.invwd[i], qy=s.zi1[i]*s.invwd[i]; S+=s.lam[i]*(qz*qz+qy*qy);} 
  float us=0,ua=0,up=0,uy=0; const float kS=s.kc*S;
  for(int i=0;i<n;++i){ float qz=s.zi0[i]*s.invwd[i], qy=s.zi1[i]*s.invwd[i];
    float uz_in=s.k*(s.fs_*f*s.wa[i]-kS*s.lam[i]*qz), uy_in=-s.k*kS*s.lam[i]*qy;
    float ar=s.zr0[i], ai=s.zi0[i]+uz_in; s.zr0[i]=s.pr[i]*ar-s.pi[i]*ai; s.zi0[i]=s.pr[i]*ai+s.pi[i]*ar;
    float br=s.zr1[i], bi=s.zi1[i]+uy_in; s.zr1[i]=s.pr[i]*br-s.pi[i]*bi; s.zi1[i]=s.pr[i]*bi+s.pi[i]*br;
    float nz=s.zi0[i]*s.invwd[i]; us+=nz*s.ws[i]; ua+=nz*s.wa[i]; up+=nz*s.wp[i]; uy+=s.zi1[i]*s.invwd[i]*s.wp[i]; }
  return us+ua+up+uy; }
int main(){
#if defined(__x86_64__)
  _MM_SET_FLUSH_ZERO_MODE(_MM_FLUSH_ZERO_ON); _MM_SET_DENORMALS_ZERO_MODE(_MM_DENORMALS_ZERO_ON);
#endif
  struct C{const char*nm; const Spec*sp; int ns; double L;}; C cs[]={{"guitar6",G,6,0.6477},{"bass4",B+1,4,0.8636},{"bass5",B,5,0.8636}};
  for(double fs: {96000.0,192000.0}) for(auto&c:cs){ std::vector<Str> ss; int modes=0; for(int i=0;i<c.ns;++i){ ss.push_back(make(c.sp[i],c.L,fs)); modes+=ss.back().n; }
    volatile float sink=0; const long N=(long)(fs*3); auto t0=std::chrono::steady_clock::now();
    for(long k=0;k<N;++k){ float a=0; for(auto&s:ss) a+=step(s,1e-4f*std::sin(0.01f*k)); sink+=a; }
    double el=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();
    std::printf("fs_int=%.0f %-8s modes=%4d realtime_fraction=%.4f finite=%d\n",fs,c.nm,modes,el/3.0,(int)std::isfinite((float)sink)); }
}
