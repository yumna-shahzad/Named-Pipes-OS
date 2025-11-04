#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    int matrix[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    char *row_fifos[3] = {"row1_fifo", "row2_fifo", "row3_fifo"};
    char *result_fifo = "result_fifo";

    mkfifo(row_fifos[0], 0666);
    mkfifo(row_fifos[1], 0666);
    mkfifo(row_fifos[2], 0666);
    mkfifo(result_fifo, 0666);

    printf("Master: Sending rows to workers...\n");

    // Send each row to respective worker
    for (int i = 0; i < 3; i++) {
        int fd = open(row_fifos[i], O_WRONLY);
        if (fd < 0) {
            perror("Error opening row FIFO for writing");
            exit(1);
        }
        write(fd, matrix[i], sizeof(matrix[i]));
        close(fd);
    }

    // Small delay 
    sleep(1);

    printf("Master: Waiting for results...\n");

    // Receive results from shared result_fifo
    int fd_res = open(result_fifo, O_RDONLY);
    if (fd_res < 0) {
        perror("Error opening result FIFO for reading");
        exit(1);
    }

    int row_sum, total_sum = 0;

    for (int i = 0; i < 3; i++) {
        read(fd_res, &row_sum, sizeof(row_sum));
        printf("Master: Row %d sum = %d\n", i + 1, row_sum);
        total_sum += row_sum;
    }

    close(fd_res);

    printf("Master: Total sum of matrix = %d\n", total_sum);

    unlink(row_fifos[0]);
    unlink(row_fifos[1]);
    unlink(row_fifos[2]);
    unlink(result_fifo);

    return 0;
}
