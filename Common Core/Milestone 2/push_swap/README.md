*This project has been created as part of the 42 curriculum by aldel-lu*

**Description**

The goal of this project was to create a program that takes as argument a stack (A) that's formatted as
a list of integers, and that by taking advantage of a second empty stack (B), orders in ascending order
the list integers all pushed eventually in the first stack, to then show which moves it used. Here are
the moves in question that we have to use since we are orking with stacks:

- sa (swap a): Swap the first 2 elements at the top of stack a.
	Do nothing if there is only one element or none.
- sb (swap b): Swap the first 2 elements at the top of stack b.
	Do nothing if there is only one element or none.
- ss : sa and sb at the same time.
- pa (push a): Take the first element at the top of b and put it at the top of a.
	Do nothing if b is empty.
- pb (push b): Take the first element at the top of a and put it at the top of b.
	Do nothing if a is empty.
- ra (rotate a): Shift up all elements of stack a by 1.
	The first element becomes the last one.
- rb (rotate b): Shift up all elements of stack b by 1.
	The first element becomes the last one.
- rr : ra and rb at the same time.
- rra (reverse rotate a): Shift down all elements of stack a by 1.
	The last element becomes the first one.
- rrb (reverse rotate b): Shift down all elements of stack b by 1.
	The last element becomes the first one.
- rrr : rra and rrb at the same time.

The algorithm I implemented is the Turk, which starts by first pushing the top 2 elements of A in B,
and then pushing each element from A to B calculating for each which is the "cheapest" to get into the
correct position in B (descending order) by taking advantage of (for example) simultaneous rotations.
Once only 3 elements are left in A, those are sorted in 1 or 2 moves, and then all the elements of B
get pushed back into A in their appropriate spot, to then rotate A until the smallest element is on
top.

**Instructions**

- Use "make" to compile the executable
- Launch the executable alongside the list of integers which it will take as argument that you want to
sort.
- If any of the arguments are invalid (like arguments not being integers, some arguments exceeding the
integer limits, and/or the presence of duplicates) the program will display "Error" on the standard
error

**Resources**

This article on Medium (https://medium.com/@ayogun/push-swap-c1f5d2d41e97) was the main point of
reference for what algorythm to use and how to implement it (I did not check out the code on the
author's linked GitHub page though). Copilot AI was used to better understand how to write the logic I
wanted to implement down when my code was getting *real* messy, and the Push_Swap Visualizer and
Push_swap Tester made by o-reo and ge-martin99 on GitHub respectively were used to check if my code was
functioning properly as I refined it.

