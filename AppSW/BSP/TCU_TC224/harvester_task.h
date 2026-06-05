/*
 * harvester_task.h
 *
 *  Created on: 27 џэт. 2022 у.
 *      Author: 038070
 */

#ifndef HARVESTER_TASK_H_
#define HARVESTER_TASK_H_

typedef struct
{
    int     ai_channel_in;
    float   *ema_out;           /* Current filtered output */
    float   ema_alpha;          /* 0...1 */
}ema_filter_t;
#endif /* HARVESTER_TASK_H_ */
