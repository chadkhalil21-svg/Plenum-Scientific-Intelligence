// Generic public-domain-style integer matrix benchmark; synthetic data only.
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>
using I=std::int32_t;
using V=std::vector<I>;
static uint32_t rng=0x12345678u;
static I sample(){rng=rng*1664525u+1013904223u;return I((rng>>24)%31)-15;}
static double elapsed(std::chrono::steady_clock::time_point a){return std::chrono::duration<double>(std::chrono::steady_clock::now()-a).count();}
int main(){
  for(int n:{95,193,385}){
    V a(n*n),b(n*n),reference(n*n),out(n*n);
    for(auto& x:a)x=sample();for(auto& x:b)x=sample();
    auto start=std::chrono::steady_clock::now();
    for(int i=0;i<n;++i)for(int j=0;j<n;++j){
      int64_t s=0;for(int k=0;k<n;++k)s+=int64_t(a[i*n+k])*b[k*n+j];
      reference[i*n+j]=I(s);
    }
    double ref_seconds=elapsed(start);
    for(int tile:{16,32,64}){
      std::fill(out.begin(),out.end(),0);start=std::chrono::steady_clock::now();
      for(int ii=0;ii<n;ii+=tile)for(int kk=0;kk<n;kk+=tile)for(int jj=0;jj<n;jj+=tile)
        for(int i=ii;i<std::min(ii+tile,n);++i)for(int k=kk;k<std::min(kk+tile,n);++k)
          for(int j=jj;j<std::min(jj+tile,n);++j)out[i*n+j]+=a[i*n+k]*b[k*n+j];
      double seconds=elapsed(start);
      if(out!=reference)throw std::runtime_error("exact result mismatch");
      uint64_t digest=14695981039346656037ull;
      for(I v:out){digest^=uint32_t(v);digest*=1099511628211ull;}
      std::cout<<"{\"n\":"<<n<<",\"tile\":"<<tile<<",\"exact_words\":"<<n*n
       <<",\"mismatches\":0,\"arithmetic_ops\":"<<2ull*n*n*n<<",\"reference_seconds\":"<<ref_seconds
       <<",\"blocked_seconds\":"<<seconds<<",\"result_checksum\":\""<<std::hex<<digest<<std::dec<<"\"}\n";
    }
  }
}
