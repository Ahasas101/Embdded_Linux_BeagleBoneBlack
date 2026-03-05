/*
 ============================================================================
 Name        : 7Seg_count.c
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

#define path "/sys/class/gpio"

/*==================================================================================
BBB_expansion_header_P8_pins           GPIO number            7Seg Display segment
===================================================================================
P8.7                                   GPIO_66                     a
P8.8                                   GPIO_67                     b
P8.9                                   GPIO_69                     c
P8.10                                  GPIO_68                     h //decimal point
P8.11                                  GPIO_45                     d
P8.12                                  GPIO_44                     e
P8.14                                  GPIO_26                     f
P8.16                                  GPIO_46                     g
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



#define HIGH_VALUE  		1
#define LOW_VALUE   		0

#define GPIO_DIR_OUT        HIGH_VALUE
#define GPIO_DIR_IN         LOW_VALUE

#define GPIO_LOW_VALUE      LOW_VALUE
#define GPIO_HIGH_VALUE     HIGH_VALUE

#define SEGMENT_ON          HIGH_VALUE
#define SEGMENT_OFF         LOW_VALUE



int gpio_dir(uint32_t gpio_pin, uint8_t dir)
{
	char buff[100];
	snprintf(buff, sizeof(buff), path "/gpio%d/direction",gpio_pin);
	int fd, ret;
	fd = open(buff,O_WRONLY);
	if(fd < 0)
	{
		printf("Unable to open *direction* file\n");
		return -1;
	}
	if(dir == 0)
	{
		ret = write(fd, "in", 3);

	}
	else
	{
		ret = write(fd, "out", 4);
	}
	if(ret <= 0)
	{
		printf("Unable to write into *direction* file\n");
		return -1;
	}
	close(fd);
	return 0;
}

int gpio_write(uint32_t gpio_pin, uint8_t value)
{
	int fd, ret;
	char buff[100];
	snprintf(buff, sizeof(buff),path "/gpio%d/value",gpio_pin);
	fd = open(buff, O_WRONLY);
	if(fd < 0)
	{
		printf("Unable to open *value* file\n");
		return -1;
	}
	if(value == 1)
	{
		ret = write(fd, "1", 2);
	}
	else
	{
		ret = write(fd, "0", 2);
	}

	close(fd);

	if(ret <= 0)
	{
		printf("Unable to write into *value* file\n");
		return -1;
	}
	return 0;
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

int gpio_read(uint32_t gpio_pin, uint8_t value)
{
	int fd, ret;
	char buff[100];
	snprintf(buff, sizeof(buff),path "/gpio%d/value",gpio_pin);
	fd = open(buff, O_WRONLY);
	if(fd < 0)
	{
		printf("Unable to open *value* file\n");
		return -1;
	}
	ret = read(fd, &value, 1);
	if(ret <= 0)
	{
		printf("Unable to read *value* file\n");
		return -1;
	}
	return 0;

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

int up_counter(int delay_ms)
{
	if(all_gpio_init() < 0)
	{
		printf("Unable to initialize GPIOs\n");
		return -1;
	}
	//while(1)
	{
		for(uint8_t i = 0; i < 10; i++)
		{
			disp_8seg(i);
			usleep(delay_ms * 1000); // it takes micosecond
		}
	}
	disp_8seg(10);
	return 0;
}

int down_counter(int delay_ms)
{
	if(all_gpio_init() < 0)
	{
		printf("Unable to initialize GPIOs\n");
		return -1;
	}
//	while(1)
	{
		for(uint8_t i = 9; i >= 0; i--)
		{
			disp_8seg(i);
			usleep(delay_ms * 1000); // it takes micosecond
		}
	}
	disp_8seg(10);
	return 0;
}

int up_down_counter(int delay_ms)
{
	if(all_gpio_init() < 0)
	{
		printf("Unable to initialize GPIOs\n");
		return -1;
	}
	while(1)
	{
		for(uint8_t i = 0 ; i < 10; i++)
		{
			disp_8seg(i);
			usleep(delay_ms * 1000);
		}
		for(uint8_t i = 9; i >= 0; i--)
		{
			disp_8seg(i);
			usleep(delay_ms * 1000); // it takes micosecond
		}
	}
	disp_8seg(10);
	return 0;
}


int main(int argc, char *argv[]) {
	if(argc != 3)
	{
		printf("Incorrect parameters \n");
		printf("Correct format: <Mode> <Delay>\n");
		printf("Correct Modes: upcount, downcount, updowncount\n");
		printf("Delay: in ms\n");
	}
	else{
		if(strcmp(argv[1], "upcount") == 0)
		{
			printf("Starting Up Counter\n");
			up_counter(atoi(argv[2]));
		}
		else if(strcmp(argv[1], "downcount") == 0)
		{
			printf("Starting Down Counter\n");
			down_counter(atoi(argv[2]));
		}
		else if(strcmp(argv[1], "updowncount") == 0)
		{
			printf("Starting Up_Down Counter\n");
			up_down_counter(atoi(argv[2]));
		}
		else
		{
			printf("Incorrect Input\n");
			printf("Correct Modes: upcount, downcount, updowncount\n");
		}
	}
	return 0;


}
