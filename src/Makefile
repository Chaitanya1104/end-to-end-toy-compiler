CC = g++
LEX = flex
BIS = bison
CFLAGS = -std=c++17 -W -Wno-sign-compare -Wno-deprecated

TARGET = parser

LEX_SRC = lexer.l
LEX_GEN = lex.yy.c

BIS_SRC = parser.y
BIS_GEN = parser.tab.c
BIS_HDR = parser.tab.h
BIS_OUT = parser.output

all: $(TARGET)

$(TARGET): $(LEX_SRC) $(BIS_SRC)
	$(BIS) -d -v $(BIS_SRC)
	$(LEX) $(LEX_SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(LEX_GEN) $(BIS_GEN)

clean:
	rm -f $(TARGET) $(LEX_GEN) $(BIS_GEN) $(BIS_HDR) $(BIS_OUT)
