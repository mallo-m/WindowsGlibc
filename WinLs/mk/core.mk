CORE_PATH = ./src/core/
CORE =	main.c			\
	parse_options.c		\
	prepare_targets.c

CORE_SRCS = $(addprefix $(CORE_PATH),$(CORE))
SRCS += $(CORE_SRCS)

