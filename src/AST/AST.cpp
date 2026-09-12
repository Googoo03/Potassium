#include "AST.h"
#include <type_traits>

void DFS(std::function<void(ASTNode *)> action, ASTNode *node)
{
    if (node == nullptr)
        return;

    for (ASTNode *child : node->children)
    {
        DFS(action, child);
    }
    action(node);
}

void AST::push(ASTNode *child)
{
    if (cursors.empty())
    {
        root = child;
        cursors.push(root);
        return;
    }
    cursors.top()->children.push_back(child);
}

void AST::pushCursor(ASTNode *top) { cursors.push(top); }

void AST::popCursor()
{
    if (cursors.empty())
        return;
    cursors.pop();
}

ASTNode *AST::getCursor()
{
    if (cursors.empty())
        return nullptr;
    return cursors.top();
}

void AST::clean(ASTNode *node)
{
    /* Lambda to define the cleaning operation */
    auto cleanLamda = [](ASTNode *node)
    {
        /* Must remove the deleted node from the tree */
        delete node;
    };

    /* Clean action over a DFS */
    /* Begin at root */
    DFS(cleanLamda, node);
}

void AST::clean() { clean(root); }

bool DetermineAbstractToken(Tokens::Token token)
{
    return {};
}
