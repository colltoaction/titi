#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <sys/select.h>

int set_interface_attribs(int fd, int speed) {
    struct termios tty;
    if (tcgetattr(fd, &tty) != 0) return -1;

    cfsetospeed(&tty, speed);
    cfsetispeed(&tty, speed);

    tty.c_cflag = (tty.c_cflag & ~CSIZE) | CS8;
    tty.c_iflag &= ~IGNBRK;
    tty.c_lflag = 0;
    tty.c_oflag = 0;
    tty.c_cc[VMIN]  = 0;
    tty.c_cc[VTIME] = 5;

    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    tty.c_cflag |= (CLOCAL | CREAD);
    tty.c_cflag &= ~(PARENB | PARODD);
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CRTSCTS;

    if (tcsetattr(fd, TCSANOW, &tty) != 0) return -1;
    return 0;
}

int main(int argc, char **argv) {
    char *portname = "/dev/ttyUSB1";
    if (argc > 1) portname = argv[1];

    int fd = open(portname, O_RDWR | O_NOCTTY | O_SYNC);
    if (fd < 0) {
        printf("Error opening %s: %s\n", portname, strerror(errno));
        return -1;
    }

    if (set_interface_attribs(fd, B115200) < 0) {
        printf("Error setting serial attributes\n");
        close(fd);
        return -1;
    }

    printf("# Titi iCE40 REPL Bootstrapped\n");
    printf("# Connected to %s at 115200 baud\n", portname);
    printf("# Type characters to toggle LEDs [bits 0-3]\n");
    printf("# FPGA will echo back the received byte\n");
    printf("# Press Ctrl+C to exit\n\n");

    fd_set fds;
    char c;

    while (1) {
        FD_ZERO(&fds);
        FD_SET(0, &fds);
        FD_SET(fd, &fds);

        if (select(fd + 1, &fds, NULL, NULL, NULL) < 0) break;

        if (FD_ISSET(0, &fds)) {
            if (read(0, &c, 1) > 0) {
                write(fd, &c, 1);
            }
        }

        if (FD_ISSET(fd, &fds)) {
            if (read(fd, &c, 1) > 0) {
                printf("> Received: 0x%02X ('%c') - LEDs updated\n", (unsigned char)c, (c >= 32 && c <= 126) ? c : '.');
                fflush(stdout);
            }
        }
    }

    close(fd);
    return 0;
}
