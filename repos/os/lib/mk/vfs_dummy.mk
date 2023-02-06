SRC_CC = dummy_vfs.cc

INC_DIR += $(REP_DIR)/src/lib/vfs/dummy

vpath % $(REP_DIR)/src/lib/vfs/dummy

LIBS = base libc

CC_CXX_WARN_STRICT_CONVERSION =

SHARED_LIB := yes
