/* libcontroller.h
 * 公开API头文件 — 与 libcontroller.a 配套交付给集成方
 * 不暴露内部实现细节和模型权重
 */
#ifndef LIBCONTROLLER_H
#define LIBCONTROLLER_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * 初始化控制器内部状态（首次使用前必须调用一次）
 * 复位误差历史缓冲区和内部控制量状态
 */
void VcmControllerInit(void);

/**
 * 单步控制计算（每个控制周期调用一次）
 *
 * @param ref     目标位置，单位 nm，范围 +-40000000（即 +-40000 um），单次测试不变
 * @param fdb     反馈位置，单位 nm
 * @param outInfo 输出 DAC 控制量，已限幅至 +-32767
 */
void VcmControllerCalc(float ref, float fdb, int32_t *outInfo);

#ifdef __cplusplus
}
#endif

#endif /* LIBCONTROLLER_H */
