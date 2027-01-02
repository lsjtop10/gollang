//
// Created by lsjtop10 on 2027-01-01.
//

#ifndef GOLLANG_OVERLOADED_H
#define GOLLANG_OVERLOADED_H

template <typename ... ts>
struct overloaded : ts... {using ts::operator()...;};

#endif  // GOLLANG_OVERLOADED_H
