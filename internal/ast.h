#ifndef DDE4A132_9268_45FD_A67D_AECAD73C4900
#define DDE4A132_9268_45FD_A67D_AECAD73C4900

#include <cstdint>
#include <variant>
#include <vector>

#include "session/string-pool.h"
#include "span.h"
#include "subprojects/magic_enum-0.10.0/test/3rdparty/doctest/doctest.h"

using NodeId = struct {
    int32_t val;
};

enum class Part : uint8_t { UNKNOWN, HEAD, LEFT_HAND, RIGHT_HAND, LEFT_FOOT, RIGHT_FOOT };

struct Expr {
    NodeId child;
};

enum class TypeKind : uint8_t {
    UNKNOWN,
    BOOL_TYPE,     // 두리안
    CHAR16_TYPE,   // 딸기
    INT32_TYPE,    // 바나나
    FLOAT32_TYPE,  // 수박
    INT64_TYPE,    // 참외
    FLOAT64_TYPE,  // 멜론
};

struct PrimitiveLitExpr {
    TypeKind kind = TypeKind::UNKNOWN;
    std::variant<bool, char16_t, int32_t, float, int64_t, double>
        value;  // string은 char16_t의 배열로 해석함.
};

struct ArrayLitExpr {
    std::vector<NodeId> values;
};

struct StringLitExpr {
    session::StringID  // 해석이 끝난 UTF-8
        value;
};

struct VarExpr {
    Part slot{};
    uint32_t scope_distance = 0; // 해당 변수가 상위 정적 스코프로 얼마나 올라갈지.
};

struct FuncCallExpr {
    session::StringID name;
    std::vector<NodeId> args;
};

enum class BinaryOpKind : uint8_t {
    UNKNOWN,
    PLUS,   // +
    MINUS,  // -
    MUL,    // *
    DIV,    // /
    MOD,    // %

    L_SHIFT,
    R_SHIFT,

    EQUAL,      // ==
    NOT_EQUAL,  // !=

    GT,       // grater >
    GT_EQ,    // grater or equal >=
    LESS,     // <
    LESS_EQ,  // less or equal operator <=

    LO_OR,   // logical or operator
    LO_AND,  // logical and operator
    LO_XOR,  // logical xor operator

    BW_OR,   // bitwise or operator
    BW_AND,  // bitwise end operator
    BW_XOR,  // bitwise xor operator
};

struct BinaryExpr {
    BinaryOpKind op;
    NodeId lhs;
    NodeId rhs;
};

enum class UnaryOpKind : uint8_t {
    UNKNOWN,
    NEG,     // -x (단항 마이너스)
    LO_NOT,  // !x (논리 부정)
    BW_NOT,  // ~x (비트 반전)
};

struct UnaryExpr {
    UnaryOpKind op = UnaryOpKind::UNKNOWN;
    NodeId lhs;
};

struct CastExpr {
    TypeKind target;
    NodeId lhs;
};

struct IndexExpr {
    NodeId array;
    NodeId index;
    Part part;
};  // 줄 의 N 번째 부위
struct MemberExpr {
    NodeId object;
    session::StringID member;
};  // 가족 의 아빠
struct PartExpr {
    NodeId object;
    Part part;
};  // (가족 의 아빠) 의 왼발

struct ProgramStmt {
    std::vector<NodeId> stmts;
};

struct AssignStmt {
    NodeId target;
    NodeId value;
};

struct ExprStmt {
    NodeId expr;
};

struct BlockStat {
    session::StringID name;
    std::vector<NodeId> stats;
};

struct IfStmt {
    NodeId cond;
    NodeId then;
    std::optional<NodeId> els;
};

struct LoopStmt {
    std::optional<Part> cnt_var;
    std::optional<NodeId> num_repetitions;
    NodeId body;
};

enum class LoopControlKind : uint8_t {
    UNKNOWN,
    BREAK,
    CONTINUE,
};

struct LoopControlStmt {
    LoopControlKind kind;
};

struct FuncDecl {
    session::StringID name;
    std::vector<Part> params;
    NodeId body;
};

struct ReturnStmt {
    NodeId value;
};

struct Ast {
    NodeId id{};
    Span span;
    std::variant<
     PrimitiveLitExpr, StringLitExpr, ArrayLitExpr,
     VarExpr, IndexExpr, BinaryExpr, UnaryExpr, CastExpr, FuncCallExpr,
     AssignStmt, ExprStmt, BlockStat,
     IfStmt, LoopStmt, LoopControlStmt,
     FuncDecl, ReturnStmt
 > payload;
};

#endif /* DDE4A132_9268_45FD_A67D_AECAD73C4900 */
