#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <worker_number>\n", argv[0]);
        exit(1);
    }

    int worker_num = atoi(argv[1]);

    char fifo_name[20];
    sprintf(fifo_name, "row%d_fifo", worker_num);

    char *result_fifo = "result_fifo";
    int row[3];

    // Read one row from corresponding FIFO
    int fd_row = open(fifo_name, O_RDONLY);
    read(fd_row, row, sizeof(row));
    close(fd_row);

    int sum = row[0] + row[1] + row[2];
    printf("Worker %d: Sum of row = %d\n", worker_num, sum);

    // Send sum back to master through result_fifo
    int fd_res = open(result_fifo, O_WRONLY);
    write(fd_res, &sum, sizeof(sum));
    close(fd_res);

    return 0;
}
