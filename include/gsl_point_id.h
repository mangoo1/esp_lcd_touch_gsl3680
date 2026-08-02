/*
 * SPDX-FileCopyrightText: 2010-2016 Silead Inc.
 * SPDX-FileContributor: Guition (JC8012P4A1C vendor SDK)
 *
 * SPDX-License-Identifier: GPL-2.0-or-later
 */

#ifndef _GSL_POINT_ID_H
#define _GSL_POINT_ID_H

struct gsl_touch_info
{
    int x[10];
    int y[10];
    int id[10];
    int finger_num;
};

unsigned int gsl_mask_tiaoping(void);
unsigned int gsl_version_id(void);
void gsl_alg_id_main(struct gsl_touch_info *cinfo);
void gsl_DataInit(unsigned int *conf_in);

#endif

