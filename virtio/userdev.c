// SPDX-License-Identifier: GPL-2.0 OR BSD-3-Clause

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <string.h>
#include <errno.h>

// Define the ioctl and struct as per include/uapi/linux/virtio_msg_userdev.h

/* Device to add to, or remove from, the bus */
struct virtio_msg_userdev_info {
	uint32_t dev_num;
};

#define VIRTIO_MSG_USERDEV_ADD		_IOW('P', 0, struct virtio_msg_userdev_info)
#define VIRTIO_MSG_USERDEV_REMOVE	_IOW('P', 1, struct virtio_msg_userdev_info)

int main(int argc, char *argv[])
{
	uint32_t dev_num = 0;

	int fd = open("/dev/virtio-msg-userdev", O_RDWR);
	if (fd < 0) {
		perror("Failed to open /dev/virtio-msg-userdev");
		return EXIT_FAILURE;
	}

	struct virtio_msg_userdev_info info = {
		.dev_num = dev_num,
	};

	if (ioctl(fd, VIRTIO_MSG_USERDEV_ADD, &info) < 0) {
		perror("VIRTIO_MSG_USERDEV_ADD failed");
		close(fd);
		return EXIT_FAILURE;
	}

	printf("Device %u added successfully.\n", dev_num);

	close(fd);
	return EXIT_SUCCESS;
}
