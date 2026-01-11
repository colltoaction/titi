CC = cc
CFLAGS = -Icore -Iyaml -Ijson -Ilisp -Imake -I.
LDFLAGS = -lfl

$(info # Using Compiler: $(CC))

titi: y_lexer.o y_parser.o y_util.o j_lexer.o j_parser.o l_lexer.o l_parser.o m_lexer.o m_parser.o m_util.o node.o main.o util.o
	$(CC) -o titi $^ $(LDFLAGS)


# Core
node.o: core/node.c core/node.h core/node_ops.h core/node_print.h
	$(CC) $(CFLAGS) -c core/node.c -o node.o

main.o: core/main.c core/node.h core/parser_api.h util.h
	$(CC) $(CFLAGS) -c core/main.c -o main.o

util.o: util.c util.h core/node.h
	$(CC) $(CFLAGS) -c util.c -o util.o


# YAML
y_lexer.c: yaml/yaml.l parser_y.h
	flex -o y_lexer.c yaml/yaml.l

y_parser.c parser_y.h: yaml/yaml.y
	bison -d -o y_parser.c --defines=parser_y.h yaml/yaml.y

y_lexer.o: y_lexer.c core/node.h yaml/y_util.h
	$(CC) $(CFLAGS) -c y_lexer.c -o y_lexer.o

y_parser.o: y_parser.c core/node.h
	$(CC) $(CFLAGS) -c y_parser.c -o y_parser.o

y_util.o: yaml/y_util.c yaml/y_util.h core/node.h parser_y.h

	$(CC) $(CFLAGS) -c yaml/y_util.c -o y_util.o

yaml_main.o: yaml/yaml.c yaml/y_util.h core/node.h core/node_print.h util.h
	$(CC) $(CFLAGS) -c yaml/yaml.c -o yaml_main.o

titi-yaml: y_lexer.o y_parser.o y_util.o node.o yaml_main.o util.o
	$(CC) -o titi-yaml $^ $(LDFLAGS)


# JSON
j_lexer.c: json/json.l j_parser.h
	flex -o j_lexer.c json/json.l

j_parser.c j_parser.h: json/json.y
	bison -d -o j_parser.c json/json.y

j_lexer.o: j_lexer.c core/node.h
	$(CC) $(CFLAGS) -c j_lexer.c -o j_lexer.o

j_parser.o: j_parser.c core/node.h
	$(CC) $(CFLAGS) -c j_parser.c -o j_parser.o

# LISP
l_lexer.c: lisp/lisp.l l_parser.h
	flex -o l_lexer.c lisp/lisp.l

l_parser.c l_parser.h: lisp/lisp.y
	bison -d -o l_parser.c lisp/lisp.y

l_lexer.o: l_lexer.c core/node.h
	$(CC) $(CFLAGS) -c l_lexer.c -o l_lexer.o

l_parser.o: l_parser.c core/node.h
	$(CC) $(CFLAGS) -c l_parser.c -o l_parser.o

# Makefile Parser
m_lexer.c: make/make.l m_parser.h
	flex -o m_lexer.c make/make.l

m_parser.c m_parser.h: make/make.y
	bison -d -o m_parser.c make/make.y

m_lexer.o: m_lexer.c core/node.h
	$(CC) $(CFLAGS) -c m_lexer.c -o m_lexer.o

m_parser.o: m_parser.c core/node.h
	$(CC) $(CFLAGS) -c m_parser.c -o m_parser.o

m_util.o: make/m_util.c make/m_util.h util.h m_parser.h

	$(CC) $(CFLAGS) -c make/m_util.c -o m_util.o


clean:
	rm -f *_lexer.c *_parser.c *_parser.h parser_y.h *.o titi titi-yaml proof stdout stderr

all: titi titi-yaml
