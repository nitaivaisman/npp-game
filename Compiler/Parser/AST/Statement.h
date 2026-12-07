#pragma once
#include "ASTNode.h"

class Statement : public ASTNode {
public:
    Statement(const Token& token, const ASTNode::ASTType& type) : ASTNode(token, type) {};
};
