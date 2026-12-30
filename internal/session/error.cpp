#include "internal/printstr.h"
#include "error.h"

//
// Created by lsjtop10 on 2026-12-28.
//
namespace session{


void DiagnoseContext::report(Span span, std::string msg) {
    err_buf_.push_back(Error{
        .span = span,
        .msg = msg,
    });
}

bool DiagnoseContext::has_errors() const {
    return !err_buf_.empty();
}
}