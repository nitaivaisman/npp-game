#pragma once
#include "ASTNode.h"

class Expression : public ASTNode {
public:
    Expression(const Token& token, const ASTNode::ASTType type): ASTNode(token, type) {}
};