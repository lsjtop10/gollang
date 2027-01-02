#ifndef ED525828_F8E1_4022_B376_F72A92571502
#define ED525828_F8E1_4022_B376_F72A92571502

#include "AstContext.h"
#include "error.h"
#include "source-map.h"
#include "string-pool.h"

namespace session {
    
    // 한 번 컴파일 할 때 공통적으로 필요한 session 객체 정의.
    struct Session{
        DiagnoseContext diagnose;
        StringPool str_pool;
        SourceMap source;
        AstContext ast_ctx;
    };
}

#endif /* ED525828_F8E1_4022_B376_F72A92571502 */
