/*
 * applicationconfig.h
 *
 *  Created on: 03 окт. 2019 г.
 *      Author: 037512
 */

#ifndef APPSW_CONFIG_APPLICATIONCONFIG_H_
#define APPSW_CONFIG_APPLICATIONCONFIG_H_
/****************************** Board ****************************************/
#define BRD_PU_TC212        (0)
#define BRD_MKU_TC224 		(1)
#define BRD_DBK_TC234		(2)
#define BRD_TCU_TC224       (3)

#define appConfBOARD 		BRD_TCU_TC224
/****************************** Debug ****************************************/
#define DBG_LEVEL_0			(0)
#define DBG_LEVEL_1			(1)
#define DBG_LEVEL_2			(2)
#define DBG_LEVEL_3			(3)
#define DBG_LEVEL_4			(4)

/****************************** Project ****************************************/
#define PROJ_VENDOR                     "Rostselmash"

/*******************************************************************************/
#define PROJ_VER_MAJOR                  22
#define PROJ_VER_MINOR                  1
#define PROJ_VER_REVISION               0
#define PROJ_NAME                       "TCU_22"
/*******************************************************************************/
#ifndef STRINGIFY
	#define STRINGIFY(x) #x
#endif

#define	PROJ_VER_STRING_(ma,mi,rev)		""#ma"."#mi"."#rev""
#define	PROJ_VER_STRING(ma,mi,rev)		PROJ_VER_STRING_(ma,mi,rev)


#endif /*APPSW_CONFIG_APPLICATIONCONFIG_H_*/
