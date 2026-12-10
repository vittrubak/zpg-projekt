/*
 * Autor: Vít Trubák
 * Login: TRU0117
 */

#pragma once

class Subject;

class Observer
{
public:
    virtual ~Observer() = default;

    virtual void update(Subject* subject) = 0;
};
