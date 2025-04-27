CC = g++
LEX = flex
BIS = bison
CFLAGS = -std=c++17 -g

TARGET = parser

LEX_SRC = lexer.l
LEX_GEN = lex.yy.cc

BIS_SRC = parser.y
BIS_GEN = parser.tab.c
BIS_HDR = parser.tab.h
BIS_OUT = parser.output

AST_SRC = ast.cpp
AST_HDR = ast.h

SYMTAB_SRC = symtab.cpp
SYMTAB_HDR = symtab.h

TYPES_SRC = type.cpp
TYPES_HDR = type.h

TAC_SRC = 3ac.cpp generate_3ac.cpp
TAC_HDR = 3ac.h

CODEGEN_SRC = code_gen.cpp
CODEGEN_HDR = code_gen.h

SRC_FILES = $(LEX_GEN) $(BIS_GEN) $(AST_SRC) $(SYMTAB_SRC) $(TYPES_SRC) $(TAC_SRC) $(CODEGEN_SRC)

all: $(TARGET)

# Generate parser files
$(BIS_GEN): $(BIS_SRC)
	$(BIS) -d -v $(BIS_SRC)

# Generate lexer
$(LEX_GEN): $(LEX_SRC)
	$(LEX) -o $(LEX_GEN) $(LEX_SRC)

# Final build
$(TARGET): $(SRC_FILES) $(AST_HDR) $(SYMTAB_HDR) $(TYPES_HDR) $(TAC_HDR) $(CODEGEN_HDR)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC_FILES) 

clean:
	rm -f $(TARGET) $(LEX_GEN) $(BIS_GEN) $(BIS_HDR) $(BIS_OUT)
