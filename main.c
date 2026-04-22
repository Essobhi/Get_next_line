#include "get_next_line_bonus.h"
#include <fcntl.h>

int main()
{
    int fd = open("txt.txt", O_CREAT | O_RDWR, 0777);
    int fd1 = open("txt1.txt", O_CREAT | O_RDWR, 0777);
    printf("%s", get_next_line(-1));
   printf("%s", get_next_line(fd1));
   printf("%s", get_next_line(fd));
   printf("%s", get_next_line(fd1));
}