// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2025, Victor Paul <vipollmail@gmail.com>
 */

#ifndef OPLUS_HANDLER_H_   /* Include guard */
#define OPLUS_HANDLER_H_

int oplus_handler_patch_dtb(const void *fdt, const void *andfdt, void *buf, int bufsize);

#endif