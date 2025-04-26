CC = g++
LEX = flex
BIS = bison
CFLAGS = -std=c++17 -g -W -Wno-sign-compare -Wno-unused-parameter -Wno-deprecated

TARGET = parser

LEX_SRC = lexer.l
LEX_GEN = lex.yy.cc

BIS_SRC = parser.y
BIS_GEN = parser.tab.cpp
BIS_HDR = parser.tab.hpp
BIS_OUT = parser.output

AST_SRC = ast.cpp
AST_HDR = ast.h

SYMTAB_SRC = symtab.cpp
SYMTAB_HDR = symtab.h

TYPES_SRC = type.cpp
TYPES_HDR = type.h

_3AC_SRC= 3ac.cpp
_3AC_GEN = generate_3ac.cpp

all: $(TARGET)

$(TARGET): $(LEX_SRC) $(BIS_SRC) $(AST_SRC) $(AST_HDR)
	$(BIS) -d -v $(BIS_SRC) -o $(BIS_GEN)
	$(LEX) -o $(LEX_GEN) $(LEX_SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(LEX_GEN) $(BIS_GEN) $(AST_SRC) $(SYMTAB_SRC) $(TYPES_SRC) $(_3AC_SRC) $(_3AC_GEN) 

clean:
	rm -f $(TARGET) $(LEX_GEN) $(BIS_GEN) $(BIS_HDR) $(BIS_OUT)
