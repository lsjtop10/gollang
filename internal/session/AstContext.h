//
// Created by lsjtop10 on 2027-01-01.
//

#ifndef GOLLANG_ASTCONTEXT_H
#define GOLLANG_ASTCONTEXT_H

#include <cstddef>
#include <vector>

#include "internal/ast.h"
#include "internal/panic.h"

namespace session {

class AstContext {
    public:

    static AstContext create(){
        return AstContext{};
    }

    template <typename T, typename... Args>
    NodeId alloc(Span span, Args&&... args) {
        const auto id = NodeId{static_cast<int32_t>(nodes_.size())};
        nodes_.emplace_back(Ast{
            .id = id,
            .span = span,
            .payload = T{std::forward<Args>(args)...},
        });
        return id;
    }


    [[nodiscard]] const Ast& get(const NodeId node_id) const { 
        const auto idx = static_cast<size_t>(node_id.val);

        if(idx == 0 || idx >= nodes_.size()){
            util::panic("Invalid NodeId access in AstContex");
        }

        return nodes_[node_id.val]; 
    }

    [[nodiscard]] Ast& get(const NodeId node_id) {
        const auto idx = static_cast<size_t>(node_id.val);

        if( idx == 0 ||
            idx >= nodes_.size()){
            util::panic("Invalid NodeId access in AstContex");
        }

        return nodes_[idx];
    }


    private:
    AstContext(){
        nodes_.emplace_back(Ast{});
    };

    std::vector<Ast> nodes_;
};

}  // namespace session

#endif  // GOLLANG_ASTCONTEXT_H
