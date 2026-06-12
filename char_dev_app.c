#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

/*
 * @description: Main program
 * @param - argc: Number of elements in the argv array
 * @param - argv: Command-line arguments
 *               argv[1]: device file path
 *               argv[2]: operation mode
 *                        1 = read from device
 *                        2 = write to device
 *               argv[3]: data to write, used only when argv[2] is 2
 * @return: 0 on success; other values indicate failure
 */
int main(int argc, char *argv[])
{
    int fd, retvalue;
    char *filename;
    char readbuf[100];

    if(argc < 3){
        printf("Usage:\r\n");
        printf("Read : %s <device_file> 1\r\n", argv[0]);
        printf("Write: %s <device_file> 2 <data>\r\n", argv[0]);
        return -1;
    }

    filename = argv[1];

    /* Open the driver file */
    fd = open(filename, O_RDWR);
    if(fd < 0){
        printf("Can't open file %s\r\n", filename);
        return -1;
    }

    if(atoi(argv[2]) == 1){
        /* Read data from the driver file */
        retvalue = read(fd, readbuf, sizeof(readbuf) - 1);
        if(retvalue < 0){
            printf("read file %s failed!\r\n", filename);
        }else{
            readbuf[retvalue] = '\0';

            /* Read successful, print the received data */
            printf("read data: %s\r\n", readbuf);
        }
    }else if(atoi(argv[2]) == 2){
        if(argc != 4){
            printf("Write usage: %s <device_file> 2 <data>\r\n", argv[0]);
            close(fd);
            return -1;
        }

        /* Write the data passed as the fourth argument to the device driver */
        retvalue = write(fd, argv[3], strlen(argv[3]));
        if(retvalue < 0){
            printf("write file %s failed!\r\n", filename);
        }
    }else{
        printf("Invalid operation mode. Use 1 to read or 2 to write.\r\n");
    }

    /* Close the device */
    retvalue = close(fd);
    if(retvalue < 0){
        printf("Can't close file %s\r\n", filename);
        return -1;
    }

    return 0;
}