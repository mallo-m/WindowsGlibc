DISPLAY_PATH = ./src/display/
DISPLAY =	display_folder_contents.c	\
		display_targets.c

DISPLAY_SRCS = $(addprefix $(DISPLAY_PATH),$(DISPLAY))
SRCS += $(DISPLAY_SRCS)

