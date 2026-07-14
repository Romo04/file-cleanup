GCC = gcc
TARGET = clean
SRCS = clean.c

all: $(TARGET)

$(TARGET) : $(SRCS)
	$(GCC) $(SRCS) -o $(TARGET)

# clean:
# 	rm -f $(TARGET)
