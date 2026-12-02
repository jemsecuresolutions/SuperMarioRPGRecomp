#include "smrpg_clay_filter.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"clay check failed at line %d\n",__LINE__); return 1; } } while (0)
int main(void) {
  uint8_t src[3*3*4], original[sizeof(src)], out[9*9*4], second[sizeof(out)];
  memset(src,0,sizeof(src));
  for (int i=0;i<9;++i) { src[i*4]=30; src[i*4+1]=80; src[i*4+2]=150; }
  memcpy(original,src,sizeof(src));
  smrpg_clay_filter(src,3,3,out,75);
  for (int i=0;i<81;++i) CHECK(out[i*4]==30 && out[i*4+1]==80 && out[i*4+2]==150 && out[i*4+3]==255);
  CHECK(memcmp(src,original,sizeof(src))==0);
  memset(src,0,sizeof(src));
  for (int c=0;c<3;++c) { src[(1)*4+c]=255; src[(3)*4+c]=255; }
  smrpg_clay_filter(src,3,3,out,0);
  CHECK(out[(3*9+3)*4]==0);
  smrpg_clay_filter(src,3,3,out,100);
  CHECK(out[(3*9+3)*4]>0 && out[(3*9+3)*4]<255);
  CHECK(out[(4*9+4)*4]==0);
  smrpg_clay_filter(src,3,3,second,100);
  CHECK(memcmp(out,second,sizeof(out))==0);
  uint8_t single[4]={5,10,15,0}, small[36];
  smrpg_clay_filter(single,1,1,small,75);
  for (int i=0;i<9;++i) CHECK(small[i*4]==5 && small[i*4+1]==10 && small[i*4+2]==15);
  return 0;
}
