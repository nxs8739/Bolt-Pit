// Optional C-stick noise suppression, GPL-3.0-only
static int aim(int raw,int max,int zone,int *last){
 int prev=*last;
 *last=raw;
 if(zone==17)return axis(raw,max);
 // Ignore isolated spikes out of neutral, stop immediately upon release.
 if(abs(raw)<=zone || abs(prev)<=zone || (prev<0)!=(raw<0))return 0;
 int n=abs(raw)-zone,span=77-zone;
 return (raw<0?-1:1)*(n>span?span:n)*max/span;
}
