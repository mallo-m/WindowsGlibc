UTILS_PATH = ./src/utils/
UTILS =	drunk_strcmp.c		\
	drunk_strrchr.c		\
	drunk_strcpy.c		\
	drunk_strcat.c

UTILS_SRCS = $(addprefix $(UTILS_PATH),$(UTILS))
SRCS += $(UTILS_SRCS)

