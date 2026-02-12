/* SPDX-License-Identifier: GPL-2.0 */

#include <board.h>
#include <drivers/framework.h>
#include <lib/simplefb.h>

#ifdef CONFIG_SIMPLE_FB
static struct video_info aston_fb = {
	.format = FB_FORMAT_ARGB8888,
	.width = 1264,
	.height = 2780,
	.stride = 4,
	.address = (void *)0xb8000000
};
#endif

int aston_drv(void)
{
#ifdef CONFIG_SIMPLE_FB
	REGISTER_DRIVER("simplefb", simplefb_probe, &aston_fb);
#endif
	return 0;
}

struct board_data board_ops = {
	.name = "oneplus-aston",
	.ops = {
		.drivers_init = aston_drv
	},
	.quirks = 0
};