#!/bin/bash
# Colors for output
GREEN='\033[0;32m'
RED='\033[0;31m'
NC='\033[0m'

echo "=== SimpleSH Integration Test Suite ==="

# TC-01: Basic Command (FR-1.1, FR-2.2)
# Verifies shell can execute standard binaries in PATH
./bin/simplesh <<< "ls" > /dev/null
if [ $? -eq 0 ]; then echo -e "${GREEN}TC-01 PASS: Basic Command${NC}"; else echo -e "${RED}TC-01 FAIL${NC}"; fi

# TC-05: CD Command (FR-3.1, FR-3.2)
# Verifies directory change in parent process
./bin/simplesh << 'EOF' > test_pwd.txt
cd /tmp
pwd
exit
EOF
if grep -q "/tmp" test_pwd.txt; then 
    echo -e "${GREEN}TC-05 PASS: CD Command${NC}"
else 
    echo -e "${RED}TC-05 FAIL${NC}"
fi
rm test_pwd.txt

# TC-07: Output Redirect (FR-4.1)
# Verifies file descriptor duplication (dup2) for output
./bin/simplesh <<< "ls > test_out.txt" > /dev/null
if [ -f test_out.txt ]; then 
    echo -e "${GREEN}TC-07 PASS: Output Redirect${NC}"
    rm test_out.txt
else 
    echo -e "${RED}TC-07 FAIL${NC}"
fi

# TC-10: Simple Pipe (FR-6.1, FR-6.6)
# Verifies concurrent execution and pipe() syscall
result=$(./bin/simplesh <<< "ls | wc -l" | grep -E '[0-9]+')
if [ -n "$result" ]; then 
    echo -e "${GREEN}TC-10 PASS: Simple Pipe${NC}"
else 
    echo -e "${RED}TC-10 FAIL${NC}"
fi

# TC-12: Background Job (FR-7.1, FR-7.3)
# Verifies async execution and non-blocking wait
./bin/simplesh <<< "sleep 1 &" > /dev/null
if [ $? -eq 0 ]; then echo -e "${GREEN}TC-12 PASS: Background Job${NC}"; else echo -e "${RED}TC-12 FAIL${NC}"; fi
