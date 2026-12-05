*This project has been created as part of the 42 curriculum by aldel-lu*

**Description**

This is a function that, taken a single .txt fine, returns the next line, and the one after that for each
function call until it reaches the EOF, in which case it returns NULL. In the "get_next_line.c" file there's
the main function, the commented main, and the needed auxiliary ones made from scratch, while in the
"get_next_line_utils.c" there are the auxiliary functions made starting from ones already done in the project
libft.h. The header file .h has the prototype of all the functions as well as a default definition of the
BUFFER SIZE that can be customized to your liking.

**Instructions**

- Add the .txt file to the directory
- De-comment the main in get_next_line.c, and change the name of the .txt file in the open() to match the one
  you wish to test
- Compile with "cc -Wall -Wextra -Werror -D BUFFER_SIZE=n get_next_line.c get_next_line_utils.c", with n being
  the size you wish to give the buffer. This -D BUFFER_SIZE=n flag is optional, as if not added at compilation
  the BUFFER_SIZE will be defaulted to the value set in the header file.
- Call the executable ./a.out to see the results
- Sidenote: The commented main function that I left iterates through the whole file .txt. 
  If you wish to only read some lines, modify it accordingly.

**Resources**

Help from friends at 42 for the logic, with a sprinkle of chatgpt for memory management.
