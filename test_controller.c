/* test_controller.c -- 快速数值验证，不作为交付物 */
#include <stdio.h>
#include <stdint.h>
#include "libcontroller.h"

int main(void)
{
    int32_t dac = 0;
    int i;

    VcmControllerInit();

    /* 模拟20步：ref固定10000nm，fdb从0逐步跟踪 */
    float ref = 10000.0f;
    float fdb = 0.0f;

    printf("step,  ref(nm),   fdb(nm),  dac\n");
    for (i = 0; i < 20; i++) {
        VcmControllerCalc(ref, fdb, &dac);
        printf("%3d, %9.1f, %9.1f, %d\n", i, ref, fdb, dac);
        fdb += (float)dac * 0.5f;
        if (fdb >  40000000.0f) fdb =  40000000.0f;
        if (fdb < -40000000.0f) fdb = -40000000.0f;
    }

    /* 零误差测试 */
    printf("\n--- zero error ---\n");
    VcmControllerInit();
    VcmControllerCalc(0.0f, 0.0f, &dac);
    printf("ref=0 fdb=0 -> dac=%d\n", dac);

    /* 最大正误差 */
    printf("\n--- max positive error ---\n");
    VcmControllerInit();
    VcmControllerCalc(40000000.0f, 0.0f, &dac);
    printf("ref=+40M fdb=0 -> dac=%d  (clamp limit: +32767)\n", dac);

    /* 最大负误差 */
    printf("\n--- max negative error ---\n");
    VcmControllerInit();
    VcmControllerCalc(-40000000.0f, 0.0f, &dac);
    printf("ref=-40M fdb=0 -> dac=%d  (clamp limit: -32767)\n", dac);

    return 0;
}
