// Spike 08: frequency and decay error of the modal recursion in float, two forms, against double.
// Form A (document): q[n+1] = a1 q[n] + a2 q[n-1]   (a1 = 2 e^{-gk} cos(wk), a2 = -e^{-2gk})
// Form B (complex rotation): z[n+1] = P z[n], P = e^{(-g + i w)k}, q = Im z / w
// Measures the free decay from an impulse for 4 s and fits frequency (zero crossings) and decay (log envelope).
#include <cmath>
#include <complex>
#include <cstdio>
#include <vector>
template <class T> static void runA(double f, double g, double fs, std::vector<double>& out){
  const double k=1/fs, w=2*M_PI*f; const T a1=(T)(2*std::exp(-g*k)*std::cos(w*k)), a2=(T)(-std::exp(-2*g*k)), b1=(T)(k/w*std::exp(-g*k)*std::sin(w*k));
  T q=0,qm=0; for(size_t n=0;n<out.size();++n){ T in = n==0? (T)(1/k):(T)0; T nq=a1*q+a2*qm+b1*in; qm=q; q=nq; out[n]=(double)q; } }
template <class T> static void runB(double f, double g, double fs, std::vector<double>& out){
  const double k=1/fs, w=2*M_PI*f; const std::complex<T> P((T)(std::exp(-g*k)*std::cos(w*k)),(T)(std::exp(-g*k)*std::sin(w*k)));
  std::complex<T> z(0,0); for(size_t n=0;n<out.size();++n){ T in = n==0? (T)(1/k):(T)0; z=P*(z+std::complex<T>(k*in,0)); out[n]=(double)(z.imag()/(T)w); } }
static void fit(const std::vector<double>& x,double fs,double& f,double& g){
  // frequency from first and last upward zero crossing; decay from peak envelope in first and last 10 %
  long first=-1,last=-1,cnt=0; for(size_t n=1;n<x.size();++n) if(x[n-1]<0&&x[n]>=0){ double t=(n-1)+(-x[n-1])/(x[n]-x[n-1]); if(first<0){first=n;} last=n; ++cnt; }
  // refine with interpolation
  auto zc=[&](long n){ return (n-1)+(-x[n-1])/(x[n]-x[n-1]); };
  f = (cnt-1)/((zc(last)-zc(first))/fs);
  size_t m=x.size()/10; double p1=0,p2=0; for(size_t n=0;n<m;++n) p1=std::max(p1,std::fabs(x[n])); for(size_t n=x.size()-m;n<x.size();++n) p2=std::max(p2,std::fabs(x[n]));
  double t1=0.05*x.size()/fs, t2=0.95*x.size()/fs; g = std::log(p1/p2)/(t2-t1);
}
int main(){
  const double fss[]={44100,96000,192000,384000}; const double fqs[]={30.87,82.41,1000};
  std::printf("%-8s %-8s %-6s %12s %12s %12s %12s\n","fs","f","form","f_err_cents","g_err_%","","");
  for(double fs:fss) for(double f:fqs){ const double g=0.8635; const size_t N=(size_t)(4*fs);
    std::vector<double> ref(N),a(N),b(N); runA<double>(f,g,fs,ref); runA<float>(f,g,fs,a); runB<float>(f,g,fs,b);
    double fr,gr,fa,ga,fb,gb; fit(ref,fs,fr,gr); fit(a,fs,fa,ga); fit(b,fs,fb,gb);
    std::printf("%-8.0f %-8.2f %-6s %12.4f %12.3f\n",fs,f,"A-flt",1200*std::log2(fa/fr),100*(ga-gr)/gr);
    std::printf("%-8.0f %-8.2f %-6s %12.4f %12.3f\n",fs,f,"B-flt",1200*std::log2(fb/fr),100*(gb-gr)/gr);
  }
}
