/*
 * munit.h
 *
 *  Created on: 31 мая 2022 г.
 *      Author: 038070
 */

#ifndef MINIUNIT_MINIUNIT_H_
#define MINIUNIT_MINIUNIT_H_

/*
 * https://www.pvsm.ru/tdd/353865
 */
#define mu_assert(message, test) do { if (!(test)) return message; } while (0)
#define mu_run_test(test) do { char *message = test(); tests_run++; if (message) return message; } while (0)
extern int mu_tests_completed;
extern int tests_run;

#endif /* MINIUNIT_MINIUNIT_H_ */
