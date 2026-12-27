/* LB1: from libvorbis 1.2.0 (Xiph.Org, BSD licence below), verbatim but for
 * include paths. */
// clang-format off
/********************************************************************
 *                                                                  *
 * THIS FILE IS PART OF THE OggVorbis SOFTWARE CODEC SOURCE CODE.   *
 * USE, DISTRIBUTION AND REPRODUCTION OF THIS LIBRARY SOURCE IS     *
 * GOVERNED BY A BSD-STYLE SOURCE LICENSE INCLUDED WITH THIS SOURCE *
 * IN 'COPYING'. PLEASE READ THESE TERMS BEFORE DISTRIBUTING.       *
 *                                                                  *
 * THE OggVorbis SOURCE CODE IS (C) COPYRIGHT 1994-2007             *
 * by the Xiph.Org Foundation http://www.xiph.org/                  *
 *                                                                  *
 ********************************************************************

 function: floor backend 0 implementation
 last mod: $Id: floor0.c 13293 2007-07-24 00:09:47Z xiphmont $

 ********************************************************************/

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../../libogg/include/ogg/ogg.h"
#include "../include/vorbis/codec.h"
#include "codec_internal.h"
#include "registry.h"
#include "lpc.h"
#include "lsp.h"
#include "codebook.h"
#include "scales.h"
#include "misc.h"
#include "os.h"

#include "misc.h"
#include <stdio.h>

typedef struct {
  int ln;
  int  m;
  int **linearmap;
  int  n[2];

  vorbis_info_floor0 *vi;

  long bits;
  long frames;
} vorbis_look_floor0;

/***********************************************/

// FUNCTION: LEGOBATMAN 0x00556a70
static void floor0_free_info(vorbis_info_floor *i){
  vorbis_info_floor0 *info=(vorbis_info_floor0 *)i;
  if(info){
    memset(info,0,sizeof(*info));
    _ogg_free(info);
  }
}

// FUNCTION: LEGOBATMAN 0x00556a90
static void floor0_free_look(vorbis_look_floor *i){
  vorbis_look_floor0 *look=(vorbis_look_floor0 *)i;
  if(look){

    if(look->linearmap){

      if(look->linearmap[0])_ogg_free(look->linearmap[0]);
      if(look->linearmap[1])_ogg_free(look->linearmap[1]);

      _ogg_free(look->linearmap);
    }
    memset(look,0,sizeof(*look));
    _ogg_free(look);
  }
}

// FUNCTION: LEGOBATMAN 0x00556b00
static vorbis_info_floor *floor0_unpack (vorbis_info *vi,oggpack_buffer *opb){
  codec_setup_info     *ci=vi->codec_setup;
  int j;

  vorbis_info_floor0 *info=_ogg_malloc(sizeof(*info));
  info->order=oggpack_read(opb,8);
  info->rate=oggpack_read(opb,16);
  info->barkmap=oggpack_read(opb,16);
  info->ampbits=oggpack_read(opb,6);
  info->ampdB=oggpack_read(opb,8);
  info->numbooks=oggpack_read(opb,4)+1;
  
  if(info->order<1)goto err_out;
  if(info->rate<1)goto err_out;
  if(info->barkmap<1)goto err_out;
  if(info->numbooks<1)goto err_out;
    
  for(j=0;j<info->numbooks;j++){
    info->books[j]=oggpack_read(opb,8);
    if(info->books[j]<0 || info->books[j]>=ci->books)goto err_out;
  }
  return(info);

 err_out:
  floor0_free_info(info);
  return(NULL);
}

/* initialize Bark scale and normalization lookups.  We could do this
   with static tables, but Vorbis allows a number of possible
   combinations, so it's best to do it computationally.

   The below is authoritative in terms of defining scale mapping.
   Note that the scale depends on the sampling rate as well as the
   linear block and mapping sizes */

// FUNCTION: LEGOBATMAN 0x00556bd0
static void floor0_map_lazy_init(vorbis_block      *vb,
				 vorbis_info_floor *infoX,
				 vorbis_look_floor0 *look){
  if(!look->linearmap[vb->W]){
    vorbis_dsp_state   *vd=vb->vd;
    vorbis_info        *vi=vd->vi;
    codec_setup_info   *ci=vi->codec_setup;
    vorbis_info_floor0 *info=(vorbis_info_floor0 *)infoX;
    int W=vb->W;
    int n=ci->blocksizes[W]/2,j;

    /* we choose a scaling constant so that:
       floor(bark(rate/2-1)*C)=mapped-1
     floor(bark(rate/2)*C)=mapped */
    float scale=look->ln/toBARK(info->rate/2.f);
    
    /* the mapping from a linear scale to a smaller bark scale is
       straightforward.  We do *not* make sure that the linear mapping
       does not skip bark-scale bins; the decoder simply skips them and
       the encoder may do what it wishes in filling them.  They're
       necessary in some mapping combinations to keep the scale spacing
       accurate */
    look->linearmap[W]=_ogg_malloc((n+1)*sizeof(**look->linearmap));
    for(j=0;j<n;j++){
      int val=floor( toBARK((info->rate/2.f)/n*j) 
		     *scale); /* bark numbers represent band edges */
      if(val>=look->ln)val=look->ln-1; /* guard against the approximation */
      look->linearmap[W][j]=val;
    }
    look->linearmap[W][j]=-1;
    look->n[W]=n;
  }
}

// FUNCTION: LEGOBATMAN 0x00556d60
static vorbis_look_floor *floor0_look(vorbis_dsp_state *vd,
				      vorbis_info_floor *i){
  vorbis_info_floor0 *info=(vorbis_info_floor0 *)i;
  vorbis_look_floor0 *look=_ogg_calloc(1,sizeof(*look));
  look->m=info->order;
  look->ln=info->barkmap;
  look->vi=info;

  look->linearmap=_ogg_calloc(2,sizeof(*look->linearmap));

  return look;
}

// FUNCTION: LEGOBATMAN 0x00556d90
static void *floor0_inverse1(vorbis_block *vb,vorbis_look_floor *i){
  vorbis_look_floor0 *look=(vorbis_look_floor0 *)i;
  vorbis_info_floor0 *info=look->vi;
  int j,k;

  int ampraw=oggpack_read(&vb->opb,info->ampbits);
  if(ampraw>0){ /* also handles the -1 out of data case */
    long maxval=(1<<info->ampbits)-1;
    float amp=(float)ampraw/maxval*info->ampdB;
    int booknum=oggpack_read(&vb->opb,_ilog(info->numbooks));
    
    if(booknum!=-1 && booknum<info->numbooks){ /* be paranoid */
      codec_setup_info  *ci=vb->vd->vi->codec_setup;
      codebook *b=ci->fullbooks+info->books[booknum];
      float last=0.f;

      /* the additional b->dim is a guard against any possible stack
         smash; b->dim is provably more than we can overflow the
         vector */
      float *lsp=_vorbis_block_alloc(vb,sizeof(*lsp)*(look->m+b->dim+1));
            
      for(j=0;j<look->m;j+=b->dim)
	if(vorbis_book_decodev_set(b,lsp+j,&vb->opb,b->dim)==-1)goto eop;
      for(j=0;j<look->m;){
	for(k=0;k<b->dim;k++,j++)lsp[j]+=last;
	last=lsp[j-1];
      }
      
      lsp[look->m]=amp;
      return(lsp);
    }
  }
 eop:
  return(NULL);
}

// FUNCTION: LEGOBATMAN 0x00556ec0
static int floor0_inverse2(vorbis_block *vb,vorbis_look_floor *i,
			   void *memo,float *out){
  vorbis_look_floor0 *look=(vorbis_look_floor0 *)i;
  vorbis_info_floor0 *info=look->vi;
  
  floor0_map_lazy_init(vb,info,look);

  if(memo){
    float *lsp=(float *)memo;
    float amp=lsp[look->m];

    /* take the coefficients back to a spectral envelope curve */
    vorbis_lsp_to_curve(out,
			look->linearmap[vb->W],
			look->n[vb->W],
			look->ln,
			lsp,look->m,amp,(float)info->ampdB);
    return(1);
  }
  memset(out,0,sizeof(*out)*look->n[vb->W]);
  return(0);
}

/* export hooks */
vorbis_func_floor floor0_exportbundle={
  NULL,&floor0_unpack,&floor0_look,&floor0_free_info,
  &floor0_free_look,&floor0_inverse1,&floor0_inverse2
};

float COS_LOOKUP[130] = {1.0f, 0.9996988f, 0.99879545f, 0.99729043f, 0.9951847f, 0.99247956f, 0.9891765f, 0.98527765f, 0.98078525f, 0.9757021f, 0.97003126f, 0.96377605f, 0.95694035f, 0.94952816f, 0.94154406f, 0.9329928f, 0.9238795f, 0.9142098f, 0.9039893f, 0.8932243f, 0.8819213f, 0.87008697f, 0.8577286f, 0.8448536f, 0.8314696f, 0.8175848f, 0.8032075f, 0.7883464f, 0.77301043f, 0.7572088f, 0.7409511f, 0.7242471f, 0.70710677f, 0.68954057f, 0.671559f, 0.65317285f, 0.6343933f, 0.6152316f, 0.5956993f, 0.57580817f, 0.55557024f, 0.53499764f, 0.51410276f, 0.4928982f, 0.47139674f, 0.44961134f, 0.42755508f, 0.4052413f, 0.38268343f, 0.35989505f, 0.33688986f, 0.31368175f, 0.29028466f, 0.26671275f, 0.24298018f, 0.21910124f, 0.19509032f, 0.17096189f, 0.14673047f, 0.12241068f, 0.09801714f, 0.07356457f, 0.049067676f, 0.024541229f, 0.0f, -0.024541229f, -0.049067676f, -0.07356457f, -0.09801714f, -0.12241068f, -0.14673047f, -0.17096189f, -0.19509032f, -0.21910124f, -0.24298018f, -0.26671275f, -0.29028466f, -0.31368175f, -0.33688986f, -0.35989505f, -0.38268343f, -0.4052413f, -0.42755508f, -0.44961134f, -0.47139674f, -0.4928982f, -0.51410276f, -0.53499764f, -0.55557024f, -0.57580817f, -0.5956993f, -0.6152316f, -0.6343933f, -0.65317285f, -0.671559f, -0.68954057f, -0.70710677f, -0.7242471f, -0.7409511f, -0.7572088f, -0.77301043f, -0.7883464f, -0.8032075f, -0.8175848f, -0.8314696f, -0.8448536f, -0.8577286f, -0.87008697f, -0.8819213f, -0.8932243f, -0.9039893f, -0.9142098f, -0.9238795f, -0.9329928f, -0.94154406f, -0.94952816f, -0.95694035f, -0.96377605f, -0.97003126f, -0.9757021f, -0.98078525f, -0.98527765f, -0.9891765f, -0.99247956f, -0.9951847f, -0.99729043f, -0.99879545f, -0.9996988f, -1.0f};
#define COS_LOOKUP_SZ 128

// SYNTHETIC: LEGOBATMAN 0x00556f40 vorbis_ftoi

// Keeps the out-of-line copy of vorbis_ftoi (os.h).
int (*Unk_InlineUser_00556f40(void))(double) { return vorbis_ftoi; }

// FUNCTION: LEGOBATMAN 0x00556f50
void Unk_00556f50(void) {}

// FUNCTION: LEGOBATMAN 0x00556f60
void Unk_00556f60(void) {}

// FUNCTION: LEGOBATMAN 0x00556f70
float vorbis_coslook_f0(float a){
  double d=a*(.31830989*(float)COS_LOOKUP_SZ);
  int i=vorbis_ftoi(d-.5);

  return COS_LOOKUP[i]+ (d-i)*(COS_LOOKUP[i+1]-COS_LOOKUP[i]);
}

float FUN_00556fc0_table[34] = {1.4142135f, 1.3926213f, 1.3719887f, 1.3522468f, 1.3333334f, 1.3151919f, 1.2977713f, 1.2810252f, 1.264911f, 1.2493901f, 1.2344269f, 1.2199886f, 1.2060454f, 1.1925696f, 1.1795356f, 1.16692f, 1.1547005f, 1.1428572f, 1.1313709f, 1.1202241f, 1.1094004f, 1.0988845f, 1.0886621f, 1.0787197f, 1.069045f, 1.0596259f, 1.0504515f, 1.0415113f, 1.0327955f, 1.0242951f, 1.016001f, 1.0079052f, 1.0f};

// FUNCTION: LEGOBATMAN 0x00556fc0
float FUN_00556fc0(float a){
  double d=a*64.0-32.0;
  int i=vorbis_ftoi(d-.5);

  return FUN_00556fc0_table[i]+ (d-i)*(FUN_00556fc0_table[i+1]-FUN_00556fc0_table[i]);
}

// GLOBAL: LEGOBATMAN 0x0095d768
float FUN_00557020_table[33] = {1.0f, 0.70710677f, 0.5f, 0.35355338f, 0.25f, 0.17677669f, 0.125f, 0.088388346f, 0.0625f, 0.044194173f, 0.03125f, 0.022097087f, 0.015625f, 0.011048543f, 0.0078125f, 0.0055242716f, 0.00390625f, 0.0027621358f, 0.001953125f, 0.0013810679f, 0.0009765625f, 0.00069053395f, 0.00048828125f, 0.00034526698f, 0.00024414062f, 0.00017263349f, 0.00012207031f, 8.6316744e-05f, 6.1035156e-05f, 4.3158372e-05f, 3.0517578e-05f, 2.1579186e-05f, 1.5258789e-05f};

// FUNCTION: LEGOBATMAN 0x00557020
float FUN_00557020(int i){
  return FUN_00557020_table[i];
}

float FUN_00557030_table1[36] = {1.0f, 0.63095737f, 0.39810717f, 0.25118864f, 0.15848932f, 0.1f, 0.06309573f, 0.039810717f, 0.025118865f, 0.015848933f, 0.01f, 0.0063095735f, 0.0039810715f, 0.0025118864f, 0.0015848932f, 0.001f, 0.00063095737f, 0.00039810716f, 0.00025118864f, 0.00015848932f, 0.0001f, 6.309574e-05f, 3.981072e-05f, 2.5118865e-05f, 1.5848931e-05f, 1e-05f, 6.3095736e-06f, 3.9810716e-06f, 2.5118864e-06f, 1.5848932e-06f, 1e-06f, 6.3095735e-07f, 3.9810718e-07f, 2.5118865e-07f, 1.5848931e-07f};
float FUN_00557030_table2[34] = {0.9928303f, 0.9786446f, 0.9646616f, 0.95087844f, 0.9372922f, 0.92390007f, 0.9106993f, 0.89768714f, 0.8848609f, 0.8722179f, 0.8597556f, 0.8474713f, 0.83536255f, 0.8234268f, 0.8116616f, 0.8000645f, 0.7886331f, 0.777365f, 0.76625794f, 0.7553096f, 0.7445176f, 0.7338799f, 0.72339416f, 0.71305823f, 0.70287f, 0.6928273f, 0.68292814f, 0.6731704f, 0.66355205f, 0.65407115f, 0.64472574f, 0.63551384f, 1.4e-44f, 1.4e-44f};

// FUNCTION: LEGOBATMAN 0x00557030
float FUN_00557030(float a){
  int i=vorbis_ftoi(a*-8.0-.5);
  return (i<0)?1.f:
    ((i>=(35<<5))?0.f:
     FUN_00557030_table2[i&31]*FUN_00557030_table1[i>>5]);
}
