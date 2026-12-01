#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

#define WIDTH 240
#define HEIGHT 320
#define FB_SIZE (WIDTH * HEIGHT * 4)

int main(void) {
	int fd = open("/dev/fb0", O_RDWR);
	if (fd < 0) { perror("open"); return 1; }
	uint32_t *fb = (uint32_t *)mmap(NULL, FB_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
	if (fb == MAP_FAILED) { perror("mmap"); close(fd); return 1; }
	for (int y = 0; y < HEIGHT; y++) {
		for (int x = 0; x < WIDTH; x++) {
			if (y < 106) fb[y * WIDTH + x] = 0x00FF0000; // Red
		else if (y < 213) fb[y * WIDTH + x] = 0x0000FF00; // Green
		else fb[y * WIDTH + x] = 0x000000FF; // Blue
		}
	}
	munmap(fb, FB_SIZE);
	close(fd);
	printf("Done!\n");
	return 0;
}
