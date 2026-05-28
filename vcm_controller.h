#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void VcmControllerInit();
void VcmControllerCalc(float ref, float fdb, int32_t *outinfo);

#ifdef __cplusplus
}
#endif

#endif