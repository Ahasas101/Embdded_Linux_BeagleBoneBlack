/*
 ============================================================================
 Name        : BBB_UsrLeds.c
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

#define path "/sys/class/leds/beaglebone:green:usr"

int write_trigger_value(int led_no, char *val);
int write_brightness_value(int led_no, int b_level);



int main(int argc, char *argv[])
{
 printf("This is application to control the on board user leds\n");

 if(argc != 4)
 {
	 printf("Wrong parameters\n");
	 printf("Usage: %s <led number> <control option> <value>\n", argv[0]);
	 printf("Valid led number: 0, 1, 2, 3\n");
	 printf("Valid control options: brightness, trigger\n");
	 printf("Valid trigger values: heartbeat, timer, none, oneshot, default-on\n");
 }
 else
  {

	 if(strcmp(argv[1], "0") != 0 && strcmp(argv[1], "1") != 0 && strcmp(argv[1], "2") != 0 && strcmp(argv[1], "3") != 0)
	 {
		 printf("Invalid led number!\n");
		 printf("Valid led number: 0, 1, 2, 3\n");
	 }
	 int led_no = atoi(argv[1]);
	 if(strcmp(argv[2], "trigger") == 0)
	 {
		  write_trigger_value(led_no, argv[3]);
	 }
	 else if(strcmp(argv[2], "brightness") == 0)
	 {
		 int b_level = atoi(argv[3]);
		 write_brightness_value(led_no, b_level);
	 }
	 else
	 {
		 printf("Invalid control option!\n");
		 printf("Valid control option: trigger, brightness");
	 }
 }
 return 0;
}

int write_trigger_value(int led_no, char *val)
{
	if(strcmp(val, "heartbeat") == 0 || strcmp(val, "timer") == 0 || strcmp(val, "oneshot") ||\
			strcmp(val, "default") == 0 || strcmp(val, "none") == 0 )
	{
	    char buff[100];

		snprintf(buff, sizeof(buff), path "%d/trigger",led_no);

		int fd, ret=0;
		fd = open(buff, O_WRONLY);
		if(fd < 0)
		{
			printf("Write trigger error\n");
			return -1;
		}

		ret = write(fd, val, strlen(val));
		if(ret <= 0)
		{
			printf("trigger value write error\n");
			return -1;
		}
		close(fd);
	}
	else
	{
		printf("Invalid trigger value\n");
		printf("Valid trigger values: heartbeat, timer, none, oneshot, default-on\n");
		return -1;
	}
	return 0;
}

int write_brightness_value(int led_no, int b_level)
{
	// for brightness to be in active mode you have to keep the trigger mode in none.
	if(b_level == 0 || b_level == 1)
	{
		char buff[100];
		snprintf(buff, sizeof(buff), path "%d/brightness",led_no);

		int fd, ret=0;
		fd = open(buff, O_WRONLY);
		if(fd <= 0)
		{
			printf("Write brightness error\n");
			return -1;
		}
		char brightness[2];
		snprintf(brightness, sizeof(brightness),"%d", b_level);
		ret = write(fd, brightness, strlen(brightness));
		if(ret <= 0)
		{
			printf("brightness value write error\n");
			return -1;
		}
		close(fd);
	}
	else
	{
		printf("Invalid brightness value\n");
		printf("Valid brigtness value: 0, 1\n");
		return -1;
	}
	return 0;

}
