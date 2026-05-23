hw6: hw6_main.c rcadder.c rcadder.h
	gcc $^ -o hw6

test: hw6 hw6_test_results.txt test_hw6.sh
	bash test_hw6.sh
