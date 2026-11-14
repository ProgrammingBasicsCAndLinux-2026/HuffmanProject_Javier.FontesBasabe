CC ?= gcc
CFLAGS ?= -Wall -Wextra -Werror -pedantic -std=c11 -Iinclude
TEST_CFLAGS ?= $(CFLAGS) -Itests/include

TARGET = huffman
INSTALL_DIR ?= /usr/local/bin

# Directories
SRCDIR = src
OBJDIR = obj

# Source files and object files for the main binary
SRCS = $(SRCDIR)/main.c $(SRCDIR)/cli.c $(SRCDIR)/archive.c $(SRCDIR)/dearchive.c $(SRCDIR)/huffman.c $(SRCDIR)/bit_io.c
OBJS = $(SRCS:$(SRCDIR)/%.c=$(OBJDIR)/%.o)

# Unit test runner executables
TEST_HUFFMAN   = test_huffman_runner
TEST_BIT_IO    = test_bit_io_runner
TEST_ARCHIVE   = test_archive_runner
TEST_DEARCHIVE = test_dearchive_runner
TEST_CLI       = test_cli_runner
TEST_RUNNERS   = $(TEST_HUFFMAN) $(TEST_BIT_IO) $(TEST_ARCHIVE) $(TEST_DEARCHIVE) $(TEST_CLI)

.PHONY: all clean test install uninstall

# Default target: builds the huffman executable
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

# Incremental compilation rule: recompiles only the modified .c file
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

# Run all unit tests with Valgrind memory checks, then run integration tests
test: $(TARGET) $(TEST_RUNNERS)
	mkdir -p tests/assets
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_HUFFMAN)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_BIT_IO)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_ARCHIVE)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_DEARCHIVE)
	valgrind --leak-check=full --error-exitcode=1 ./$(TEST_CLI)
	bash tests/run_integration_tests.sh

# Build the test runner executables
$(TEST_HUFFMAN): $(SRCDIR)/huffman.c tests/src/unity.c tests/src/test_huffman.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

$(TEST_BIT_IO): $(SRCDIR)/bit_io.c tests/src/unity.c tests/src/test_bit_io.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

$(TEST_ARCHIVE): $(SRCDIR)/archive.c $(SRCDIR)/huffman.c $(SRCDIR)/bit_io.c tests/src/unity.c tests/src/test_archive.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

$(TEST_DEARCHIVE): $(SRCDIR)/dearchive.c $(SRCDIR)/archive.c $(SRCDIR)/huffman.c $(SRCDIR)/bit_io.c tests/src/unity.c tests/src/test_dearchive.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

$(TEST_CLI): $(SRCDIR)/cli.c tests/src/unity.c tests/src/test_cli_runner.c
	$(CC) $(TEST_CFLAGS) $^ -o $@

# Install the executable to the system directory
install: $(TARGET)
	install -d $(INSTALL_DIR)
	install -m 755 $(TARGET) $(INSTALL_DIR)

# Remove the installed executable
uninstall:
	rm -f $(INSTALL_DIR)/$(TARGET)

# Clean all build artifacts and temporary test files
clean:
	rm -rf $(OBJDIR) $(TARGET) $(TEST_RUNNERS) tests/assets/temp_*