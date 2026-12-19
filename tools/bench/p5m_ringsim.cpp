// P5M: offline check of the native audio ring under bursty arrival (18-19/12).
// Build: c++ -std=c++17 -O2 -DRING='"../../gui/include/macAudioRing.h"' p5m_ringsim.cpp -o /tmp/ringsim
// Run: /tmp/ringsim <producer clock ratio> <burst ms>, e.g. /tmp/ringsim 1.0002 50
#ifndef RING
#define RING "../../gui/include/macAudioRing.h"
#endif
#include RING
#include "../../gui/include/macAudioReserve.h"
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <cstdio>
#include <random>
#include <queue>
// Independent integer clock: 10 minutes, 10 ms callbacks and 50 ms bursts.
// Start with 30 ms in reserve. At +200 ppm the producer adds 5760 frames.
static bool check(int ppm) {
  MacAudioRing ring;
  ring.enablePriming(true); ring.reset(24000,1);
  ring.setTarget(1920); ring.setTrimSlack(960);
  int16_t pcm[2880]{};
  float out[480], *planes[]={out};
  if(!ring.push(pcm,1440)) return false;
  int64_t produced=1440, consumed=0;
  size_t peak=0;
  for(int64_t tick=0;tick<60000;++tick) {
    if(tick%5==0) {
      const auto total=1440+((tick+5)*(1000000+ppm)/1000000)*480;
      if(!ring.push(pcm,total-produced)) return false;
      produced=total;
      peak=std::max(peak,ring.queued());
    }
    consumed+=ring.pop(planes,480);
    if(produced-consumed!=int64_t(ring.queued()+ring.trimmedFrames())) return false;
  }
  const auto cuts=ring.trimmedFrames(), dry=ring.underruns();
  std::printf("%+d ppm: peak %zu, trimmed %llu frames, dry %llu\n",
              ppm,peak,(unsigned long long)cuts,(unsigned long long)dry);
  if(peak>4800) return false;
  if(ppm<0) return !cuts && dry>=1 && dry<=12 && consumed>=28800000-5760;
  return !dry && consumed==28800000 && (ppm ? cuts>=5280 && cuts<=5760 : !cuts);
}

int main(int argc,char**argv){
  if(argc==2 && !std::strcmp(argv[1],"--test"))
    return check(0) && check(200) && check(-200) ? 0 : 1;
  double drift=argc>1?atof(argv[1]):1.0; int burst=argc>2?atoi(argv[2]):40;
  const int rate=48000; MacAudioRing ring; ring.enablePriming(true); ring.reset(rate/2,2);
  ring.setTrimSlack(rate/50); ring.setFadeFrames(rate/1000); double target=40; ring.setTarget(rate*40/1000);
  std::mt19937 g(7); std::uniform_real_distribution<double> j(0,15);
  std::vector<int16_t> pkt(480*2,1000); std::vector<float> L(512),R(512); float*pl[2]={L.data(),R.data()};
  // packet k is produced at k*10ms/drift; it arrives at the next burst boundary plus jitter
  double next_cb=0, last=-1, raised=-1001, window=0, gapMax=0; long k=0;
  uint64_t dry=0, startDry=0; unsigned clean=0; size_t minQueue=SIZE_MAX;
  auto arr=[&](long k){ double prod=k*10.0/drift; return (std::floor(prod/burst)+1)*burst + j(g); };
  std::priority_queue<double,std::vector<double>,std::greater<double>> pending;
  for(long i=0;i<200;i++) pending.push(arr(k++));
  const double cb_ms=512*1000.0/rate;
  for(double now=0; now<600000; now+=0.5){
    while(!pending.empty() && pending.top()<=now) {
      pending.pop();
      const double gap=last<0?0:now-last;
      last=now;
      gapMax=std::max(gapMax,gap);
      minQueue=std::min(minQueue,ring.queued());
      if(ring.underruns()>dry && now-raised>1000) {
        target=p5m::audio::afterUnderrun(target,gap);
        raised=now;
      }
      dry=ring.underruns();
      if(now-window>=10000) {
        target=p5m::audio::afterWindow(target,cb_ms,gapMax,dry==startDry && minQueue>384,clean);
        window=now; startDry=dry; minQueue=SIZE_MAX; gapMax=0;
      }
      ring.setTarget(size_t(rate*target/1000));
      if(!ring.push(pkt.data(),480)) return 1;
      pending.push(arr(k++));
    }
    if(now>=next_cb){ next_cb+=cb_ms; ring.pop(pl,512); }
  }
  printf("drift %.4f burst %d ms: underruns %llu, trimmed %.1f ms\n",drift,burst,(unsigned long long)ring.underruns(),ring.trimmedFrames()*1000.0/rate);
}
