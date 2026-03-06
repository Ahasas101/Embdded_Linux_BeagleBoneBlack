/*
 ============================================================================
 Name        : Count_ButtonPress.c
 Author      : Ahasas
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <errno.h> // it contains the error codes used by system calls
#include <unistd.h> // it is unix standard header
#include <fcntl.h> // this is file control header
#include <linux/gpio.h>//this contains structrues and ioctl commands used to control gpios
#include <sys/ioctl.h>// system call used to control devices allows users to send command to device drivers

/*==================================================================================
BBB_expansion_header_P8_pins           GPIO number            7Seg Display segment
===================================================================================
P8.7                                   gpiochip1[2]                    a
P8.8                                   gpiochip1[3]                    b
P8.9                                   gpiochip1[5]                    c
P8.10                                  gpiochip1[4]                    h //decimal point
P8.11                                  gpiochip0[13]                   d
P8.12                                  gpiochip0[12]                   e
P8.14                                  gpiochip3[26]                   f
P8.16                                  gpiochip0[14]                   g
=================================================================================== */

#define GPIO_SEGA_CHIP       	1
#define GPIO_SEGB_CHIP       	1
#define GPIO_SEGC_CHIP       	1
#define GPIO_DP_CHIP      		1
#define GPIO_SEGD_CHIP      	0
#define GPIO_SEGE_CHIP      	0
#define GPIO_SEGF_CHIP      	3
#define GPIO_SEGG_CHIP      	0

#define GPIO_SEGA_PIN       	2
#define GPIO_SEGB_PIN     		3
#define GPIO_SEGC_PIN       	5
#define GPIO_DP_PIN      		4
#define GPIO_SEGD_PIN			13
#define GPIO_SEGE_PIN      		12
#define GPIO_SEGF_PIN      		26
#define GPIO_SEGG_PIN      		14

int look_up[10][7] = {{1,1,1,1,1,1,0}, \
						{0,1,1,0,0,0,0},\
						{1,1,0,1,1,0,1},\
						{1,1,1,1,1,0,1},\
						{0,1,1,0,0,1,1},\
						{1,0,1,0,0,1,1},\
						{1,0,1,1,1,1,1},\
						{1,1,1,0,0,0,0},\
						{1,1,1,1,1,1,1},\
						{1,1,1,1,0,1,1}};


uint8_t chip_no[] = {1, 1, 1, 0, 0, 3, 0}; // these are application specific as we are connecting
//pins of the 8 seg display and it will be easy if we store all these in an array
uint8_t pin_no[] = {2, 3, 5, 13, 12, 26, 14};
uint8_t fd[7];


#define GPIO_DIR_IN		GPIOHANDLE_REQUEST_INPUT
#define GPIO_DIR_OUT    GPIOHANDLE_REQUEST_OUTPUT
#define GPIO_PULL_UP    GPIOHANDLE_REQUEST_BIAS_PULL_UP
#define GPIO_PULL_DOWN  GPIOHANDLE_REQUEST_BIAS_PULL_DOWN
#define GPIO_NO_PUPD    GPIOHANDLE_REQUEST_BIAS_DISABLE

/*
 * gpio_init
 * @chip_no : gpiochipno, possible value--> gpiochip0, gpiochi1, gpiochip2, gpiochip3
 * @pin : gpio pin number
 * @dir : gpio direction , possible value--> GPIO_DIR_IN, GPIO_DIR_OUT
 * @pupd : gpio pull up or pull down, possible value--> GPIO_PULL_UP, GPIO_PULL_DOWN, GPIO_NO_PUPD
 */


int gpio_init(uint8_t chip_no, uint8_t pin, uint8_t dir, uint8_t pupd)
{
  if(chip_no > 3)
  {
	  printf("Incorrect GPIO Chip\n");
	  return -1;
  }

  int fd;
  char buff[50];
  snprintf(buff, sizeof(buff), "/dev/gpiochip%d",chip_no);
  fd = open(buff, O_RDONLY);
  if(fd < 0)
  {
	  printf("Unable to access *gpiochip%d* file\n",chip_no);
	  return -1;
  }

  struct gpiohandle_request req = {0};
  req.lineoffsets[0] = pin;
  req.flags = dir | pupd;
  req.lines = 1;
  strcpy(req.consumer_label, "user_app");

  if(ioctl(fd, GPIO_GET_LINEHANDLE_IOCTL, &req) < 0)
  {
	  printf("GPIO request failed\n");
	  close(fd);
	  return -1;
  }
  close(fd);
  return req.fd;
}

/*
 * gpio_deinit
 * @fd; value returned by gpio_init
 */

void gpio_deinit(int fd)
{
	close(fd);
}

/*
 * gpio_write function
 * @fd: file descriptor returned by gpio_init()
 * @value : possible value-> GPIO_HIGH, GPIO_LOW
 */

int gpio_write(int fd, uint8_t value)
{
	struct gpiohandle_data data = {0};

	data.values[0] = value;

	if(ioctl(fd, GPIOHANDLE_SET_LINE_VALUES_IOCTL, &data) < 0)
	{
		printf("Unable to write GPIO\n");
		return -1;
	}
	return 0;

}

/*
 * gpio_read
 * @fd : value returned by gpio_init
 */
int gpio_read(int fd)
{
    struct gpiohandle_data data = {0};

    if(ioctl(fd, GPIOHANDLE_GET_LINE_VALUES_IOCTL, &data) < 0)
    {
        printf("Unable to read GPIO\n");
        return -1;
    }

    return data.values[0];
}

int all_gpio_init(void)
{
	for(int i = 0; i < 7; i++)
	{
		fd[i] = gpio_init(chip_no[i], pin_no[i], GPIO_DIR_OUT, GPIO_NO_PUPD);
		if(fd[i] <= -1)
		{
			printf("Unable to initilize gpiochip%d ,gpiopin%d\n",chip_no[i],pin_no[i]);
			return -1;
		}
	}
	return 0;
}


int disp_8seg(uint8_t digit)
{
	if(digit > 9)
		return -1;

	for(int i = 0; i < 7; i++)
		gpio_write(fd[i], look_up[digit][i]);

	return 0;
}




int main(int argc, char *argv[]) {
	all_gpio_init();
	//int count = 0;
	//while(1)
	{
		//while(!gpio_read(7));

		disp_8seg(1);
//		printf("%d\n",count);
//		if(count == 9)
//		{
//			count = 0;
//		}

	}



}
