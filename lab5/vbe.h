#ifndef _LCOM_VBE_H_
#define _LCOM_VBE_H_

#include <lcom/lcf.h>

/* BIOS Video Services */
#define BIOS_VIDEO_SERV 0x10

/* VBE Functions */
#define VBE_CALL 0x4F
#define SET_VBE_MODE 0x02
#define GET_VBE_MODE_INFO 0x01
#define GET_VBE_CTRL_INFO 0x00

/* VBE Mode Setup */
#define LINEAR_FB_BIT BIT(14)

#endif // _LCOM_VBE_H_
