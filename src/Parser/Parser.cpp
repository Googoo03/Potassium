#include "Parser.h"
#include "Separators.h"
#include <iostream>
#include <vector>
#include <cassert>
#include <algorithm>
#include <type_traits>

class AST;

void Parser::CONSUME(ParsingContext &ctx, AST *ast)
{
    assert(("Consume at end of string", ctx.position < ctx.tokens.size()));
    if (ctx.position < ctx.tokens.size())
        ++ctx.position;

    /* Add consumed token to parse tree */
}

/* This function will either consume the current token
   if it is the same, or will error out by returning false
   Decltype is used because symbols are classified as
   subclasses, and this makes sure we compare types. */
template <typename T>
bool Parser::MATCH(ParsingContext &ctx, AST *ast)
{
    Token currentToken = peek_token(ctx);

    if (static_cast<int>(currentToken.type) == static_cast<int>(T::value))
    {
        std::cout << "Matched " << currentToken.str << std::endl;

        ASTNode *currNode = new ASTNode(currentToken, currentToken.str);
        CONSUME(ctx, ast);
        if (!is_separator<T>::value)
        {
            ast->push(currNode);
        }
    }
    return (static_cast<int>(currentToken.type) == static_cast<int>(T::value));
}

/* This function is a compile time wrapper for a symbol
   it either resolves to MATCH or Parse based on if the
   symbol is classified as a terminal */
template <typename T>
bool inline Parser::EXPAND(ParsingContext &ctx, AST *ast)
{
    if (ctx.FinishedParsing())
        return true;

    if constexpr (is_terminal<T>::value)
    {
        return MATCH<T>(ctx, ast);
    }
    else
    {
        bool success = Parse<T>(ctx, ast);

        return success;
    }
}

/* This is a wrapper for returning the current token.
   this could likely be inline. */
inline Token Parser::peek_token(ParsingContext &ctx)
{
    return {ctx.CurrentToken()};
}

std::tuple<bool, AST *> Parser::parse(std::vector<Token> &tokens)
{
    ParsingContext ctx(tokens);

    /* Construct AST */
    AST *ast = new AST();

    bool ok = Parse<file>(ctx, ast);

    // Only succeed if the start symbol matched and we've consumed all input
    return {ok && (ctx.FinishedParsing()), ast};
}