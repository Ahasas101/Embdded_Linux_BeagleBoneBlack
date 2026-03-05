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


#define GPIO_66     66
#define GPIO_67     67
#define GPIO_69     69
#define GPIO_68     68
#define GPIO_45     45
#define GPIO_44     44
#define GPIO_26     26
#define GPIO_46     46


#define GPIO_SEGA       GPIO_66
#define GPIO_SEGB       GPIO_67
#define GPIO_SEGC       GPIO_69
#define GPIO_DP      	GPIO_68
#define GPIO_SEGD      	GPIO_45
#define GPIO_SEGE      	GPIO_44
#define GPIO_SEGF      	GPIO_26
#define GPIO_SEGG      	GPIO_46



#define GPIO_HIGH  		1
#define GPIO_LOW   		0



#define SEGMENT_ON          HIGH_VALUE
#define SEGMENT_OFF         LOW_VALUE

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



int all_gpio_init()
{
	int dir_status  = gpio_dir(GPIO_SEGA, GPIO_DIR_OUT);
	if(dir_status < 0)
	{
		return -1;
	}
	dir_status  = gpio_dir(GPIO_SEGB, GPIO_DIR_OUT);
	if(dir_status < 0)
	{
		return -1;
	}
	dir_status  = gpio_dir(GPIO_SEGC, GPIO_DIR_OUT);
	if(dir_status < 0)
	{
		return -1;
	}
	dir_status  = gpio_dir(GPIO_SEGD, GPIO_DIR_OUT);
	if(dir_status < 0)
	{
		return -1;
	}
	dir_status  = gpio_dir(GPIO_SEGE, GPIO_DIR_OUT);
	if(dir_status < 0)
	{
		return -1;
	}
	dir_status  = gpio_dir(GPIO_SEGF, GPIO_DIR_OUT);
	if(dir_status < 0)
	{
		return -1;
	}
	dir_status  = gpio_dir(GPIO_SEGG, GPIO_DIR_OUT);
	if(dir_status < 0)
	{
		return -1;
	}

	return 0;

}

int gpio_read(uint32_t gpio_pin)
{
    int fd;
    char value;
    char buff[100];

    snprintf(buff, sizeof(buff), path "/gpio%d/value", gpio_pin);

    fd = open(buff, O_RDONLY);
    if(fd < 0)
    {
        printf("Unable to open value file\n");
        return -1;
    }

    read(fd, &value, 1);
    close(fd);

    if(value == '0')
        return 0;
    else
        return 1;
}

int gpio_edge(uint32_t gpio_pin, char *edge)
{
	char buff[100];
	snprintf(buff, sizeof(buff),path "/gpio%d/edge", gpio_pin);
	int fd, ret;
	fd = open(buff, O_WRONLY);
	if(fd < 0)
	{
		printf("Unable to open *edge* file\n");
		return -1;
	}
	ret = write(fd, edge, strlen(edge));
	if(ret <= 0)
	{
		printf("Unable to write into *edge* file\n");
		return -1;
	}
	return 0;
}

int disp_8seg(uint8_t digit)
{
	switch(digit)
	{
	case 0:
		gpio_write(GPIO_SEGA, look_up[0][0]);
		gpio_write(GPIO_SEGB, look_up[0][1]);
		gpio_write(GPIO_SEGC, look_up[0][2]);
		gpio_write(GPIO_SEGD, look_up[0][3]);
		gpio_write(GPIO_SEGE, look_up[0][4]);
		gpio_write(GPIO_SEGF, look_up[0][5]);
		gpio_write(GPIO_SEGG, look_up[0][6]);
	break;

	case 1:
		gpio_write(GPIO_SEGA, look_up[1][0]);
		gpio_write(GPIO_SEGB, look_up[1][1]);
		gpio_write(GPIO_SEGC, look_up[1][2]);
		gpio_write(GPIO_SEGD, look_up[1][3]);
		gpio_write(GPIO_SEGE, look_up[1][4]);
		gpio_write(GPIO_SEGF, look_up[1][5]);
		gpio_write(GPIO_SEGG, look_up[1][6]);
	break;

	case 2:
		gpio_write(GPIO_SEGA, look_up[2][0]);
		gpio_write(GPIO_SEGB, look_up[2][1]);
		gpio_write(GPIO_SEGC, look_up[2][2]);
		gpio_write(GPIO_SEGD, look_up[2][3]);
		gpio_write(GPIO_SEGE, look_up[2][4]);
		gpio_write(GPIO_SEGF, look_up[2][5]);
		gpio_write(GPIO_SEGG, look_up[2][6]);
	break;

	case 3:
		gpio_write(GPIO_SEGA, look_up[3][0]);
		gpio_write(GPIO_SEGB, look_up[3][1]);
		gpio_write(GPIO_SEGC, look_up[3][2]);
		gpio_write(GPIO_SEGD, look_up[3][3]);
		gpio_write(GPIO_SEGE, look_up[3][4]);
		gpio_write(GPIO_SEGF, look_up[3][5]);
		gpio_write(GPIO_SEGG, look_up[3][6]);
	break;

	case 4:
		gpio_write(GPIO_SEGA, look_up[4][0]);
		gpio_write(GPIO_SEGB, look_up[4][1]);
		gpio_write(GPIO_SEGC, look_up[4][2]);
		gpio_write(GPIO_SEGD, look_up[4][3]);
		gpio_write(GPIO_SEGE, look_up[4][4]);
		gpio_write(GPIO_SEGF, look_up[4][5]);
		gpio_write(GPIO_SEGG, look_up[4][6]);
	break;

	case 5:
		gpio_write(GPIO_SEGA, look_up[5][0]);
		gpio_write(GPIO_SEGB, look_up[5][1]);
		gpio_write(GPIO_SEGC, look_up[5][2]);
		gpio_write(GPIO_SEGD, look_up[5][3]);
		gpio_write(GPIO_SEGE, look_up[5][4]);
		gpio_write(GPIO_SEGF, look_up[5][5]);
		gpio_write(GPIO_SEGG, look_up[5][6]);
	break;

	case 6:
		gpio_write(GPIO_SEGA, look_up[6][0]);
		gpio_write(GPIO_SEGB, look_up[6][1]);
		gpio_write(GPIO_SEGC, look_up[6][2]);
		gpio_write(GPIO_SEGD, look_up[6][3]);
		gpio_write(GPIO_SEGE, look_up[6][4]);
		gpio_write(GPIO_SEGF, look_up[6][5]);
		gpio_write(GPIO_SEGG, look_up[6][6]);
	break;

	case 7:
		gpio_write(GPIO_SEGA, look_up[7][0]);
		gpio_write(GPIO_SEGB, look_up[7][1]);
		gpio_write(GPIO_SEGC, look_up[7][2]);
		gpio_write(GPIO_SEGD, look_up[7][3]);
		gpio_write(GPIO_SEGE, look_up[7][4]);
		gpio_write(GPIO_SEGF, look_up[7][5]);
		gpio_write(GPIO_SEGG, look_up[7][6]);
	break;

	case 8:
		gpio_write(GPIO_SEGA, look_up[8][0]);
		gpio_write(GPIO_SEGB, look_up[8][1]);
		gpio_write(GPIO_SEGC, look_up[8][2]);
		gpio_write(GPIO_SEGD, look_up[8][3]);
		gpio_write(GPIO_SEGE, look_up[8][4]);
		gpio_write(GPIO_SEGF, look_up[8][5]);
		gpio_write(GPIO_SEGG, look_up[8][6]);
	break;

	case 9:
		gpio_write(GPIO_SEGA, look_up[9][0]);
		gpio_write(GPIO_SEGB, look_up[9][1]);
		gpio_write(GPIO_SEGC, look_up[9][2]);
		gpio_write(GPIO_SEGD, look_up[9][3]);
		gpio_write(GPIO_SEGE, look_up[9][4]);
		gpio_write(GPIO_SEGF, look_up[9][5]);
		gpio_write(GPIO_SEGG, look_up[9][6]);
	break;

	case 10:
		gpio_write(GPIO_SEGA, 0);
		gpio_write(GPIO_SEGB, 0);
		gpio_write(GPIO_SEGC, 0);
		gpio_write(GPIO_SEGD, 0);
		gpio_write(GPIO_SEGE, 0);
		gpio_write(GPIO_SEGF, 0);
		gpio_write(GPIO_SEGG, 0);
	break;

	default:
		return -1;
	break;
	}
	return 0;

}




int main(int argc, char *argv[]) {
	all_gpio_init(); // here gpio for read function is not initialized so we'll do it next
	gpio_dir(7, GPIO_DIR_IN);
	int count = 0;
	while(1)
	{
		while(!gpio_read(7));

		disp_8seg(count);
		printf("%d\n",count);
		if(count == 9)
		{
			count = 0;
		}

	}



}
