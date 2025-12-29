/*
 * Copyright (c) 2018 Intel Corporation
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/usb/usbd.h>
#include <zephyr/bluetooth/controller.h>
#include <zephyr/drivers/hwinfo.h>

#include <sample_usbd.h>

int main(void)
{
	struct usbd_context *sample_usbd;
	int ret;

	uint8_t dev_id[8];
	ssize_t len;

	len = hwinfo_get_device_id(dev_id, sizeof(dev_id));
	if (len >= 3) {
		/*
		 * Build BD Address using Nordic OUI (F4:CE:36) + device ID
		 * BD Address format (little-endian in array):
		 *   bd_addr[5:3] = OUI (F4:CE:36)
		 *   bd_addr[2:0] = Device-specific (from HWINFO)
		 */
		uint8_t bd_addr[6];

		/* Nordic Semiconductor OUI: F4:CE:36 */
		bd_addr[5] = 0xF4;
		bd_addr[4] = 0xCE;
		bd_addr[3] = 0x36;

		/* Use last 3 bytes of device ID for uniqueness */
		bd_addr[2] = dev_id[len - 3];
		bd_addr[1] = dev_id[len - 2];
		bd_addr[0] = dev_id[len - 1];

		printk("Using BD Address (Nordic OUI): %02X:%02X:%02X:%02X:%02X:%02X\n", bd_addr[5],
		       bd_addr[4], bd_addr[3], bd_addr[2], bd_addr[1], bd_addr[0]);

		bt_ctlr_set_public_addr(bd_addr);
	} else {
		printk("Failed to get device ID\n");
		return -ENODEV;
	}

	sample_usbd = sample_usbd_init_device(NULL);
	if (sample_usbd == NULL) {
		printk("Failed to initialize USB device");
		return -ENODEV;
	}

	ret = usbd_enable(sample_usbd);
	if (ret != 0) {
		printk("Failed to enable USB");
		return 0;
	}

	printk("Bluetooth over USB sample\n");
	return 0;
}
