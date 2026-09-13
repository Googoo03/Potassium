#include "AST.h"
#include "Separators.h"
#include <type_traits>
#include <iostream>

void DFS(std::function<void(ASTNode *)> action, ASTNode *node, int depth)
{
    if (node == nullptr)
    {
        return;
    }
    for (ASTNode *child : node->children)
    {
        DFS(action, child, depth + 1);
    }
    for (int i{}; i < depth; ++i)
    {
        std::cout << "-";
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
    DFS(cleanLamda, node, 0);
}

void AST::clean() { clean(root); }
