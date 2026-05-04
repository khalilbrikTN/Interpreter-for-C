#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <cstdlib>
#include <cctype>

using namespace std;

#define MAX_TOKEN_LEN 256

enum TokenType {
    TK_PROGRAM, TK_INT, TK_FLOAT, TK_IF, TK_ELSE, TK_WHILE,
    TK_READ, TK_WRITE,
    TK_ID, TK_NUM,
    TK_PLUS, TK_MINUS, TK_TIMES, TK_DIVIDE,
    TK_LT, TK_LE, TK_GT, TK_GE, TK_EQ, TK_NEQ,
    TK_ASSIGN, TK_SEMI, TK_COMMA,
    TK_LPAREN, TK_RPAREN, TK_LBRACK, TK_RBRACK, TK_LBRACE, TK_RBRACE,
    TK_EOF, TK_ERROR
};

struct Token {
    TokenType type;
    string lexeme;
    int line;
};

struct SymbolEntry {
    string name;
    string type;
    int size;
    vector<float> values;
    int line_number;
};

map<string, SymbolEntry> symbolTable;

static FILE *src;
static int lineNo = 1;
static int pbChar = -2;
static Token curTok;

struct ParseState {
    long filePos;
    int lineNo;
    int pbChar;
    Token curTok;
};

ParseState saveState() {
    ParseState st;
    st.filePos = ftell(src);
    st.lineNo = lineNo;
    st.pbChar = pbChar;
    st.curTok = curTok;
    return st;
}

void restoreState(ParseState st) {
    fseek(src, st.filePos, SEEK_SET);
    lineNo = st.lineNo;
    pbChar = st.pbChar;
    curTok = st.curTok;
}

string tokenName(TokenType t) {
    switch (t) {
        case TK_PROGRAM: return "Program";
        case TK_INT:     return "int";
        case TK_FLOAT:   return "float";
        case TK_IF:      return "if";
        case TK_ELSE:    return "else";
        case TK_WHILE:   return "while";
        case TK_READ:    return "read";
        case TK_WRITE:   return "write";
        case TK_ID:      return "identifier";
        case TK_NUM:     return "number";
        case TK_PLUS:    return "+";
        case TK_MINUS:   return "-";
        case TK_TIMES:   return "*";
        case TK_DIVIDE:  return "/";
        case TK_LT:      return "<";
        case TK_LE:      return "<=";
        case TK_GT:      return ">";
        case TK_GE:      return ">=";
        case TK_EQ:      return "==";
        case TK_NEQ:     return "!=";
        case TK_ASSIGN:  return "=";
        case TK_SEMI:    return ";";
        case TK_COMMA:   return ",";
        case TK_LPAREN:  return "(";
        case TK_RPAREN:  return ")";
        case TK_LBRACK:  return "[";
        case TK_RBRACK:  return "]";
        case TK_LBRACE:  return "{";
        case TK_RBRACE:  return "}";
        case TK_EOF:     return "EOF";
        default:         return "<unknown>";
    }
}

int sc_getc() {
    if (pbChar != -2) { int c = pbChar; pbChar = -2; return c; }
    int c = fgetc(src);
    if (c == '\r') c = fgetc(src); // Handle CRLF
    if (c == '\n') lineNo++;
    return c;
}

void sc_ungetc(int c) {
    if (c == '\n') lineNo--;
    pbChar = c;
}

Token nextToken() {
    Token tok;
    int c;

    for (;;) {
        c = sc_getc();
        if (c == EOF) {
            tok.type = TK_EOF;
            tok.lexeme = "EOF";
            tok.line = lineNo;
            return tok;
        }
        if (isspace(c)) continue;

        if (c == '/') {
            int n = sc_getc();
            if (n == '*') {
                int prev = 0;
                for (;;) {
                    int ch = sc_getc();
                    if (ch == EOF) {
                        tok.type = TK_ERROR;
                        tok.line = lineNo;
                        tok.lexeme = "unterminated comment";
                        return tok;
                    }
                    if (prev == '*' && ch == '/') break;
                    prev = ch;
                }
                continue;
            }
            sc_ungetc(n);
            tok.type = TK_DIVIDE;
            tok.lexeme = "/";
            tok.line = lineNo;
            return tok;
        }
        break;
    }

    tok.line = lineNo;

    if (isalpha(c) || c == '_') {
        string lexeme = "";
        lexeme += (char)c;
        while ((c = sc_getc()) != EOF && (isalnum(c) || c == '_'))
            lexeme += (char)c;
        if (c != EOF) sc_ungetc(c);
        tok.lexeme = lexeme;

        if (lexeme == "Program") tok.type = TK_PROGRAM;
        else if (lexeme == "int")     tok.type = TK_INT;
        else if (lexeme == "float")   tok.type = TK_FLOAT;
        else if (lexeme == "if")      tok.type = TK_IF;
        else if (lexeme == "else")    tok.type = TK_ELSE;
        else if (lexeme == "while")   tok.type = TK_WHILE;
        else if (lexeme == "read")    tok.type = TK_READ;
        else if (lexeme == "write")   tok.type = TK_WRITE;
        else                          tok.type = TK_ID;
        return tok;
    }

    if (isdigit(c)) {
        string lexeme = "";
        lexeme += (char)c;
        while ((c = sc_getc()) != EOF && isdigit(c))
            lexeme += (char)c;
        if (c == '.') {
            lexeme += '.';
            while ((c = sc_getc()) != EOF && isdigit(c))
                lexeme += (char)c;
        }
        if (c != EOF) sc_ungetc(c);
        tok.lexeme = lexeme;
        tok.type = TK_NUM;
        return tok;
    }

    switch (c) {
        case '+': tok.type = TK_PLUS;   tok.lexeme = "+";  break;
        case '-': tok.type = TK_MINUS;  tok.lexeme = "-";  break;
        case '*': tok.type = TK_TIMES;  tok.lexeme = "*";  break;
        case ';': tok.type = TK_SEMI;   tok.lexeme = ";";  break;
        case ',': tok.type = TK_COMMA;  tok.lexeme = ",";  break;
        case '(': tok.type = TK_LPAREN; tok.lexeme = "(";  break;
        case ')': tok.type = TK_RPAREN; tok.lexeme = ")";  break;
        case '[': tok.type = TK_LBRACK; tok.lexeme = "[";  break;
        case ']': tok.type = TK_RBRACK; tok.lexeme = "]";  break;
        case '{': tok.type = TK_LBRACE; tok.lexeme = "{";  break;
        case '}': tok.type = TK_RBRACE; tok.lexeme = "}";  break;
        case '<': {
            int n = sc_getc();
            if (n == '=') { tok.type = TK_LE; tok.lexeme = "<="; }
            else { sc_ungetc(n); tok.type = TK_LT; tok.lexeme = "<"; }
            break;
        }
        case '>': {
            int n = sc_getc();
            if (n == '=') { tok.type = TK_GE; tok.lexeme = ">="; }
            else { sc_ungetc(n); tok.type = TK_GT; tok.lexeme = ">"; }
            break;
        }
        case '=': {
            int n = sc_getc();
            if (n == '=') { tok.type = TK_EQ; tok.lexeme = "=="; }
            else { sc_ungetc(n); tok.type = TK_ASSIGN; tok.lexeme = "="; }
            break;
        }
        case '!': {
            int n = sc_getc();
            if (n == '=') { tok.type = TK_NEQ; tok.lexeme = "!="; }
            else {
                sc_ungetc(n);
                tok.type = TK_ERROR;
                tok.lexeme = string(1, (char)c);
            }
            break;
        }
        default:
            tok.type = TK_ERROR;
            tok.lexeme = string(1, (char)c);
            break;
    }
    return tok;
}

void advanceToken() {
    curTok = nextToken();
    while (curTok.type == TK_ERROR) {
        cerr << "Scanner Error at line " << curTok.line << ": unrecognized character '" << curTok.lexeme << "'\n";
        curTok = nextToken();
    }
}

void syntaxError(const string &expected) {
    cerr << "Syntax Error at line " << curTok.line << ": found '" << curTok.lexeme << "', expected " << expected << "\n";
    exit(1);
}

void semanticError(const string &msg) {
    cerr << "Semantic Error at line " << curTok.line << ": " << msg << "\n";
}

void match(TokenType t) {
    if (curTok.type == t) {
        advanceToken();
    } else {
        syntaxError("'" + tokenName(t) + "'");
    }
}

bool isStmtStart() {
    return curTok.type == TK_ID     ||
           curTok.type == TK_LBRACE ||
           curTok.type == TK_IF     ||
           curTok.type == TK_WHILE  ||
           curTok.type == TK_READ   ||
           curTok.type == TK_WRITE;
}

bool isRelop() {
    TokenType t = curTok.type;
    return t == TK_LT || t == TK_LE ||
           t == TK_GT || t == TK_GE ||
           t == TK_EQ || t == TK_NEQ;
}

// Forward declarations
void parseProgram();
void parseDeclList();
void parseDeclListP();
void parseVarDecl();
string parseTypeSpec();
void parseStmtList(bool exec);
void parseStmtListP(bool exec);
void parseStmt(bool exec);
void parseAssignStmt(bool exec);
void parseCompound(bool exec);
void parseSelection(bool exec);
void parseIteration(bool exec);
void parseReadStmt(bool exec);
void parseWriteStmt(bool exec);
void parseExpr(bool exec, string &type, float &val);
void parseAddExpr(bool exec, string &type, float &val);
void parseTerm(bool exec, string &type, float &val);
void parseFactor(bool exec, string &type, float &val);

void parseProgram() {
    match(TK_PROGRAM);
    match(TK_ID);
    match(TK_LBRACE);
    parseDeclList();
    parseStmtList(true);
    match(TK_RBRACE);
}

void parseDeclList() {
    parseVarDecl();
    parseDeclListP();
}

void parseDeclListP() {
    if (curTok.type == TK_INT || curTok.type == TK_FLOAT) {
        parseVarDecl();
        parseDeclListP();
    }
}

void parseVarDecl() {
    string type = parseTypeSpec();
    string name = curTok.lexeme;
    int line = curTok.line;
    match(TK_ID);
    
    int size = 1;
    if (curTok.type == TK_SEMI) {
        match(TK_SEMI);
    } else if (curTok.type == TK_LBRACK) {
        match(TK_LBRACK);
        size = stoi(curTok.lexeme);
        match(TK_NUM);
        match(TK_RBRACK);
        match(TK_SEMI);
    } else {
        syntaxError("';' or '['");
    }
    
    if (symbolTable.find(name) != symbolTable.end()) {
        semanticError("Variable '" + name + "' already declared.");
    } else {
        SymbolEntry entry;
        entry.name = name;
        entry.type = type;
        entry.size = size;
        entry.values.resize(size, 0.0f);
        entry.line_number = line;
        symbolTable[name] = entry;
    }
}

string parseTypeSpec() {
    string t = "";
    if (curTok.type == TK_INT) { t = "int"; match(TK_INT); }
    else if (curTok.type == TK_FLOAT) { t = "float"; match(TK_FLOAT); }
    else syntaxError("'int' or 'float'");
    return t;
}

void parseStmtList(bool exec) {
    if (isStmtStart()) {
        parseStmt(exec);
        parseStmtListP(exec);
    }
}

void parseStmtListP(bool exec) {
    if (curTok.type == TK_SEMI) {
        match(TK_SEMI);
        if (isStmtStart()) {
            parseStmt(exec);
            parseStmtListP(exec);
        }
    }
}

void parseStmt(bool exec) {
    if (curTok.type == TK_ID) parseAssignStmt(exec);
    else if (curTok.type == TK_LBRACE) parseCompound(exec);
    else if (curTok.type == TK_IF) parseSelection(exec);
    else if (curTok.type == TK_WHILE) parseIteration(exec);
    else if (curTok.type == TK_READ) parseReadStmt(exec);
    else if (curTok.type == TK_WRITE) parseWriteStmt(exec);
    else syntaxError("statement");
}

void parseAssignStmt(bool exec) {
    string name = curTok.lexeme;
    match(TK_ID);
    
    int idx = 0;
    string targetType = "";
    if (exec) {
        if (symbolTable.find(name) == symbolTable.end()) {
            semanticError("Variable '" + name + "' not declared before use.");
        } else {
            targetType = symbolTable[name].type;
        }
    }

    if (curTok.type == TK_LBRACK) {
        match(TK_LBRACK);
        string idxType; float idxVal;
        parseExpr(exec, idxType, idxVal);
        if (exec && idxType != "int") {
            semanticError("Array index must be an integer");
        }
        idx = (int)idxVal;
        match(TK_RBRACK);
    }
    match(TK_ASSIGN);
    string exprType; float exprVal;
    parseExpr(exec, exprType, exprVal);
    
    if (exec) {
        if (targetType != "" && targetType != exprType) {
            semanticError("Type mismatch in assignment");
        }
        if (targetType != "") {
            if (idx >= 0 && idx < symbolTable[name].size) {
                symbolTable[name].values[idx] = exprVal;
            } else {
                semanticError("Array index out of bounds");
            }
        }
    }
}

void parseCompound(bool exec) {
    match(TK_LBRACE);
    parseStmtList(exec);
    match(TK_RBRACE);
}

void parseSelection(bool exec) {
    match(TK_IF);
    match(TK_LPAREN);
    string condType; float condVal;
    parseExpr(exec, condType, condVal);
    match(TK_RPAREN);
    
    if (exec) {
        if (condVal != 0) {
            parseStmt(true);
            if (curTok.type == TK_ELSE) {
                match(TK_ELSE);
                parseStmt(false);
            }
        } else {
            parseStmt(false);
            if (curTok.type == TK_ELSE) {
                match(TK_ELSE);
                parseStmt(true);
            }
        }
    } else {
        parseStmt(false);
        if (curTok.type == TK_ELSE) {
            match(TK_ELSE);
            parseStmt(false);
        }
    }
}

void parseIteration(bool exec) {
    match(TK_WHILE);
    match(TK_LPAREN);
    
    ParseState condState = saveState();
    
    string condType; float condVal;
    parseExpr(exec, condType, condVal);
    match(TK_RPAREN);
    
    if (exec) {
        if (condVal != 0) {
            parseStmt(true);
            
            while (true) {
                restoreState(condState);
                parseExpr(true, condType, condVal);
                match(TK_RPAREN);
                if (condVal != 0) {
                    parseStmt(true);
                } else {
                    parseStmt(false);
                    break;
                }
            }
        } else {
            parseStmt(false);
        }
    } else {
        parseStmt(false);
    }
}

void parseReadStmt(bool exec) {
    match(TK_READ);
    while (true) {
        string name = curTok.lexeme;
        match(TK_ID);
        int idx = 0;
        if (curTok.type == TK_LBRACK) {
            match(TK_LBRACK);
            string idxType; float idxVal;
            parseExpr(exec, idxType, idxVal);
            if (exec && idxType != "int") semanticError("Array index must be integer");
            idx = (int)idxVal;
            match(TK_RBRACK);
        }
        if (exec) {
            if (symbolTable.find(name) == symbolTable.end()) {
                semanticError("Variable '" + name + "' not declared before use.");
            } else {
                float in_val;
                if (!(cin >> in_val)) {
                    in_val = 0;
                    cin.clear();
                }
                if (idx >= 0 && idx < symbolTable[name].size) {
                    symbolTable[name].values[idx] = in_val;
                } else {
                    semanticError("Array index out of bounds");
                }
            }
        }
        if (curTok.type == TK_COMMA) match(TK_COMMA);
        else break;
    }
}

void parseWriteStmt(bool exec) {
    match(TK_WRITE);
    while (true) {
        string type; float val;
        parseExpr(exec, type, val);
        if (exec) {
            cout << val << " ";
        }
        if (curTok.type == TK_COMMA) match(TK_COMMA);
        else break;
    }
    if (exec) cout << endl;
}

void parseExpr(bool exec, string &type, float &val) {
    parseAddExpr(exec, type, val);
    
    if (isRelop()) {
        TokenType op = curTok.type;
        advanceToken();
        string type2; float val2;
        parseAddExpr(exec, type2, val2);
        
        if (exec) {
            if (type != type2) {
                semanticError("Type mismatch in relational operation");
            }
            if (op == TK_LT) val = (val < val2);
            else if (op == TK_LE) val = (val <= val2);
            else if (op == TK_GT) val = (val > val2);
            else if (op == TK_GE) val = (val >= val2);
            else if (op == TK_EQ) val = (val == val2);
            else if (op == TK_NEQ) val = (val != val2);
            type = "int";
        }
    }
}

void parseAddExpr(bool exec, string &type, float &val) {
    parseTerm(exec, type, val);
    
    while (curTok.type == TK_PLUS || curTok.type == TK_MINUS) {
        TokenType op = curTok.type;
        advanceToken();
        string type2; float val2;
        parseTerm(exec, type2, val2);
        
        if (exec) {
            if (type != type2) {
                semanticError("Type mismatch in additive operation");
            }
            if (op == TK_PLUS) val += val2;
            else val -= val2;
        }
    }
}

void parseTerm(bool exec, string &type, float &val) {
    parseFactor(exec, type, val);
    
    while (curTok.type == TK_TIMES || curTok.type == TK_DIVIDE) {
        TokenType op = curTok.type;
        advanceToken();
        string type2; float val2;
        parseFactor(exec, type2, val2);
        
        if (exec) {
            if (type != type2) {
                semanticError("Type mismatch in multiplicative operation");
            }
            if (op == TK_TIMES) {
                val *= val2;
            } else {
                if (val2 == 0) {
                    semanticError("Division by zero");
                    val = 0;
                } else {
                    val /= val2;
                }
            }
        }
    }
}

void parseFactor(bool exec, string &type, float &val) {
    if (curTok.type == TK_LPAREN) {
        match(TK_LPAREN);
        parseExpr(exec, type, val);
        match(TK_RPAREN);
    } else if (curTok.type == TK_ID) {
        string name = curTok.lexeme;
        match(TK_ID);
        int idx = 0;
        if (curTok.type == TK_LBRACK) {
            match(TK_LBRACK);
            string idxType; float idxVal;
            parseExpr(exec, idxType, idxVal);
            if (exec && idxType != "int") {
                semanticError("Array index must be an integer");
            }
            idx = (int)idxVal;
            match(TK_RBRACK);
        }
        if (exec) {
            if (symbolTable.find(name) == symbolTable.end()) {
                semanticError("Variable '" + name + "' not declared before use.");
                type = "int";
                val = 0;
            } else {
                type = symbolTable[name].type;
                if (idx < 0 || idx >= symbolTable[name].size) {
                    semanticError("Array index out of bounds for '" + name + "'");
                    val = 0;
                } else {
                    val = symbolTable[name].values[idx];
                }
            }
        }
    } else if (curTok.type == TK_NUM) {
        string lexeme = curTok.lexeme;
        match(TK_NUM);
        if (exec) {
            if (lexeme.find('.') != string::npos) {
                type = "float";
                val = stof(lexeme);
            } else {
                type = "int";
                val = stoi(lexeme);
            }
        }
    } else {
        syntaxError("'(', identifier, or number");
    }
}

void printSymbolTable() {
    cout << "\n--- Symbol Table ---\n";
    cout << "Name\tType\tSize\tValue\tLine\n";
    for (auto const& pair : symbolTable) {
        const SymbolEntry& entry = pair.second;
        cout << entry.name << "\t" << entry.type << "\t" << entry.size << "\t";
        if (entry.size == 1) {
            cout << entry.values[0];
        } else {
            cout << "[";
            for(int i=0; i<entry.size; i++) {
                cout << entry.values[i];
                if(i < entry.size - 1) cout << ",";
            }
            cout << "]";
        }
        cout << "\t" << entry.line_number << "\n";
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <source_file>\n";
        return 1;
    }

    src = fopen(argv[1], "rb");
    if (!src) {
        cerr << "Error: cannot open file '" << argv[1] << "'\n";
        return 1;
    }

    advanceToken();
    parseProgram();

    if (curTok.type != TK_EOF) {
        cerr << "Syntax Error at line " << curTok.line << ": unexpected token '" << curTok.lexeme << "' after end of program\n";
    } else {
        cout << "\nProgram execution completed successfully.\n";
    }

    printSymbolTable();

    fclose(src);
    return 0;
}
