// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (c) 2025, Victor Paul <vipollmail@gmail.com>
 */

#include <drivers/oplus-handler.h>
#include <lib/debug.h>
#include <lib/libfdt/libfdt.h>

int oplus_handler_patch_dtb(const void *fdt, const void *andfdt, void *buf, int bufsize)
{
	int ret, memory_offset, new_memory_offset;

	ret = fdt_open_into(fdt, buf, bufsize);
	if (ret < 0) {
		printk(KERN_ERR, "fdt_open_into() failed for main fdt: %s\n", fdt_strerror(ret));
		return ret;
	}
	
	memory_offset = fdt_path_offset(andfdt, "/memory");
	if (memory_offset < 0) {
		printk(KERN_ERR, "Could not find /memory node in android fdt: %s\n", 
		       fdt_strerror(memory_offset));
		return memory_offset;
	}

	new_memory_offset = fdt_path_offset(buf, "/memory");
	if (new_memory_offset < 0) {
		printk(KERN_ERR, "Could not find /memory node in main fdt: %s\n", 
		       fdt_strerror(new_memory_offset));
		return new_memory_offset;
	}
	
	int property_offset;
	fdt_for_each_property_offset(property_offset, andfdt, memory_offset) {
		const struct fdt_property *prop;
		const char *prop_name;
		int prop_len;
		
		prop = fdt_get_property_by_offset(andfdt, property_offset, &prop_len);
		if (!prop) {
			printk(KERN_ERR, "failed to get property at offset %d\n", property_offset);
			break;
		}
		
		prop_name = fdt_string(andfdt, fdt32_to_cpu(prop->nameoff));
		
		ret = fdt_setprop(buf, new_memory_offset, prop_name, prop->data, prop_len);
		if (ret < 0) {
			printk(KERN_ERR, "failed to set property %s: %s\n", 
				   prop_name, fdt_strerror(ret));
			return ret;
		}
	}

	printk(KERN_INFO, "oplus handler: successfully patched dtb with /memory node and initrd\n");
	return 0;
}