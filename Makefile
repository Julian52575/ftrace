##
## EPITECH PROJECT, 2024
## ftrace
## File description:
## it makes file
##
GRN='\033[0;32m'
RED='\033[0;31m'
YEL='\033[1;33m'
NC='\033[0m' # No Color

SRC			=		src/find_header64.c \
					src/find_strtab64.c \
					src/find_symbol_name_from_addr64.c \
					src/ftracer_init.c \
					src/main.c \
					src/my_ftrace.c \
					src/my_ftrace_ptrace_loop.c \
					src/my_ftrace_display_syscall.c \
					src/my_ftrace_display_funcall.c \
					src/my_ftrace_display_function_return.c \
					src/my_ftrace_display_return_value.c \
					src/my_ftrace_check_opcode.c \
					src/my_ftrace_manage_settings.c \
					src/my_ftrace_display_symbol_info.c \
					src/lib/my_mapfile.c \
					src/lib/my_openfile.c \
					src/lib/my_long_to_str.c \
					src/ptrace_get_registers.c \
					src/user_regs_struct_dump.c \
					src/parse/elf_symbol_info_destroy.c \
					src/parse/elf_symbol_info_init.c \
					src/parse/elf_symbol_info_get.c \
					src/parse/get_maps_list.c \
					src/parse/proc_maps_init.c \
					src/parse/proc_maps_dump.c \
					src/my_ftrace_update_symbol_info.c

NAME		=		ftrace

LIB		=	-L./mygeneric_linked/ -lgenericlinked -luuid -lm
CFLAGS	=	-Wall -Wextra -g -iquote./includes/ \
			-iquote./mygeneric_linked/includes/ -O0

all: shared
	gcc ${CFLAGS} ${SRC} -o ${NAME} ${LIB}
shared:
	make -C mygeneric_linked/

clean:
	make -C mygeneric_linked/ clean

fclean: clean
	rm ${NAME} || true
	rm toto.out || true
	make -C mygeneric_linked/ fclean

re: fclean all toto

toto:
	gcc -O0 -Wl,-z,norelro -o toto.out t/toto.c

tests_run:
	@echo "${YEL}\tTesting find_symbol_name_from_addr${NC}"
	@gcc src/find_symbol_name_from_addr64.c \
		src/find_header64.c \
		src/find_strtab64.c \
		src/lib/my_openfile.c \
		tests/find_sym_name_t.c ${CFLAGS} \
		-o fsnfa.out
	@valgrind -s ./fsnfa.out
	@rm ./fsnfa.out
	@echo "${YEL}\tTesting elf_symbol_info struct${NC}"
	@gcc tests/elf_symbol_info_t.c \
		src/find_header64.c \
		src/find_strtab64.c \
		src/find_symbol_name_from_addr64.c \
		src/parse/*.c \
		src/lib/*.c \
		${CFLAGS} -o esi_t.out ${LIB} -lm
	@valgrind -s ./esi_t.out
	@rm ./esi_t.out
	@echo "${YEL}\tTesting proc maps${NC}"
	@gcc tests/proc_maps_t.c \
		src/parse/proc_maps_init.c \
		src/lib/my_openfile.c \
		src/parse/proc_maps_dump.c \
		${CFLAGS} -o proc_maps_t.out
	@valgrind -s ./proc_maps_t.out
	@rm ./proc_maps_t.out
	@echo "${YEL}\tTesting get maps list${NC}"
	@gcc tests/get_maps_list_t.c \
		src/parse/*.c \
		src/lib/*.c \
		src/find_strtab64.c \
		src/find_symbol_name_from_addr64.c \
		src/find_header64.c \
		${CFLAGS} -o get_maps_list_t.out ${LIB} -lm
	@./get_maps_list_t.out
	@rm ./get_maps_list_t.out


.Phony: all clean fclean re tests_run toto
