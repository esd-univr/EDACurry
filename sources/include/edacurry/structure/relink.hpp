/// @file   relink.hpp
/// @brief  Restores the owners and parents of a tree built without the Factory.
/// @copyright Copyright (c) 2026 Electronic Systems Design (ESD) Laboratory, University of Verona
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#pragma once

#include "edacurry/classes.hpp"

namespace edacurry::structure
{
namespace detail
{
/// @brief Gives @p child the parent @p set, through the setter that holds it.
template <typename Getter, typename Setter>
inline void relink_child(Getter get, Setter set)
{
    std::shared_ptr<Value> child = get();
    if (!child)
        return;
    set(nullptr);
    set(child);
}
} // namespace detail

/// @brief Sets the owner of every list and the parent of every value below @p object.
/// @details The Factory makes each object the owner of its lists and the parent of its
/// values. Objects built otherwise, as the JSON and XML frontends do, have no parent,
/// and the backends find the dialect a component was read from by walking up its parents.
/// @param object the root of the tree.
inline void relink(const std::shared_ptr<Object> &object)
{
    if (!object)
        return;
    auto relink_list = [&object](auto &list) {
        list.setOwner(object);
        for (const auto &child : list)
            relink(child);
    };
    if (auto circuit = std::dynamic_pointer_cast<Circuit>(object)) {
        relink_list(circuit->nodes);
        relink_list(circuit->parameters);
        relink_list(circuit->content);
    } else if (auto subckt = std::dynamic_pointer_cast<Subckt>(object)) {
        relink_list(subckt->nodes);
        relink_list(subckt->parameters);
        relink_list(subckt->content);
    } else if (auto component = std::dynamic_pointer_cast<Component>(object)) {
        relink_list(component->nodes);
        relink_list(component->parameters);
    } else if (auto scope = std::dynamic_pointer_cast<ControlScope>(object)) {
        relink_list(scope->nodes);
        relink_list(scope->parameters);
        relink_list(scope->content);
    } else if (auto control = std::dynamic_pointer_cast<Control>(object)) {
        relink_list(control->parameters);
    } else if (auto analysis = std::dynamic_pointer_cast<Analysis>(object)) {
        relink_list(analysis->parameters);
        relink_list(analysis->content);
    } else if (auto model = std::dynamic_pointer_cast<Model>(object)) {
        relink_list(model->parameters);
    } else if (auto include = std::dynamic_pointer_cast<Include>(object)) {
        relink_list(include->parameters);
    } else if (auto library = std::dynamic_pointer_cast<LibraryDef>(object)) {
        relink_list(library->content);
    } else if (auto call = std::dynamic_pointer_cast<FunctionCall>(object)) {
        relink_list(call->parameters);
    } else if (auto list = std::dynamic_pointer_cast<ValueList>(object)) {
        relink_list(list->values);
    } else if (auto parameter = std::dynamic_pointer_cast<Parameter>(object)) {
        detail::relink_child([&] { return parameter->getLeft(); }, [&](const std::shared_ptr<Value> &v) { parameter->setLeft(v); });
        detail::relink_child([&] { return parameter->getRight(); }, [&](const std::shared_ptr<Value> &v) { parameter->setRight(v); });
        relink(parameter->getLeft());
        relink(parameter->getRight());
    } else if (auto expression = std::dynamic_pointer_cast<Expression>(object)) {
        detail::relink_child([&] { return expression->getFirst(); }, [&](const std::shared_ptr<Value> &v) { expression->setFirst(v); });
        detail::relink_child([&] { return expression->getSecond(); }, [&](const std::shared_ptr<Value> &v) { expression->setSecond(v); });
        relink(expression->getFirst());
        relink(expression->getSecond());
    } else if (auto unary = std::dynamic_pointer_cast<ExpressionUnary>(object)) {
        detail::relink_child([&] { return unary->getValue(); }, [&](const std::shared_ptr<Value> &v) { unary->setValue(v); });
        relink(unary->getValue());
    } else if (auto pair = std::dynamic_pointer_cast<ValuePair>(object)) {
        detail::relink_child([&] { return pair->getFirst(); }, [&](const std::shared_ptr<Value> &v) { pair->setFirst(v); });
        detail::relink_child([&] { return pair->getSecond(); }, [&](const std::shared_ptr<Value> &v) { pair->setSecond(v); });
        relink(pair->getFirst());
        relink(pair->getSecond());
    }
}

} // namespace edacurry::structure
